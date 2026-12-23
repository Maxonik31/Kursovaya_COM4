#include "protocol.hpp"
#include <cstring>
#include <iostream>
#include <windows.h>
#include <fstream>
#include <vector>
#include <string>

void receive_file(sockpp::tcp_socket sock){  
    // читаем заголовок ровно 16 байт (head_size указано в protocol.hpp)
    std::array<char, head_size> head{};

    ssize_t n = sock.read_n(head.data(), head.size()); //читаем в head заголовок и одновременно в n записываем размер заголовка в байт (для проверки)
    // проверка что весь заголовок получен, 16 = 4б кода + 4б имени + 8б изображения
    if (n != 16) {
        std::cout << "заголовок неполный"<<"\n";
        return;
    }

    // создаем переменные в которые parse_header запишет данные
    std::uint32_t kod; //полученный код
    std::uint32_t nameSize; //полученный размер имени
    std::uint64_t fileSize; //полученный размер изображения
    
    parse_header(head, kod, nameSize, fileSize);//записываем данные из заголовка в переменные
    // ПРОВЕРКИ заголовка на правильность,
    // сверяем код
    if (std::memcmp(&kod, protocol_kod, 4) != 0) {
        std::cout << "неверный заголовок" << "\n";
        return;
    }
    // проверяем не пустое ли имя файла
    if (nameSize == 0) {
        std::cout << "пустое имя файла"<<"\n";
        return;
    }
    //получение самого имени файла, зная его размер из заголовка
    std::string name; 
    name.resize(nameSize); //выделяем нужный размер
    sock.read_n(&name[0], nameSize); //записываем из сокета в name само имя файла

    //запись данных изображения в массив
    std::vector<char> image(fileSize);
    n = sock.read_n(image.data(), fileSize); //записываем из сокета данные изображения в image, и в n записываем размер полученных данных
    if (n != fileSize) { //сверяем размер полученных данные n с ожидаемым размером fileSize
        std::cout << "картинка получена неполностью"<<"\n";
        return;
    }


    //сохранение изображения в файл по полученным данным
    std::ofstream file("polucheniy_" + name, std::ios::binary);//создание файла
    file.write(image.data(), image.size());//записывание самого изображения в файл
    file.close();
    
    //отправка клиенту сообщения о состоянии
    if(file){
        sock.write_n("0", 1); // отправляем 0 при созданном файде
        std::cout << "получен файл " << name << " (" << fileSize/1024 << " Кбайт)"<<"\n";
    }
    else{
        sock.write_n("1", 1); // отправляем 1 при ошибке
        std::cout << "ошибка сохранения файла"<<"\n";
    }
}



int main(){
    SetConsoleOutputCP(CP_UTF8);

    sockpp::initialize();
    sockpp::tcp_acceptor acc(port); //порт указан в протоколе

    if (!acc) {
        std::cout << "порт недоступен"<<"\n";
        return 1;
    }

    std::cout << "сервер запущен и слушает порт " << port<< "\n";

    while (true) {
        sockpp::tcp_socket sock = acc.accept();

        if (!sock) {
            std::cout << "Ошибка подключения " <<"\n";
        }
        else{
            receive_file(std::move(sock));
        }
        std::cout << "сервер ждет следующего подключения " <<"\n";
    }
}