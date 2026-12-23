#pragma once
#include <array>
#include <cstring>
#include <cstddef>
#include <cstdint>
#include "sockpp/tcp_connector.h"
#include <sockpp/tcp_acceptor.h>
#include <sockpp/tcp_socket.h>

//некие константы, спользуемые для соединения сервера и клиента
const char protocol_kod[] = "COM4";
const std::size_t head_size = 16;
const std::uint16_t port = 12345;


std::array<char, head_size> make_header(std::uint32_t nameSize, std::uint64_t fileSize); //создание заголовкa
void parse_header(std::array<char, head_size> header,std::uint32_t& kod, std::uint32_t& nameSize, std::uint64_t& fileSize); //разбор заголовка

//гайд для сборки:
//    cmake -S . -B build
//    cmake --build build

//гайд для запуска:
//    .\build\server.exe
//    .\build\client.exe

void test(){

    --||--

    throw std::exception("err");
}