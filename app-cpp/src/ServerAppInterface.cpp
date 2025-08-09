#include "ServerAppInterface.hpp"

#include <iostream>
#include <string>

ServerAppInterface::ServerAppInterface(std::shared_ptr<ServerProcessingEngine> engine) : m_engine(engine)
{
    // TO-DO implement constructor
}


void ServerAppInterface::readCommands()
{
    std::string command;

    std::cout << "> <quit>" << std::endl;
    while (true)
    {
        std::cout << "> ";

        std::getline(std::cin, command);

        if (command == "quit")
        {
            std::cout << "Shutting down the server..." << std::endl;
            m_engine->shutdown();
            break;
        }

        std::cout << "Unrecognized command." << std::endl;
    }
}

