#include <iostream>
#include <chrono>
#include <vector>
#include <string>
#include <filesystem>
#include <thread>
#include "ClientProcessingEngine.hpp"

namespace fs = std::filesystem;

void clientThread(const std::string& serverIP, const std::string& serverPort, const std::string& folderPath) {
    ClientProcessingEngine engine;
    engine.connect(serverIP, serverPort);

    // Index the folder
    std::cout << "Indexing folder: " << folderPath << std::endl;
    auto indexResult = engine.indexFolder(folderPath);
    std::cout << "Indexing completed in " << indexResult.executionTime << " seconds" << std::endl;
    std::cout << "Total bytes read: " << indexResult.totalBytesRead << std::endl;

    // Define search terms
    std::vector<std::vector<std::string>> termSearch = {
        {"the"},
        {"child-like"},
        {"adaptation", "distortion"}
    };

    double totalSearchTime = 0.0;
    int totalResultsFound = 0;

    for (size_t i = 0; i < termSearch.size(); ++i) {
        std::cout << "Search " << (i + 1) << ": ";
        for (const auto& term : termSearch[i]) {
            std::cout << term << " ";
        }
        std::cout << std::endl;

        auto searchResult = engine.search(termSearch[i]);

        totalSearchTime += searchResult.executionTime;
        totalResultsFound += searchResult.documentFrequencies.size();

        std::cout << "Search completed in " << searchResult.executionTime << " seconds" << std::endl;
        std::cout << "Search results " << "(top 10 out of " << searchResult.documentFrequencies.size() << ")" << std::endl;

        int count = 0;
        for (const auto& res : searchResult.documentFrequencies) {
            if (count >= 10) break;
            std::cout << res.origin << ": " << res.documentPath << " (appears " << res.wordFrequency << " times)" << std::endl;
            count++;
        }
        std::cout << std::endl;
    }

    double averageSearchTime = totalSearchTime / termSearch.size();
    double averageResultsFound = static_cast<double>(totalResultsFound) / termSearch.size();

    std::cout << "Client Benchmark Results:" << std::endl;
    std::cout << "Total searches performed: " << termSearch.size() << std::endl;
    std::cout << "Average search time: " << averageSearchTime << " seconds" << std::endl;
    std::cout << "Average results found per search: " << averageResultsFound << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc < 5) {
        std::cerr << "Usage: " << argv[0] << " <server_ip> <server_port> <no_of_clients> <folder_path1> [<folder_path2> ...]" << std::endl;
        return 1;
    }

    std::string serverIP = argv[1];
    std::string serverPort = argv[2];
    int numClients = std::stoi(argv[3]);

    if (argc < 4 + numClients) {
        std::cerr << "Error: Not enough folder paths provided for the number of clients." << std::endl;
        return 1;
    }

    std::vector<std::thread> clientThreads;

    for (int i = 0; i < numClients; ++i) {
        std::string folderPath = argv[4 + i];
        clientThreads.emplace_back(clientThread, serverIP, serverPort, folderPath);
    }

    for (auto& thread : clientThreads) {
        thread.join();
    }

    std::cout << "All clients have completed their tasks." << std::endl;

    return 0;
}

