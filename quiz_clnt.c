/*
 * Project: Multi-threading 기반 온라인 OX 퀴즈 게임
 * Base code: Lab7 multi-threading chat server/client source code
 * AI assistance: 코드 구조 설계, OX 게임 로직 구성, 주석 작성 과정에서 생성형 AI의 도움을 받았음.
 * Thread structure: 기존 Lab7 소스의 pthread_create, pthread_join, pthread_detach, mutex 구조를 유지하여 구현함.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <pthread.h>

#define BUF_SIZE 1024
#define NAME_SIZE 20

void * send_msg(void * arg);
void * recv_msg(void * arg);
void error_handling(char * msg);

char name[NAME_SIZE]="[DEFAULT]";

/*
 * argv[0] = 실행 파일 이름
 * argv[1] = IP 주소
 * argv[2] = port 번호
 * argv[3] = 닉네임
 */
int main(int argc, char *argv[])
{
    int sock;
    struct sockaddr_in serv_addr;
    pthread_t snd_thread, rcv_thread;
    void * thread_return;
    char join_msg[NAME_SIZE+8];

    if(argc!=4) {
        printf("Usage : %s <IP> <port> <name>\n", argv[0]);
        exit(1);
    }

    strncpy(name, argv[3], NAME_SIZE-1);
    name[NAME_SIZE-1] = 0;

    sock=socket(PF_INET, SOCK_STREAM, 0); // 클라이언트 소켓 생성
    if(sock==-1)
        error_handling("socket() error");

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family=AF_INET;
    serv_addr.sin_addr.s_addr=inet_addr(argv[1]);
    serv_addr.sin_port=htons(atoi(argv[2]));

    // connect(): 서버에 접속 (내부적으로 TCP 3-way handshake 수행)
    if(connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr))==-1)
        error_handling("connect() error");

    // 접속 직후 닉네임 등록 메시지 전송. 모든 프로토콜 메시지는 \n 으로 끝낸다.
    snprintf(join_msg, sizeof(join_msg), "JOIN:%s\n", name);
    write(sock, join_msg, strlen(join_msg));

    // [주석4] 클라이언트 송/수신 스레드 생성: 보내는 일과 받는 일이 동시에 가능해야 하므로 분리
    pthread_create(&snd_thread, NULL, send_msg, (void*)&sock);
    pthread_create(&rcv_thread, NULL, recv_msg, (void*)&sock);

    // [주석5] pthread_join(): 두 스레드가 종료될 때까지 메인 스레드를 blocking
    pthread_join(snd_thread, &thread_return);
    pthread_join(rcv_thread, &thread_return);

    close(sock);
    return 0;
}

// AI 도움: 채팅 입력 대신 O/X 답안을 프로토콜 메시지로 변환해 보내도록 Lab7 송신 스레드를 변형하는 과정에서 도움을 받았음.
void * send_msg(void * arg)   // send thread main
{
    int sock=*((int*)arg);
    char input[BUF_SIZE];
    char out[BUF_SIZE];

    while(1)
    {
        fgets(input, BUF_SIZE, stdin);

        if(!strcmp(input,"q\n")||!strcmp(input,"Q\n"))
        {
            // q/Q 입력 시 종료: 서버에 QUIT 알림 후 소켓을 닫고 종료
            write(sock, "QUIT\n", strlen("QUIT\n"));
            close(sock);
            exit(0);
        }
        else if(!strcmp(input,"O\n")||!strcmp(input,"o\n"))
        {
            sprintf(out, "ANS:O\n");           // O/o -> ANS:O
            write(sock, out, strlen(out));
        }
        else if(!strcmp(input,"X\n")||!strcmp(input,"x\n"))
        {
            sprintf(out, "ANS:X\n");           // X/x -> ANS:X
            write(sock, out, strlen(out));
        }
        else
        {
            // 그 외 입력은 무시하고 안내
            fputs("[CLIENT] Type O, X, or q(quit).\n", stdout);
        }
    }
    return NULL;
}

void * recv_msg(void * arg)   // read thread main
{
    int sock=*((int*)arg);
    char buf[BUF_SIZE];
    int str_len;

    while(1)
    {
        str_len=read(sock, buf, BUF_SIZE-1);
        if(str_len<=0)
            return (void*)-1;
        buf[str_len]=0;
        fputs(buf, stdout); // 서버 메시지(문제/결과/점수판/알림)를 출력
    }
    return NULL;
}

void error_handling(char *msg)
{
    fputs(msg, stderr);
    fputc('\n', stderr);
    exit(1);
}
