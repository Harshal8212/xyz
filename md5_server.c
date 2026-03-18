#include<stdio.h>
#include<string.h>
#include<stdint.h>
#include<stdlib.h>
#include<math.h>
#include<arpa/inet.h>
#include<unistd.h>

uint32_t leftrotate(uint32_t x, uint32_t c){
    return (x << c) | (x >> (32-c));
}

void md5(uint8_t *msg, size_t len, uint32_t digest[4]){

    uint32_t h0=0x67452301;
    uint32_t h1=0xefcdab89;
    uint32_t h2=0x98badcfe;
    uint32_t h3=0x10325476;

    uint32_t r[]={
    7,12,17,22,7,12,17,22,7,12,17,22,7,12,17,22,
    5,9,14,20,5,9,14,20,5,9,14,20,5,9,14,20,
    4,11,16,23,4,11,16,23,4,11,16,23,4,11,16,23,
    6,10,15,21,6,10,15,21,6,10,15,21,6,10,15,21};

    uint32_t k[64];
    for(int i = 0; i < 64; i++)
        k[i] = (uint32_t)(fabs(sin(i+1)) * pow(2,32));

    int new_len=((((len+8)/64)+1)*64)-8;

    uint8_t *msg2=calloc(new_len+64,1);
    memcpy(msg2,msg,len);
    msg2[len]=0x80;

    uint64_t bits=len*8;
    memcpy(msg2+new_len,&bits,8);

    for(int offset=0;offset<new_len;offset+=64){

        uint32_t *w=(uint32_t*)(msg2+offset);

        uint32_t a=h0,b=h1,c=h2,d=h3;

        for(int i=0;i<64;i++){

            uint32_t f,g;

            if(i<16){ 
                f = ( b & c ) | ( ( ~ b) & d); 
                g = i; 
            }
            else if(i<32){ f=(d&b)|((~d)&c); g=(5*i+1)%16; }
            else if(i<48){ f=b^c^d; g=(3*i+5)%16; }
            else{ f=c^(b|(~d)); g=(7*i)%16; }

            uint32_t temp=d;
            d=c;
            c=b;

            b=b+leftrotate((a+f+k[i]+w[g]),r[i]);
            a=temp;
        }

        h0+=a; h1+=b; h2+=c; h3+=d;
    }

    digest[0]=h0;
    digest[1]=h1;
    digest[2]=h2;
    digest[3]=h3;
}

void printHash(uint32_t hash[4]){
    for(int i=0;i<4;i++)
        printf("%08x",hash[i]);
    printf("\n");
}

int main(){

    int server_fd,client;
    struct sockaddr_in server;

    char message[1024];
    uint32_t recv_hash[4],calc_hash[4];

    server_fd=socket(AF_INET,SOCK_STREAM,0);

    server.sin_family=AF_INET;
    server.sin_port=htons(8080);
    server.sin_addr.s_addr=INADDR_ANY;

    bind(server_fd,(struct sockaddr*)&server,sizeof(server));
    listen(server_fd,3);

    printf("Server waiting...\n");

    client=accept(server_fd,NULL,NULL);

    recv(client,message,1024,0);
    recv(client,recv_hash,sizeof(recv_hash),0);

    printf("Received Message: %s\n",message);

    printf("Received Hash: ");
    printHash(recv_hash);

    md5((uint8_t*)message,strlen(message),calc_hash);

    printf("Server Calculated Hash: ");
    printHash(calc_hash);

    if(memcmp(recv_hash,calc_hash,sizeof(calc_hash))==0)
        printf("Integrity Verified\n");
    else
        printf("Message Corrupted\n");

    close(client);
}
