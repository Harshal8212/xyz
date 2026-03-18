#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <openssl/des.h>

int main() {

    int server_fd, client_socket;
    struct sockaddr_in server_addr;
    char buffer[1024];

    DES_cblock key = "12345678";
    DES_key_schedule schedule;
    DES_set_key_unchecked(&key, &schedule);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_fd, 5);

    printf("Server waiting...\n");

    client_socket = accept(server_fd, NULL, NULL);

    read(client_socket, buffer, sizeof(buffer));

    DES_cblock plaintext, ciphertext;
    memcpy(plaintext, buffer, 8);

    DES_ecb_encrypt(&plaintext, &ciphertext, &schedule, DES_ENCRYPT);

    write(client_socket, ciphertext, sizeof(ciphertext));

    close(client_socket);
    close(server_fd);

    return 0;
}