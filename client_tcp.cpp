#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SERVER_IP "10.234.205.171"
#define PORT 8080

int main() {
    std::cout << "Teapot TCP client" << std::endl;
    std::cout << "Commands: ping, temp, boil, off" << std::endl;
    
    int sock = 0;
    struct sockaddr_in serv_addr;
    
    while(true) {
        std::cout << ">> ";
        std::string input;
        std::getline(std::cin, input);
        
        if((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
            std::cerr << "socket creation failed" << std::endl;
            sleep(1);
            continue;
        }
        
        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(PORT);
        
        if(inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr) <= 0) {
            std::cerr << "invalid address" << std::endl;
            close(sock);
            continue;
        }
        
        if(connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
            std::cerr << "connection failed" << std::endl;
            close(sock);
            sleep(1);
            continue;
        }
        
        input += "\n";
        send(sock, input.c_str(), input.length(), 0);
        
        char buffer[1024] = {0};
        int valread = read(sock, buffer, 1024);
        
        if(valread > 0) {
            std::cout << "Server: " << buffer;
        }
        
        close(sock);
        
        if(input == "off\n") {
            break;
        }
    }
    
    return 0;
}