cmake_minimum_required(VERSION 3.14)
project(mysock VERSION 1.0.0)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}") #ложит dll с sockpp рядом с exe

add_compile_definitions(_WIN32_WINNT=0x0A00) # компилятор ругается что нету inet_ntop, так что тут пишем версию винды 10

include(FetchContent)
FetchContent_Declare(sockpp GIT_REPOSITORY https://github.com/fpagliughi/sockpp GIT_TAG e6c4688a576d95f42dd7628cefe68092f6c5cd0f)

FetchContent_MakeAvailable(sockpp)

add_executable(server server.cpp protocol.cpp)
target_link_libraries(server sockpp)

add_executable(client client.cpp protocol.cpp)
target_link_libraries(client sockpp)





