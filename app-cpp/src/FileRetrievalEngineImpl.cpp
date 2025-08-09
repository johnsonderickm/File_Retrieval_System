#include "FileRetrievalEngineImpl.hpp"

#include <iostream>
#include <sstream>
#include <algorithm>

FileRetrievalEngineImpl::FileRetrievalEngineImpl(std::shared_ptr<IndexStore> store) : m_store(store) {}

grpc::Status FileRetrievalEngineImpl::RegisterClient(grpc::ServerContext *context, const google::protobuf::Empty *request, fre::RegisterRes *reply)
{
    std::string clientAddress = context->peer();
    std::size_t found = clientAddress.find(":");
    std::string clientIP = clientAddress.substr(0, found);
    std::string clientPort = clientAddress.substr(found + 1);
    
    // Note: You might want to implement a proper client ID assignment mechanism
    static int clientIdCounter = 0;
    int clientId = ++clientIdCounter;
    
    reply->set_client_id(clientId);
    std::cout << "Registered client with ID: " << clientId << " (IP: " << clientIP << ", Port: " << clientPort << ")" << std::endl;
    return grpc::Status::OK;
}

grpc::Status FileRetrievalEngineImpl::ComputeIndex(grpc::ServerContext *context, const fre::IndexReq *request, fre::IndexRep *reply)
{
    int clientID = request->client_id();
    std::string documentPath = request->document_path();
    std::unordered_map<std::string, long> wordFrequencies;

    const auto &freqMap = request->word_frequencies();
    for (const auto &pair : freqMap)
    {
        wordFrequencies[pair.first] = pair.second;
    }

    long documentNumber = m_store->putDocument(documentPath, std::to_string(clientID));
    m_store->updateIndex(documentNumber, wordFrequencies);

    std::cout << "Indexed document " << documentPath << " for client " << clientID << std::endl;
    return grpc::Status::OK;
}

grpc::Status FileRetrievalEngineImpl::ComputeSearch(grpc::ServerContext *context, const fre::SearchReq *request, fre::SearchRep *reply)
{
    std::vector<std::string> terms;
    for (int i = 0; i < request->terms_size(); ++i)
    {
        terms.push_back(request->terms(i));
    }

    if (terms.empty()) {
        return grpc::Status::OK; // No terms to search, return empty result
    }

    // Get the results for the first term
    std::vector<DocFreqPair> results = m_store->lookupIndex(terms[0]);
    std::unordered_map<long, long> documentFrequencies;
    std::unordered_map<long, DocumentInfo> documentInfo;

    // Initialize documentFrequencies with the first term's results
    for (const auto &docFreq : results)
    {
        documentFrequencies[docFreq.documentNumber] = docFreq.wordFrequency;
        documentInfo[docFreq.documentNumber] = m_store->getDocument(docFreq.documentNumber);
    }

    // Process the remaining terms
    for (size_t i = 1; i < terms.size(); ++i)
    {
        std::vector<DocFreqPair> termResults = m_store->lookupIndex(terms[i]);
        std::unordered_map<long, long> tempDocFreq;

        // Only keep documents that also contain this term
        for (const auto &docFreq : termResults)
        {
            if (documentFrequencies.find(docFreq.documentNumber) != documentFrequencies.end())
            {
                tempDocFreq[docFreq.documentNumber] = documentFrequencies[docFreq.documentNumber] + docFreq.wordFrequency;
            }
        }

        // Update documentFrequencies with the intersection
        documentFrequencies = std::move(tempDocFreq);
    }

    // Sort the results by frequency (descending order)
    std::vector<std::pair<long, long>> sortedResults(documentFrequencies.begin(), documentFrequencies.end());
    std::sort(sortedResults.begin(), sortedResults.end(),
              [](const auto &a, const auto &b) { return a.second > b.second; });

    // Add sorted results to the reply
    for (const auto &result : sortedResults)
    {
        auto searchRes = reply->add_search_results();
        searchRes->set_doc_path(documentInfo[result.first].docPath);
        searchRes->set_origin(documentInfo[result.first].origin);
        searchRes->set_frequency(result.second);
    }

    std::cout << "Performed AND search for terms: ";
    for (const auto &term : terms) {
        std::cout << term << " ";
    }
    std::cout << std::endl;

    return grpc::Status::OK;
}



