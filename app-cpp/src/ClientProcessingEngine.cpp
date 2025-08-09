#include "ClientProcessingEngine.hpp"

#include <fstream>
#include <sstream>
#include <regex>
#include <filesystem>

ClientProcessingEngine::ClientProcessingEngine()
{
    // TO-DO add information to keep track of the gRPC client stub
}

std::vector<std::string> extractTerms(const std::string &content)
{
    std::vector<std::string> terms;

    // Regex to match words with alphanumeric, underscore, or hyphen characters (length > 3)
    std::regex wordRegex("[a-zA-Z0-9_-]{4,}");
    std::sregex_iterator wordsBegin(content.begin(), content.end(), wordRegex);
    std::sregex_iterator wordsEnd;

    for (std::sregex_iterator i = wordsBegin; i != wordsEnd; ++i)
    {
        std::string term = i->str();
        terms.push_back(term);
    }
    return terms;
}

std::pair<std::unordered_map<std::string, long>, long> scanDocument(std::string filePath)
{
    long totalBytesRead = 0;

    std::ifstream file(filePath);
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    std::string content = buffer.str();
    totalBytesRead += content.size();

    // Extract terms from the document content
    std::vector<std::string> terms = extractTerms(content);

    // Count term frequencies
    std::unordered_map<std::string, long> termFrequencies;
    for (const std::string &term : terms)
    {
        termFrequencies[term]++;
    }

    return std::make_pair(termFrequencies, totalBytesRead);
}

IndexResult ClientProcessingEngine::indexFolder(std::string folderPath)
{
    IndexResult result = {0.0, 0};
    auto start = std::chrono::high_resolution_clock::now();

    // Iterate through all files in the folder
    for (const auto &entry : std::filesystem::recursive_directory_iterator(folderPath))
    {
        // Check if the entry is a file and has a .txt extension
        if (entry.is_regular_file() && entry.path().extension() == ".txt")
        {
            fre::IndexReq request;
            request.set_client_id(m_clientName);

            // Get document path and scan its content
            std::string documentPath = entry.path().string();
            auto [termFrequencies, totalBytesRead] = scanDocument(documentPath);

            result.totalBytesRead += totalBytesRead;
            request.set_document_path(documentPath);

            for (const auto &term : termFrequencies)
            {
                (*request.mutable_word_frequencies())[term.first] = term.second;
            }

            fre::IndexRep reply;
            grpc::ClientContext context;
            grpc::Status status = m_stub->ComputeIndex(&context, request, &reply);

            if (!status.ok())
            {
                std::cerr << "ComputeIndex call failed: " << status.error_message() << std::endl;
                break;
            }
        }
    }

    auto stop = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(stop - start).count();
    result.executionTime = elapsed;

    return result;
}

SearchResult ClientProcessingEngine::search(std::vector<std::string> terms)
{
    SearchResult result = {0.0, {}};

    auto start = std::chrono::high_resolution_clock::now();

    fre::SearchReq request;

    for (auto term : terms)
    {
        request.add_terms(term);
    }

    fre::SearchRep reply;
    grpc::ClientContext context;
    grpc::Status status = m_stub->ComputeSearch(&context, request, &reply);

    if (!status.ok())
    {
        std::cerr << "ComputeSearch call failed: " << status.error_message() << std::endl;
        return result;
    }

    for (auto docs : reply.search_results())
    {
        DocPathFreqPair search_res = {docs.doc_path(), docs.origin(), docs.frequency()};
        result.documentFrequencies.push_back(search_res);
    }

    auto stop = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(stop - start).count();
    result.executionTime = elapsed;

    return result;
}

void ClientProcessingEngine::connect(std::string serverIP, std::string serverPort)
{
    std::string serverAddress = serverIP + ":" + serverPort;
    
    m_channel = grpc::CreateChannel(serverAddress, grpc::InsecureChannelCredentials());
    
    m_stub = fre::FileRetrievalEngine::NewStub(m_channel);
    
    google::protobuf::Empty request;
    
    fre::RegisterRes reply;
    
    grpc::ClientContext context;

    grpc::Status status = m_stub->RegisterClient(&context, request, &reply);

    if (status.ok())
    {
        m_clientName = reply.client_id();
        std::cout << "Connected to server at " << serverAddress << ", registered with Client ID: " << m_clientName << "." << std::endl;
        
     }
}
