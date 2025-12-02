#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

int main() {
    const char* fifo_server = "/tmp/fifo_server";
    const char* fifo_client = "/tmp/fifo_client";
    
    //delete old files
    unlink(fifo_server);
    unlink(fifo_client);
    
    //make fifo
    if (mkfifo(fifo_server, 0666) == -1 || mkfifo(fifo_client, 0666) == -1) {
        std::cerr << "Error creating FIFO" << std::endl;
        return 1;
    }
    
    std::cout << "Server started." << std::endl;
    
    while (true) {
        //read
        int fd_read = open(fifo_server, O_RDONLY);
        if (fd_read == -1) {
            std::cerr << "Failed to open FIFO for reading" << std::endl;
            sleep(1);
            continue;
        }
        
        char buffer[256];
        int bytes = read(fd_read, buffer, sizeof(buffer) - 1);
        close(fd_read);
        
        if (bytes > 0) {
            buffer[bytes] = '\0';
            std::string msg(buffer);
            
            if (!msg.empty() && msg.back() == '\n') {
                msg.pop_back();
            }
            
            std::cout << "Received: " << msg << std::endl;
            
           //response
            std::string response;
            if (msg == "ping") {
                response = "pong\n";
            } else {
                response = "error: bad request\n";
            }
            

            //sending 
            int fd_write = open(fifo_client, O_WRONLY);
            if (fd_write != -1) {
                write(fd_write, response.c_str(), response.length());
                close(fd_write);
            }
            
            
        }
    }
    
    unlink(fifo_server);
    unlink(fifo_client);
    return 0;
}
