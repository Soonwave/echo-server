#include <iostream>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

int main() {
    int sockfd;
    char buffer[1024];
    struct sockaddr_in servaddr;

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        std::cerr << "Socket creation failed" << std::endl;
        return 1;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);

    struct hostent *host = gethostbyname("udp-echo-server-nf");
    if (host == nullptr) {
        std::cerr << "Cannot resolve server name" << std::endl;
        return 1;
    }
    memcpy(&servaddr.sin_addr, host->h_addr_list[0], host->h_length);

    const char* message = "Hello 5G Server! This is the Client NF.";

    while (true) {
        sendto(sockfd, message, strlen(message), 0, 
               (const struct sockaddr *) &servaddr, sizeof(servaddr));
        
        socklen_t len = sizeof(servaddr);
        int n = recvfrom(sockfd, buffer, 1024, 0, 
                         (struct sockaddr *) &servaddr, &len);
        if (n > 0) {
            buffer[n] = '\0';
            std::cout << "[Client] Received echo: " << buffer << std::endl;
        }
        sleep(5);
    }

    close(sockfd);
    return 0;
}
