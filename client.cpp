#include <iostream>
#include <string>
#include <cstring>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

int main() {
    const char* fifo_server = "/tmp/fifo_server";
    const char* fifo_client = "/tmp/fifo_client";
    
    std::cout << "Client started." << std::endl;
    std::cout << "'ping' -> pong" << std::endl;
  
    
    while (true) {
        std::cout << ">> ";
        std::string input;
        std::getline(std::cin, input);
        
        input += "\n";
        //sending message
        int fd = open(fifo_server, O_WRONLY);
        if (fd == -1) {
            std::cerr << "Cannot connect to server" << std::endl;
            continue;
        }
        
        write(fd, input.c_str(), input.length());
        close(fd);
        
        //waiting server response
        int fd_resp = open(fifo_client, O_RDONLY);
        if (fd_resp != -1) {
            char buffer[256];
            int bytes = read(fd_resp, buffer, sizeof(buffer) - 1);
            close(fd_resp);
            
            if (bytes > 0) {
                buffer[bytes] = '\0';
                std::cout << "Server: " << buffer;
            }
        }
    }
    
    return 0;
} 