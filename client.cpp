#include "protocol.hpp"
#include <windows.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>

int main(){
    SetConsoleOutputCP(CP_UTF8);
    sockpp::initialize();

    sockpp::tcp_connector conn;

    if (!conn.connect(sockpp::inet_address("localhost", port))){//порт указан в протоколе
        std::cout << "не удалось подключится к серверу по порту "<<port<<"\n";
        return 1;
    }
    //ввод изображения
    std::cout<< "введите название изображения в корне (без пути)"<<"\n";
    std::string name;
    std::cin >> name;

    //открыте файла
    std::ifstream file(name, std::ios::binary);
    if (!file) {
        std::cerr << "не получилось открыть " << name << '\n';
        return 1;
    }
    //получение размера файла
    file.seekg(0, std::ios::end);// в конец файла
    std::uint64_t fileSize = file.tellg(); //получает размер файла
    file.seekg(0); // в начало файла

    std::vector<char> image(fileSize); //создание массива размера fileSize с данными изображения
    file.read(image.data(), fileSize); //чтение данных картинки

    //проверка на всякий случай, если вдруг во время чтения файла что то прервется
    if (!file) {
        std::cout << "не получилось прочитать файл" << "\n";
        return 1;
    }

    //создание заголовка
    std::array<char, head_size> head = make_header(name.size(), fileSize);
    //отправляем на сервер
    conn.write_n(head.data(), head.size());// отправляем заголовок
    conn.write_n(name.data(), name.size()); // отправляем имя изображения
    conn.write_n(image.data(), image.size());// отправляем само изображение, считанное выше

    //читаем ответ от сервера
    char otvet = 0;
    conn.read_n(&otvet, 1);

    if (otvet == '0') {
        std::cout << "сервер получил файл";
    } 
    else {
        std::cout << "ошибка на сервере";
    }
}