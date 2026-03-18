#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {

    int sock;
    struct sockaddr_in server_addr;
    char message[1024];
    unsigned char ciphertext[8];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));

    printf("Enter 8 character message: ");
    scanf("%s", message);

    write(sock, message, strlen(message));

    read(sock, ciphertext, sizeof(ciphertext));

    printf("Encrypted message: ");
    for(int i=0;i<8;i++)
        printf("%02X", ciphertext[i]);

    printf("\n");

    close(sock);

    return 0;
}