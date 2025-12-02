#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <signal.h>

#define PORT 8080

int main() {
    signal(SIGPIPE, SIG_IGN);
    
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    if((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        std::cerr << "socket failed" << std::endl;
        return 1;
    }
    
    if(setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        std::cerr << "setsockopt failed" << std::endl;
        return 1;
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    if(bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        std::cerr << "bind failed" << std::endl;
        return 1;
    }
    
    if(listen(server_fd, 3) < 0) {
        std::cerr << "listen failed" << std::endl;
        return 1;
    }
    
    std::cout << "Teapot TCP server running on port " << PORT << std::endl;
    std::cout << "RPi IP: 10.234.205.171" << std::endl;
    std::cout << "Waiting for client connection..." << std::endl;
    
    while(true) {
        if((new_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen)) < 0) {
            std::cerr << "accept failed" << std::endl;
            continue;
        }
        
        std::cout << "Client connected!" << std::endl;
        
        char buffer[1024] = {0};
        int valread = read(new_socket, buffer, 1024);
        
        if(valread > 0) {
            std::string msg(buffer);
            while(!msg.empty() && (msg.back() == '\n' || msg.back() == '\r')) {
                msg.pop_back();
            }
            
            std::cout << "Received: \"" << msg << "\"" << std::endl;
            
            std::string response;
            if(msg == "ping") {
                response = "pong\n";
            } else if(msg == "temp") {
                response = "Temperature: 95°C\n";
            } else if(msg == "boil") {
                response = "Boiling... done in 3 minutes\n";
            } else if(msg == "off") {
                response = "Shutting down teapot\n";
                write(new_socket, response.c_str(), response.length());
                close(new_socket);
                break;
            } else {
                response = "Unknown command\n";
            }
            
            write(new_socket, response.c_str(), response.length());
        }
        
        close(new_socket);
    }
    
    close(server_fd);
    std::cout << "Server shutdown" << std::endl;
    return 0;
}