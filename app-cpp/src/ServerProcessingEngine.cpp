#include "ServerProcessingEngine.hpp"

#include <iostream>

ServerProcessingEngine::ServerProcessingEngine(std::shared_ptr<IndexStore> store) : m_store(store)
{
    // TO-DO initialize the FileRetrievalEngineImpl object
}

void ServerProcessingEngine::initialize(int serverPort)
{
    m_serverThread = std::thread(&ServerProcessingEngine::rungRPCServer, this, serverPort);
    std::cout << "Server started on port " << serverPort << std::endl;
}

void ServerProcessingEngine::rungRPCServer(int serverPort)
{
    std::string server_address = "0.0.0.0:" + std::to_string(serverPort);
    FileRetrievalEngineImpl service(m_store);

    grpc::ServerBuilder builder;
    builder.AddListeningPort(server_address, grpc::InsecureServerCredentials());
    builder.RegisterService(&service);
    m_server = builder.BuildAndStart();
    std::cout << "Server listening on " << server_address << std::endl;
    m_server->Wait();
}

void ServerProcessingEngine::shutdown()
{
    m_server->Shutdown();
    m_serverThread.join();
    std::cout << "Server shut down" << std::endl;
}

std::string ServerProcessingEngine::assignClientName(const std::string &clientIP, const std::string &clientPort)
{
    std::lock_guard<std::mutex> lock(m_clientMutex);
    std::string clientAddress = clientIP + ":" + clientPort;

    if (m_clientNameMap.find(clientAddress) == m_clientNameMap.end())
    {
        std::string clientName = std::to_string(m_clientNames.size() + 1);
        m_clientNameMap[clientAddress] = clientName;
        m_clientNames.push_back(clientName);
        return clientName;
    }
    else
    {
        return m_clientNameMap[clientAddress];
    }
}

