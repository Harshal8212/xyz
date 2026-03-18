 #include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <stdint.h>

#define NET_PORT 8080
#define BUF_SZ   1024

int tbl_ip[64] = {
	58, 50, 42, 34, 26, 18, 10, 2, 60, 52, 44, 36, 28, 20, 12, 4,
	62, 54, 46, 38, 30, 22, 14, 6, 64, 56, 48, 40, 32, 24, 16, 8,
	57, 49, 41, 33, 25, 17, 9, 1, 59, 51, 43, 35, 27, 19, 11, 3,
	61, 53, 45, 37, 29, 21, 13, 5, 63, 55, 47, 39, 31, 23, 15, 7
};

int tbl_fp[64] = {
	40, 8, 48, 16, 56, 24, 64, 32, 39, 7, 47, 15, 55, 23, 63, 31,
	38, 6, 46, 14, 54, 22, 62, 30, 37, 5, 45, 13, 53, 21, 61, 29,
	36, 4, 44, 12, 52, 20, 60, 28, 35, 3, 43, 11, 51, 19, 59, 27,
	34, 2, 42, 10, 50, 18, 58, 26, 33, 1, 41, 9, 49, 17, 57, 25
};

int tbl_e[48] = {
	32, 1, 2, 3, 4, 5, 4, 5, 6, 7, 8, 9,
	8, 9, 10, 11, 12, 13, 12, 13, 14, 15, 16, 17,
	16, 17, 18, 19, 20, 21, 20, 21, 22, 23, 24, 25,
	24, 25, 26, 27, 28, 29, 28, 29, 30, 31, 32, 1
};

int tbl_p[32] = {
	16, 7, 20, 21, 29, 12, 28, 17,
 	1, 15, 23, 26,  5, 18, 31, 10,
 	2,  8, 24, 14, 32, 27,  3,  9,
	19, 13, 30,  6, 22, 11,  4, 25
};

int tbl_pc1[56] = {
	57, 49, 41, 33, 25, 17,  9,  1, 58, 50, 42, 34, 26, 18,
	10,  2, 59, 51, 43, 35, 27, 19, 11,  3, 60, 52, 44, 36,
	63, 55, 47, 39, 31, 23, 15,  7, 62, 54, 46, 38, 30, 22,
	14,  6, 61, 53, 45, 37, 29, 21, 13,  5, 28, 20, 12,  4
};

int tbl_pc2[48] = {
	14, 17, 11, 24, 1, 5, 3, 28, 15, 6, 21, 10,
	23, 19, 12, 4, 26, 8, 16, 7, 27, 20, 13, 2,
	41, 52, 31, 37, 47, 55, 30, 40, 51, 45, 33, 48,
	44, 49, 39, 56, 34, 53, 46, 42, 50, 36, 29, 32
};

int rot[16] = {
	1, 1, 2, 2, 2, 2, 2, 2,
	1, 2, 2, 2, 2, 2, 2, 1
};

int s_tbl[8][4][16] = {
	{
    	{14, 4, 13, 1,  2, 15, 11,  8,  3, 10,  6, 12,  5,  9,  0,  7},
    	{ 0,15,  7, 4, 14,  2, 13,  1, 10,  6, 12, 11,  9,  5,  3,  8},
    	{ 4, 1, 14, 8, 13,  6,  2, 11, 15, 12,  9,  7,  3, 10,  5,  0},
    	{15,12,  8, 2,  4,  9,  1,  7,  5, 11,  3, 14, 10,  0,  6, 13}
	},
	{
    	{15, 1,  8, 14,  6, 11,  3,  4,  9,  7,  2, 13, 12,  0,  5, 10},
    	{ 3,13,  4,  7, 15,  2,  8, 14, 12,  0,  1, 10,  6,  9, 11,  5},
    	{ 0,14,  7, 11, 10,  4, 13,  1,  5,  8, 12,  6,  9,  3,  2, 15},
    	{13, 8, 10,  1,  3, 15,  4,  2, 11,  6,  7, 12,  0,  5, 14,  9}
	},
	{
    	{10, 0,  9, 14,  6,  3, 15,  5,  1, 13, 12,  7, 11,  4,  2,  8},
    	{13, 7,  0,  9,  3,  4,  6, 10,  2,  8,  5, 14, 12, 11, 15,  1},
    	{13, 6,  4,  9,  8, 15,  3,  0, 11,  1,  2, 12,  5, 10, 14,  7},
    	{ 1,10, 13,  0,  6,  9,  8,  7,  4, 15, 14,  3, 11,  5,  2, 12}
	},
	{
    	{ 7,13, 14,  3,  0,  6,  9, 10,  1,  2,  8,  5, 11, 12,  4, 15},
    	{13, 8, 11,  5,  6, 15,  0,  3,  4,  7,  2, 12,  1, 10, 14,  9},
    	{10, 6,  9,  0, 12, 11,  7, 13, 15,  1,  3, 14,  5,  2,  8,  4},
    	{ 3,15,  0,  6, 10,  1, 13,  8,  9,  4,  5, 11, 12,  7,  2, 14}
	},
	{
    	{ 2,12,  4,  1,  7, 10, 11,  6,  8,  5,  3, 15, 13,  0, 14,  9},
    	{14,11,  2, 12,  4,  7, 13,  1,  5,  0, 15, 10,  3,  9,  8,  6},
    	{ 4, 2,  1, 11, 10, 13,  7,  8, 15,  9, 12,  5,  6,  3,  0, 14},
    	{11, 8, 12,  7,  1, 14,  2, 13,  6, 15,  0,  9, 10,  4,  5,  3}
	},
	{
    	{12, 1, 10, 15,  9,  2,  6,  8,  0, 13,  3,  4, 14,  7,  5, 11},
    	{10,15,  4,  2,  7, 12,  9,  5,  6,  1, 13, 14,  0, 11,  3,  8},
    	{ 9,14, 15,  5,  2,  8, 12,  3,  7,  0,  4, 10,  1, 13, 11,  6},
    	{ 4, 3,  2, 12,  9,  5, 15, 10, 11, 14,  1,  7,  6,  0,  8, 13}
	},
	{
    	{ 4,11,  2, 14, 15,  0,  8, 13,  3, 12,  9,  7,  5, 10,  6,  1},
    	{13, 0, 11,  7,  4,  9,  1, 10, 14,  3,  5, 12,  2, 15,  8,  6},
    	{ 1, 4, 11, 13, 12,  3,  7, 14, 10, 15,  6,  8,  0,  5,  9,  2},
    	{ 6,11, 13,  8,  1,  4, 10,  7,  9,  5,  0, 15, 14,  2,  3, 12}
	},
	{
    	{13, 2,  8,  4,  6, 15, 11,  1, 10,  9,  3, 14,  5,  0, 12,  7},
    	{ 1,15, 13,  8, 10,  3,  7,  4, 12,  5,  6, 11,  0, 14,  9,  2},
    	{ 7,11,  4,  1,  9, 12, 14,  2,  0,  6, 10, 13, 15,  3,  5,  8},
    	{ 2, 1, 14,  7,  4, 10,  8, 13, 15, 12,  9,  0,  3,  5,  6, 11}
	}
};

uint8_t main_key[8] = {0x13, 0x34, 0x57, 0x79, 0x9B, 0xBC, 0xDF, 0xF1};

int bit_get(uint8_t *d, int p) {
	return (d[p / 8] >> (7 - p % 8)) & 1;
}

void bit_set(uint8_t *d, int p, int v) {
	if (v)
    	d[p / 8] |= (1 << (7 - p % 8));
	else
    	d[p / 8] &= ~(1 << (7 - p % 8));
}

void do_perm(uint8_t *in, uint8_t *out, int *t, int n) {
	memset(out, 0, (n + 7) / 8);
	for (int i = 0; i < n; i++) {
    	bit_set(out, i, bit_get(in, t[i] - 1));
	}
}

void rotl28(uint8_t *d, int r) {
	while (r--) {
    	int f = bit_get(d, 0);
    	for (int i = 0; i < 27; i++) {
        	bit_set(d, i, bit_get(d, i + 1));
    	}
    	bit_set(d, 27, f);
	}
}

void key_sched(uint8_t *k, uint8_t rk[16][6]) {
	uint8_t pk[7], c[4] = {0}, d[4] = {0}, cd[7] = {0};

	do_perm(k, pk, tbl_pc1, 56);

	for (int i = 0; i < 28; i++) {
    	bit_set(c, i, bit_get(pk, i));
    	bit_set(d, i, bit_get(pk, i + 28));
	}

	for (int r = 0; r < 16; r++) {
    	rotl28(c, rot[r]);
    	rotl28(d, rot[r]);

    	for (int i = 0; i < 28; i++) {
        	bit_set(cd, i, bit_get(c, i));
        	bit_set(cd, i + 28, bit_get(d, i));
    	}

    	do_perm(cd, rk[r], tbl_pc2, 48);
	}
}

void s_box(uint8_t *in, uint8_t *out) {
	memset(out, 0, 4);

	for (int i = 0; i < 8; i++) {
    	int v = 0;

    	for (int j = 0; j < 6; j++) {
        	v = (v << 1) | bit_get(in, i * 6 + j);
    	}

    	int row = ((v & 0x20) >> 4) | (v & 1);
    	int col = (v >> 1) & 0xF;
    	int sv = s_tbl[i][row][col];

    	for (int j = 0; j < 4; j++) {
        	bit_set(out, i * 4 + j, (sv >> (3 - j)) & 1);
    	}
	}
}

void round_func(uint8_t *l, uint8_t *r, uint8_t *k) {
	uint8_t ex[6], xr[6], sb[4], pp[4];

	do_perm(r, ex, tbl_e, 48);

	for (int i = 0; i < 6; i++) {
    	xr[i] = ex[i] ^ k[i];
	}

	s_box(xr, sb);
	do_perm(sb, pp, tbl_p, 32);

	for (int i = 0; i < 4; i++) {
    	l[i] ^= pp[i];
	}
}

void des_block(uint8_t *blk, uint8_t rk[16][6], int enc) {
	uint8_t work[8], L[4], R[4], tmp[4];

	do_perm(blk, work, tbl_ip, 64);

	memcpy(L, work, 4);
	memcpy(R, work + 4, 4);

	for (int i = 0; i < 16; i++) {
    	memcpy(tmp, R, 4);
    	round_func(L, R, rk[enc ? i : 15 - i]);
    	memcpy(R, L, 4);
    	memcpy(L, tmp, 4);
	}

	memcpy(work, R, 4);
	memcpy(work + 4, L, 4);

	do_perm(work, blk, tbl_fp, 64);
}

void des_run(uint8_t *in, uint8_t *out, int len, uint8_t *k, int enc) {
	uint8_t rk[16][6];

	key_sched(k, rk);

	for (int i = 0; i < len; i += 8) {
    	memcpy(out + i, in + i, 8);
    	des_block(out + i, rk, enc);
	}
}

int add_pad(uint8_t *m, int len) {
	int p = 8 - (len % 8);

	for (int i = 0; i < p; i++) {
    	m[len + i] = p;
	}

	return len + p;
}

int rem_pad(uint8_t *m, int len) {
	return len - m[len - 1];
}

void print_hex(uint8_t *data, int len) {
	for (int i = 0; i < len; i++) {
    	printf("%02X ", data[i]);
	}
	printf("\n");
}

int main() {
	int sock;
	struct sockaddr_in server;
	uint8_t buffer[BUF_SZ], cipher_out[BUF_SZ], plain_out[BUF_SZ];

	sock = socket(AF_INET, SOCK_STREAM, 0);

	server.sin_family = AF_INET;
	server.sin_port = htons(NET_PORT);
	inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

	connect(sock, (struct sockaddr *)&server, sizeof(server));

	while (1) {
    	printf("Client: ");
    	fgets((char *)buffer, BUF_SZ, stdin);

    	int padded_len = add_pad(buffer, strlen((char *)buffer));
    	des_run(buffer, cipher_out, padded_len, main_key, 1);

    	printf("Cipher Text Sent: ");
    	print_hex(cipher_out, padded_len);

    	write(sock, cipher_out, padded_len);

    	if (strncmp((char *)buffer, "exit", 4) == 0) break;

    	int received = read(sock, cipher_out, BUF_SZ);
    	if (received <= 0) break;

    	printf("\nCipher Text Received: ");
    	print_hex(cipher_out, received);

    	des_run(cipher_out, plain_out, received, main_key, 0);
    	int msg_len = rem_pad(plain_out, received);
    	plain_out[msg_len] = '\0';

    	printf("Decrypted Message: %s\n", plain_out);

    	if (strncmp((char *)plain_out, "exit", 4) == 0) break;
	}

	close(sock);
	return 0;
}
