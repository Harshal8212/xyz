#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<arpa/inet.h>

#define PORT 8080
#define BSIZE 1024

int main(){

    int sock;
    struct sockaddr_in server_addr;

    char buffer[BSIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    while(1){

        printf("Client: ");
        fgets(buffer, BSIZE, stdin);

        buffer[strcspn(buffer,"\n")] = 0;

        write(sock, buffer, strlen(buffer));

        if(strncmp(buffer,"exit",4)==0)
            break;

        int bytes = read(sock, buffer, BSIZE);

        if(bytes <= 0)
            break;

        buffer[bytes] = '\0';

        printf("Server: %s\n", buffer);

        if(strncmp(buffer,"exit",4)==0)
            break;
    }

    close(sock);

    return 0;
}