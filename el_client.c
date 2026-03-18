#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

typedef long long ll;

/* Fast modular exponentiation */
ll mod_exp(ll base, ll exp, ll mod) {
    ll result = 1;
    base %= mod;

    while (exp) {
        if (exp & 1)
            result = (result * base) % mod;

        base = (base * base) % mod;
        exp >>= 1;
    }

    return result;
}

/* Modular inverse using Fermat's theorem */
ll mod_inverse(ll a, ll p) {
    return mod_exp(a, p - 2, p);
}

/* Ensure exact bytes are received */
void recv_all(int sock, void *buf, int size) {
    int received = 0;

    while (received < size) {
        int r = read(sock, (char*)buf + received, size - received);
        if (r <= 0)
            exit(0);
        received += r;
    }
}

/* Encrypt and send message */
void send_encrypted(int sock, const char *msg, ll p, ll g, ll y) {

    int len = strlen(msg);
    send(sock, &len, sizeof(len), 0);

    for (int i = 0; i < len; i++) {

        ll k = rand() % (p - 2) + 1;

        ll c1 = mod_exp(g, k, p);
        ll c2 = ((ll)msg[i] * mod_exp(y, k, p)) % p;

        ll pair[2] = {c1, c2};

        send(sock, pair, sizeof(pair), 0);
    }
}

/* Receive and decrypt message */
void receive_decrypted(int sock, ll p, ll x) {

    int len;
    recv_all(sock, &len, sizeof(len));

    char msg[len + 1];

    for (int i = 0; i < len; i++) {

        ll pair[2];
        recv_all(sock, pair, sizeof(pair));

        ll shared = mod_exp(pair[0], x, p);

        msg[i] = (pair[1] * mod_inverse(shared, p)) % p;
    }

    msg[len] = '\0';

    printf("Server: %s\n", msg);
}

int main() {

    srand(time(NULL));

    /* Client ElGamal Keys */
    ll p = 7919;
    ll g = 2;
    ll x = 456;
    ll y = mod_exp(g, x, p);

    /* Create socket */
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    connect(sock, (struct sockaddr*)&server, sizeof(server));

    /* Exchange public keys */

    ll server_pub[3];
    ll client_pub[3] = {p, g, y};

    recv_all(sock, server_pub, sizeof(server_pub));
    send(sock, client_pub, sizeof(client_pub), 0);

    printf("Secure connection established\n");

    char input[1024];

    while (1) {

        printf("Client: ");

        if (!fgets(input, sizeof(input), stdin))
            break;

        input[strcspn(input, "\n")] = 0;

        send_encrypted(sock, input,
                       server_pub[0],
                       server_pub[1],
                       server_pub[2]);

        receive_decrypted(sock, p, x);
    }

    close(sock);
    return 0;
}