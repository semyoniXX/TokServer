#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include "json.hpp"

// Проверка: если Windows — подключаем Winsock, если Linux — стандартные сокеты
#ifdef _WIN32
    #include <winsock2.h>
    #pragma comment(lib, "ws2_32.lib")
    #define CLOSE_SOCKET closesocket
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <unistd.h>
    #define CLOSE_SOCKET close
    #define SOCKET int
    #define INVALID_SOCKET -1
#endif

using json = nlohmann::json;

int main() {
    // Загрузка базы
    json db;
    std::ifstream file("database.json");
    if (file.is_open()) {
        file >> db;
        std::cout << "[OK] Database loaded!" << std::endl;
    }

    // Порт для Render (он дает его через переменную окружения PORT)
    int port = 8080;
    if (const char* env_p = std::getenv("PORT")) port = std::stoi(env_p);

#ifdef _WIN32
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
#endif

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr = { AF_INET, htons(port), INADDR_ANY };

    bind(serverSocket, (struct sockaddr*)&addr, sizeof(addr));
    listen(serverSocket, 5);

    std::cout << "[SERVER] Tok Cloud running on port " << port << "..." << std::endl;

    while (true) {
        SOCKET client = accept(serverSocket, NULL, NULL);
        char buf[4096] = { 0 };
        int bytes = recv(client, buf, 4096, 0);

        if (bytes > 0) {
            std::string msg(buf);
            if (msg.substr(0, 4) == "AUTH") {
                // Твоя логика входа и отправки истории из Firebase
                std::string response = "AUTH_OK|" + db["chats"].dump();
                send(client, response.c_str(), (int)response.length(), 0);
            }
        }
        CLOSE_SOCKET(client);
    }
    return 0;
}