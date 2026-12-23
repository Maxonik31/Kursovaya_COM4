#include "protocol.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

std::array<char, head_size> make_header(std::uint32_t nameSize, std::uint64_t fileSize) { // nameSize 4 байт, fileSize 8 байт, используется в memcpy
    std::array<char, head_size> header{};//создает header с 16 нулями
    std::memcpy(header.data(), protocol_kod, 4); //записываем код указанный в протоколе
    std::memcpy(header.data() + 4, &nameSize, 4);
    std::memcpy(header.data() + 8, &fileSize, 8); // fileSize/nameSize занимает 8/4 байт - указано std::uint32_t и std::uint64_t

    return header;
}

void parse_header(std::array<char, head_size> header,std::uint32_t& kod, std::uint32_t& nameSize, std::uint64_t& fileSize) {
    std::memcpy(&kod, header.data(), 4); // записывает код
    std::memcpy(&nameSize, header.data() + 4, 4); // записывает в nameSize размер названия в байт
    std::memcpy(&fileSize, header.data() + 8, 8); // записывает в fileSize размер файла в байт
    
}

