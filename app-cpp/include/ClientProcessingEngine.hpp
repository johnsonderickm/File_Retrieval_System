#ifndef CLIENT_SIDE_ENGINE_H
#define CLIENT_SIDE_ENGINE_H

#include <memory>
#include <string>
#include <vector>

#include <grpc/grpc.h>
#include <grpcpp/channel.h>
#include <grpcpp/client_context.h>
#include <grpcpp/create_channel.h>
#include <grpcpp/security/credentials.h>

#include "proto/file_retrieval_engine.grpc.pb.h"

struct IndexResult
{
    double executionTime;
    long totalBytesRead;
};

struct DocPathFreqPair
{
    std::string documentPath;
    std::string origin;
    long wordFrequency;
};

struct SearchResult
{
    double executionTime;
    std::vector<DocPathFreqPair> documentFrequencies;
};

class ClientProcessingEngine
{
    // TO-DO keep track of the connection
    std::shared_ptr<grpc::Channel> m_channel;
    std::unique_ptr<fre::FileRetrievalEngine::Stub> m_stub;
    int m_clientName;

public:
    // constructor
    ClientProcessingEngine();

    // default virtual destructor
    virtual ~ClientProcessingEngine() = default;

    IndexResult indexFolder(std::string folderPath);

    SearchResult search(std::vector<std::string> terms);

    void connect(std::string serverIP, std::string serverPort);
};
#endif


