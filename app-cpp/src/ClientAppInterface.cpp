#include "ClientAppInterface.hpp"

#include <iostream>
#include <string>
#include <sstream>

ClientAppInterface::ClientAppInterface(std::shared_ptr<ClientProcessingEngine> engine) : m_engine(engine)
{
    // TO-DO implement constructor
}

void ClientAppInterface::readCommands()
{
    // TO-DO implement the read commands method
    std::string command;

   std:: cout << "\n---------------File Retrieval Engine---------------\n";

    while (true)
    {
	std::cout << "> {connect <ip> <port> | index | search | quit}" << std::endl;
        std::cout << "> ";

        // read from command line
        std::getline(std::cin, command);

        // if the command is quit, terminate the program
        if (command == "quit")
        {
            // close the program
            break;
        }

        // if the command begins with connect, connect to the given server
        if (command.size() >= 7 && command.substr(0, 7) == "connect")
        {
            command.erase(0, 7);
            command.erase(0, command.find_first_not_of(' '));

            if (command.empty())
            {
                std::cout << "Format Wrong: " << std::endl
                          << "Correct Format: index <Folder_Path>" << std::endl;
            }
            else
            {
                std::string serverIP, port;
                // std::cout << "connect clicked " << command << std::endl;
                std::istringstream iss(command);

                iss >> serverIP >> port;
                m_engine->connect(serverIP, port);
            }
            // TO-DO parse command cand call connect on the processing engine
            continue;
        }

        // if the command begins with index, index the files from the specified directory
        if (command.size() >= 5 && command.substr(0, 5) == "index")
        {
            command.erase(0, 6);
            command.erase(0, command.find_first_not_of(' '));

            if (command.empty())
            {
                std::cout << "Format Wrong: " << std::endl
                          << "Correct Format: index <Folder_Path>" << std::endl;
            }
            else
            {
                std::string folderPath = command.substr(6);
                IndexResult result = m_engine->indexFolder(command);
                std::cout << std::endl;
                std::cout << "Completed indexing " << result.totalBytesRead << " bytes of data." << std::endl;
                std::cout << "Completed indexing in " << result.executionTime << " seconds" << std::endl;
                std::cout << std::endl;
                // std::cout << "Time Elapsed: " << result.executionTime << ", Bytes Read: " << result.totalBytesRead << std::endl;
            }
            // TO-DO parse command and call indexFolder on the processing engine
            // TO-DO print the execution time and the total number of bytes read
            continue;
        }

        // if the command begins with search, search for files that matches the query
        if (command.size() >= 6 && command.substr(0, 6) == "search")
        {
            command.erase(0, 6);
            command.erase(0, command.find_first_not_of(' '));
            if (command.empty())
            {
                std::cout << "Format Wrong: " << std::endl
                          << "Correct Format: index <Folder_Path>" << std::endl;
            }
            else
            {
                std::vector<std::string> terms;

                std::stringstream ss(command);
                std::string term;
                while (ss >> term)
                {
                    if (term != "AND")
                    {
                        terms.push_back(term);
                    }
                }

                SearchResult result = m_engine->search(terms);

                std::cout << "Search completed in " << result.executionTime << " seconds" << std::endl;
                std::cout << "Search Results";
                if (result.documentFrequencies.size() >= 10)
                {
                    std::cout << " (top 10 out of " << result.documentFrequencies.size() << ")";
                }
                std::cout << ":" << std::endl;
                int count = 0;
                for (const auto &res : result.documentFrequencies)
                {
                    if (count >= 10)
                        break;
                    std::cout << res.origin << ": " << res.documentPath << " (appears " << res.wordFrequency << " times)" << std::endl;
                    count++;
                }
            }
            std::cout << std::endl;
            // TO-DO parse command and call search on the processing engine
            // TO-DO print the execution time and the top 10 search results
            continue;
        }

        std::cout << "unrecognized command!" << std::endl;
    }
}

