#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<arpa/inet.h>
#include<sys/types.h>

#define PORT 8080
#define BSIZE 1024

int main(){

    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    char buffer[BSIZE];

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind
    bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen
    listen(server_fd, 5);

    printf("Multi-client server running on port %d...\n", PORT);

    while(1){

        // Accept client
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);

        printf("Client connected\n");

        // Create new process for each client
        if(fork() == 0){

            close(server_fd); // child doesn't need server socket

            while(1){

                int bytes = read(client_fd, buffer, BSIZE);

                if(bytes <= 0)
                    break;

                buffer[bytes] = '\0';

                printf("Client: %s\n", buffer);

                if(strncmp(buffer,"exit",4)==0)
                    break;

                printf("Server Reply: ");
                fgets(buffer, BSIZE, stdin);

                buffer[strcspn(buffer,"\n")] = 0;

                write(client_fd, buffer, strlen(buffer));

                if(strncmp(buffer,"exit",4)==0)
                    break;
            }

            close(client_fd);
            printf("Client disconnected\n");
            exit(0);
        }

        close(client_fd); // parent closes client socket
    }

    close(server_fd);

    return 0;
}