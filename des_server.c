#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <stdint.h>

#define PORT 8080
#define BUFFER_SIZE 1024

const int INIT_PERM[64] = {
	58,50,42,34,26,18,10,2,60,52,44,36,28,20,12,4,
	62,54,46,38,30,22,14,6,64,56,48,40,32,24,16,8,
	57,49,41,33,25,17,9,1,59,51,43,35,27,19,11,3,
	61,53,45,37,29,21,13,5,63,55,47,39,31,23,15,7
};

const int FINAL_PERM[64] = {
	40,8,48,16,56,24,64,32,39,7,47,15,55,23,63,31,
	38,6,46,14,54,22,62,30,37,5,45,13,53,21,61,29,
	36,4,44,12,52,20,60,28,35,3,43,11,51,19,59,27,
	34,2,42,10,50,18,58,26,33,1,41,9,49,17,57,25
};

const int EXPAND[48] = {
	32,1,2,3,4,5,4,5,6,7,8,9,8,9,10,11,12,13,
	12,13,14,15,16,17,16,17,18,19,20,21,20,21,22,23,
	24,25,24,25,26,27,28,29,28,29,30,31,32,1
};

const int PERM_P[32] = {
	16,7,20,21,29,12,28,17,1,15,23,26,5,18,31,10,
	2,8,24,14,32,27,3,9,19,13,30,6,22,11,4,25
};

const int PC1[56] = {
	57,49,41,33,25,17,9,1,58,50,42,34,26,18,
	10,2,59,51,43,35,27,19,11,3,60,52,44,36,
	63,55,47,39,31,23,15,7,62,54,46,38,30,22,
	14,6,61,53,45,37,29,21,13,5,28,20,12,4
};

const int PC2[48] = {
	14,17,11,24,1,5,3,28,15,6,21,10,
	23,19,12,4,26,8,16,7,27,20,13,2,
	41,52,31,37,47,55,30,40,51,45,33,48,
	44,49,39,56,34,53,46,42,50,36,29,32
};

const int SHIFTS[16] = {
	1,1,2,2,2,2,2,2,1,2,2,2,2,2,2,1
};

const int SBOX[8][4][16] = {
	{{14,4,13,1,2,15,11,8,3,10,6,12,5,9,0,7},
 	{0,15,7,4,14,2,13,1,10,6,12,11,9,5,3,8},
 	{4,1,14,8,13,6,2,11,15,12,9,7,3,10,5,0},
 	{15,12,8,2,4,9,1,7,5,11,3,14,10,0,6,13}},
	{{15,1,8,14,6,11,3,4,9,7,2,13,12,0,5,10},
 	{3,13,4,7,15,2,8,14,12,0,1,10,6,9,11,5},
 	{0,14,7,11,10,4,13,1,5,8,12,6,9,3,2,15},
 	{13,8,10,1,3,15,4,2,11,6,7,12,0,5,14,9}},
	{{10,0,9,14,6,3,15,5,1,13,12,7,11,4,2,8},
 	{13,7,0,9,3,4,6,10,2,8,5,14,12,11,15,1},
 	{13,6,4,9,8,15,3,0,11,1,2,12,5,10,14,7},
 	{1,10,13,0,6,9,8,7,4,15,14,3,11,5,2,12}},
	{{7,13,14,3,0,6,9,10,1,2,8,5,11,12,4,15},
 	{13,8,11,5,6,15,0,3,4,7,2,12,1,10,14,9},
 	{10,6,9,0,12,11,7,13,15,1,3,14,5,2,8,4},
 	{3,15,0,6,10,1,13,8,9,4,5,11,12,7,2,14}},
	{{2,12,4,1,7,10,11,6,8,5,3,15,13,0,14,9},
 	{14,11,2,12,4,7,13,1,5,0,15,10,3,9,8,6},
 	{4,2,1,11,10,13,7,8,15,9,12,5,6,3,0,14},
 	{11,8,12,7,1,14,2,13,6,15,0,9,10,4,5,3}},
	{{12,1,10,15,9,2,6,8,0,13,3,4,14,7,5,11},
 	{10,15,4,2,7,12,9,5,6,1,13,14,0,11,3,8},
 	{9,14,15,5,2,8,12,3,7,0,4,10,1,13,11,6},
 	{4,3,2,12,9,5,15,10,11,14,1,7,6,0,8,13}},
	{{4,11,2,14,15,0,8,13,3,12,9,7,5,10,6,1},
 	{13,0,11,7,4,9,1,10,14,3,5,12,2,15,8,6},
 	{1,4,11,13,12,3,7,14,10,15,6,8,0,5,9,2},
 	{6,11,13,8,1,4,10,7,9,5,0,15,14,2,3,12}},
	{{13,2,8,4,6,15,11,1,10,9,3,14,5,0,12,7},
 	{1,15,13,8,10,3,7,4,12,5,6,11,0,14,9,2},
 	{7,11,4,1,9,12,14,2,0,6,10,13,15,3,5,8},
 	{2,1,14,7,4,10,8,13,15,12,9,0,3,5,6,11}}
};

uint8_t KEY[8] = {0x13,0x34,0x57,0x79,0x9B,0xBC,0xDF,0xF1};

int get_bit(uint8_t *data,int pos){

	return (data[pos/8]>>(7-pos%8))&1;
}

void set_bit(uint8_t *data,int pos,int val){

	if(val) data[pos/8]|=(1<<(7-pos%8));
    
	else data[pos/8]&=~(1<<(7-pos%8));
}

void permute(uint8_t *input,uint8_t *output,const int *table,int n){

	memset(output, 0, (n + 7)/8);
	for(int i = 0;i < n; i++)
    	set_bit(output,i,get_bit(input,table[i]-1));
}

void left_shift(uint8_t *data,int shift,int size){

	uint8_t temp[4];
	memcpy(temp,data,4);
	for(int s = 0;s < shift; s++){
    
    	int first=get_bit(temp,0);
    	for(int i = 0; i < size-1; i++)
        	set_bit(temp, i, get_bit(temp,i+1));
    	set_bit(temp, size-1, first);
	}
	memcpy(data,temp,4);
}

void generate_round_keys(uint8_t *key,uint8_t round_keys[16][6]){
	
	uint8_t pk[7],C[4],D[4];
	permute(key,pk,PC1,56);
	memset(C,0,4); memset(D,0,4);
	for(int i = 0;i < 28; i++){
    
    	set_bit(C, i, get_bit(pk,i));
    	set_bit(D, i, get_bit(pk,i+28));
	}
	for(int r = 0;r < 16; r++){
    
    	left_shift(C,SHIFTS[r],28);
    	left_shift(D,SHIFTS[r],28);
   	 
    	uint8_t combined[7]; memset(combined,0,7);
    	for(int i = 0; i < 28;i++){
   	 
        	set_bit(combined,i,get_bit(C,i));
        	set_bit(combined,i+28,get_bit(D,i));
    	}
    	permute(combined,round_keys[r],PC2,48);
	}
}

void sbox_sub(uint8_t *input,uint8_t *output)
{
	memset(output,0,4);
	for(int i=0;i<8;i++)
	{
    	int val=0;
    	for(int j = 0;j < 6; j++)
        	val = (val<<1) | get_bit(input, i*6+j);
       	 
    	int row = ((val & 0x20)>>4) | (val & 0x01);
    	int col=(val >> 1)& 0x0F;
    	int s_val = SBOX[i][row][col];
    	for(int j=0; j < 4; j++)
        	set_bit(output,i * 4 + j,(s_val >> (3-j)) & 1);
	}
}

void des_round(uint8_t *L,uint8_t *R,uint8_t *key){

	uint8_t E_out[6],XOR[6],S_out[4],P_out[4];
	permute(R,E_out,EXPAND,48);
   
	for(int i = 0;i < 6; i++) XOR[i]=E_out[i]^key[i];
   
	sbox_sub(XOR,S_out);
	permute(S_out,P_out,PERM_P,32);
    
	for(int i = 0; i < 4;i++) L[i] ^= P_out[i];
}

void process_block(uint8_t *block,uint8_t round_keys[16][6],int enc){

	uint8_t temp[8],L[4],R[4],tmp[4];
	permute(block,temp,INIT_PERM,64);
	memcpy(L,temp,4); memcpy(R,temp+4,4);
    
	for(int i = 0; i < 16; i++){
    
    	memcpy(tmp,R,4);
    	des_round(L,R,round_keys[enc ? i : 15-i]);
    	memcpy(R,L,4); memcpy(L,tmp,4);
	}
    
	memcpy(block,R,4);
	memcpy(block+4,L,4);
    
	permute(block, temp, FINAL_PERM, 64);
	memcpy(block, temp, 8);
}

void des_crypt(uint8_t *in, uint8_t *out, int len, uint8_t *key, int enc){

	uint8_t round_keys[16][6];
	generate_round_keys(key,round_keys);
	for(int i=0;i<len;i+=8){
    
    	memcpy(out+i,in+i,8);
    	process_block(out+i,round_keys,enc);
	}
}

int pad(uint8_t *msg,int len){

	int pad_len=8-(len%8); if(pad_len==8) pad_len=0;
    
	for(int i = 0;i< pad_len; i++) msg[len+i ]= pad_len;
    
	return len+pad_len;
}

int unpad(uint8_t *msg,int len)
{
	if(len == 0) return 0;
    
	int pad_len=msg[len-1];
	if(pad_len > 0 && pad_len <= 8) return len-pad_len;
    
	return len;
}
void print_hex(uint8_t *data, int len) {
	for (int i = 0; i < len; i++) {
    	printf("%02X ", data[i]);
	}
	printf("\n");
}

int main() {
	int server_fd, client_fd;
	struct sockaddr_in server_addr, client_addr;
	socklen_t addr_len = sizeof(client_addr);

	uint8_t buffer[BUFFER_SIZE], cipher[BUFFER_SIZE], plain[BUFFER_SIZE];

	server_fd = socket(AF_INET, SOCK_STREAM, 0);
	int opt = 1;
	setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = INADDR_ANY;
	server_addr.sin_port = htons(PORT);

	bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
	listen(server_fd, 5);

	printf("Server started on port %d\n", PORT);

	client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);

	while (1) {
    	int rec = read(client_fd, cipher, BUFFER_SIZE);
    	if (rec <= 0) break;

    	printf("\nCipher Text Received: ");
    	print_hex(cipher, rec);

    	des_crypt(cipher, plain, rec, KEY, 0);
    	int msg_len = unpad(plain, rec);
    	plain[msg_len] = '\0';
    	printf("Decrypted Message: %s\n", plain);

    	if (strncmp((char *)plain, "exit", 4) == 0) break;

    	printf("Server Reply: ");
    	fgets((char *)buffer, BUFFER_SIZE, stdin);
    	int len = strlen((char *)buffer);
    	if(buffer[len-1] == '\n') buffer[len-1] = '\0';
    	int padded_len = pad(buffer, strlen((char *)buffer));

    	des_crypt(buffer, cipher, padded_len, KEY, 1);

    	printf("Cipher Text Sent: ");
    	print_hex(cipher, padded_len);

    	write(client_fd, cipher, padded_len);

    	if (strncmp((char *)buffer, "exit", 4) == 0) break;
	}

	close(client_fd);
	close(server_fd);
	return 0;
}
