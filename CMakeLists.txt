cmake_minimum_required(VERSION 3.16)

project(http_load_balancer_server LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTING "Build tests" ON)

add_library(http_core STATIC
    src/http/HttpRequest.cpp
    src/http/HttpResponse.cpp
    src/http/HttpParser.cpp
    src/http/HttpEncoder.cpp
    src/net/EventLoop.cpp
    src/net/TcpServer.cpp
    src/net/TcpConnection.cpp
    src/server/HttpServer.cpp
    src/server/HttpSession.cpp
    src/server/LoadBalancer.cpp
    src/server/BackendPool.cpp
    src/server/BackendWorker.cpp
    src/client/HttpClient.cpp
    src/client/RequestGenerator.cpp
    src/client/ResponseHandler.cpp
    src/util/Logger.cpp
    src/util/Config.cpp
)

target_include_directories(http_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

add_executable(http_server
    src/server/main_server.cpp
)

target_link_libraries(http_server PRIVATE http_core)

add_executable(http_client
    src/client/main_client.cpp
)

target_link_libraries(http_client PRIVATE http_core)

if(BUILD_TESTING)
    enable_testing()
    add_executable(http_tests
        tests/http_tests.cpp
    )
    target_link_libraries(http_tests PRIVATE http_core)
    add_test(NAME http_tests COMMAND http_tests)
endif()

