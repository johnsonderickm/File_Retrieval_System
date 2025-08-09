#include "IndexStore.hpp"

#include <iostream>

IndexStore::IndexStore()
{
    // TO-DO initialize the locks
}

long IndexStore::putDocument(std::string documentPath, std::string clientName)
{
    std::lock_guard<std::mutex> lock(m_indexMutex);
    long documentNumber = m_documentMap.size() + 1;
    DocumentInfo docInfo = {documentPath, clientName};
    m_documentMap[documentNumber] = docInfo;
    return documentNumber;
}

DocumentInfo IndexStore::getDocument(long documentNumber)
{
    std::lock_guard<std::mutex> lock(m_indexMutex);
    return m_documentMap[documentNumber];
}

void IndexStore::updateIndex(long documentNumber, const std::unordered_map<std::string, long> &wordFrequencies)
{
    std::lock_guard<std::mutex> lock(m_indexMutex);
    for (const auto &pair : wordFrequencies)
    {
        std::string term = pair.first;
        long frequency = pair.second;

        DocFreqPair docFreq = {documentNumber, frequency};

        m_termInvertedIndex[term].push_back(docFreq);
    }
}

std::vector<DocFreqPair> IndexStore::lookupIndex(std::string term)
{
    std::lock_guard<std::mutex> lock(m_indexMutex);
    return m_termInvertedIndex[term];
}

void IndexStore::printDocMap()
{
    std::lock_guard<std::mutex> lock(m_indexMutex);
    for (auto const &pair : m_documentMap)
    {
        std::cout << "{" << pair.first << ": {" << pair.second.docPath << "}}" << std::endl;
    }
}

void IndexStore::printTermIndex()
{
    std::lock_guard<std::mutex> lock(m_indexMutex);
    for (auto const &pair : m_termInvertedIndex)
    {
        std::cout << "{" << pair.first << ": {";
        for (auto const &docFreq : pair.second)
        {
            std::cout << "(" << docFreq.documentNumber << ", " << docFreq.wordFrequency << ")";
        }
        std::cout << "}}" << std::endl;
    }
}

