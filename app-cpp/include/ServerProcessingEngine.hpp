#ifndef SERVER_SIDE_ENGINE_H
#define SERVER_SIDE_ENGINE_H

#include <memory>
#include <mutex>
#include <thread>

#include <grpc/grpc.h>
#include <grpcpp/security/server_credentials.h>
#include <grpcpp/server.h>
#include <grpcpp/server_builder.h>
#include <grpcpp/server_context.h>
#include <grpc/support/time.h>

#include "IndexStore.hpp"
#include "FileRetrievalEngineImpl.hpp"

class ServerProcessingEngine
{
    std::unique_ptr<grpc::Server> m_server;
    std::thread m_serverThread;
    std::unordered_map<std::string, std::string> m_clientNameMap;
    std::vector<std::string> m_clientNames;
    std::mutex m_clientMutex;
    std::shared_ptr<IndexStore> m_store;
    // TO-DO keep track of the FileRetrievalEngineImpl object
    // TO-DO keep track of the gRPC Server object
    // TO-DO keep track of the gRPC Server thread

public:
    // constructor
    ServerProcessingEngine(std::shared_ptr<IndexStore> store);

    // default virtual destructor
    virtual ~ServerProcessingEngine() = default;

    // Initialize the gRPC Server thread
    void initialize(int serverPort);

    // Create and run the gRPC Server
    void rungRPCServer(int serverPort);

    // TO-DO shutdown the gRPC Server
    void shutdown();

    // assigning unique name to client
    std::string assignClientName(const std::string &clientIP, const std::string &clientPort);
};

#endif


