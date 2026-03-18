#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

typedef long long ll;

/* ---------- Modular Exponentiation ---------- */
ll mod_exp(ll base, ll exp, ll mod) {
    ll result = 1;
    base %= mod;

    while (exp > 0) {
        if (exp & 1)
            result = (result * base) % mod;

        base = (base * base) % mod;
        exp >>= 1;
    }

    return result;
}

/* ---------- Modular Inverse ---------- */
ll mod_inverse(ll a, ll p) {
    return mod_exp(a, p - 2, p);
}

/* ---------- Read Exact Bytes ---------- */
void recv_all(int sock, void *buf, int size) {
    int received = 0;

    while (received < size) {
        int r = read(sock, (char*)buf + received, size - received);
        if (r <= 0) exit(0);
        received += r;
    }
}

/* ---------- Encryption ---------- */
void send_encrypted(int sock, char *msg, ll p, ll g, ll y) {

    int len = strlen(msg);
    send(sock, &len, sizeof(len), 0);

    for(int i=0;i<len;i++) {

        ll k = rand() % (p-2) + 1;

        ll c1 = mod_exp(g, k, p);
        ll c2 = ((ll)msg[i] * mod_exp(y, k, p)) % p;

        ll pair[2] = {c1, c2};

        send(sock, pair, sizeof(pair), 0);
    }
}

/* ---------- Decryption ---------- */
void receive_decrypted(int sock, ll p, ll x) {

    int len;
    recv_all(sock, &len, sizeof(len));

    char msg[len+1];

    for(int i=0;i<len;i++) {

        ll pair[2];
        recv_all(sock, pair, sizeof(pair));

        ll shared = mod_exp(pair[0], x, p);

        msg[i] = (pair[1] * mod_inverse(shared,p)) % p;
    }

    msg[len] = '\0';

    printf("Client: %s\n", msg);
}

/* ---------- Main Server ---------- */
int main() {

    srand(time(NULL));

    /* ElGamal Keys */
    ll p = 7919;
    ll g = 2;
    ll x = 123;
    ll y = mod_exp(g, x, p);

    /* Create Socket */
    int server = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in addr;

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (struct sockaddr*)&addr, sizeof(addr));

    listen(server,1);

    printf("Waiting for client...\n");

    int client = accept(server,NULL,NULL);

    /* Public Key Exchange */

    ll server_pub[3] = {p,g,y};
    ll client_pub[3];

    send(client,server_pub,sizeof(server_pub),0);
    recv_all(client,client_pub,sizeof(client_pub));

    printf("Secure tunnel established\n");

    char buffer[1024];

    while(1) {

        receive_decrypted(client,p,x);

        printf("Server: ");
        fgets(buffer,sizeof(buffer),stdin);

        buffer[strcspn(buffer,"\n")] = 0;

        send_encrypted(client,buffer,
                       client_pub[0],
                       client_pub[1],
                       client_pub[2]);
    }

    close(client);
    close(server);

    return 0;
}