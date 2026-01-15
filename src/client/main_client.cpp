#include "client/HttpClient.h"
#include "client/RequestGenerator.h"
#include "client/ResponseHandler.h"
#include "util/Config.h"

#include <vector>
#include <thread>
#include <atomic>
#include <iostream>
#include <chrono>

int main(int argc, char** argv)
{
    util::Config config;
    config.parse(argc, argv);
    std::string host = config.clientHost();
    int port = config.clientPort();
    int concurrency = config.concurrency();
    int requests = config.requestsPerThread();
    std::string path = "/";

    std::atomic<int> successCount{0};
    std::atomic<int> failCount{0};

    auto startTime = std::chrono::high_resolution_clock::now();

    std::vector<std::thread> threads;
    threads.reserve(concurrency);

    for (int i = 0; i < concurrency; ++i)
    {
        threads.emplace_back([&, i]() {
            // Create client per thread
            client::HttpClient client(host, port);
            
            for (int j = 0; j < requests; ++j)
            {
                auto request = client::RequestGenerator::makeGetRequest(host, path);
                std::string response;
                if (client.sendRawRequest(request, response))
                {
                    successCount++;
                    // Optional: print only first response of first thread to avoid spam
                    if (i == 0 && j == 0) {
                        client::ResponseHandler::printSummary(response);
                    }
                }
                else
                {
                    failCount++;
                }
            }
        });
    }

    for (auto& t : threads)
    {
        t.join();
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count();

    std::cout << "========================================" << std::endl;
    std::cout << "Concurrency: " << concurrency << std::endl;
    std::cout << "Requests per thread: " << requests << std::endl;
    std::cout << "Total requests: " << (concurrency * requests) << std::endl;
    std::cout << "Success: " << successCount << std::endl;
    std::cout << "Failed: " << failCount << std::endl;
    std::cout << "Total time: " << duration << " ms" << std::endl;
    if (duration > 0)
        std::cout << "QPS: " << (double(successCount) * 1000.0 / duration) << std::endl;
    std::cout << "========================================" << std::endl;

    return 0;
}
