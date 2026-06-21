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
#include <netinet/in.h>
#include <pthread.h>
#include "quiz_bank.h"

#define BUF_SIZE 1024
#define NAME_SIZE 20
#define MAX_CLNT 256
#define QUIZ_TIME 25

typedef struct {
    int sock;             // 클라이언트 소켓 fd
    char name[NAME_SIZE]; // 닉네임
    int score;            // 점수
    char answer;          // 이번 문제에 제출한 답안('O'/'X')
    int answered;         // 이번 문제에 답안을 제출했는지 여부
    int connected;        // 접속 중 여부
} Player;

Player players[MAX_CLNT];  // 접속 중인 플레이어 목록 (공유 데이터)
int player_cnt = 0;        // 현재 접속자 수 (공유 데이터)
int current_quiz = 0;      // 현재 출제 중인 문제 번호
int quiz_active = 0;       // 퀴즈 진행 중 여부
pthread_mutex_t mutx;      // 공유 데이터 보호용 mutex

void * handle_player(void * arg);
void * quiz_manager(void * arg);
void broadcast_msg(char * msg);
void make_scoreboard(char * buf, int size);
int find_player(int sock);          // sock으로 players[] 인덱스 검색 (호출 전 lock 필요)
void remove_player(int sock, char * out_name); // players[]에서 제거 (호출 전 lock 필요)
void error_handling(char * msg);

int main(int argc, char *argv[])
{
    int serv_sock, clnt_sock;
    struct sockaddr_in serv_adr, clnt_adr;
    socklen_t clnt_adr_sz;;
    pthread_t t_id, quiz_t_id;
    int * clnt_sock_ptr;

    if(argc!=2) {
        printf("Usage : %s <port>\n", argv[0]);
        exit(1);
    }

    pthread_mutex_init(&mutx, NULL); // mutex 초기화

    // [주석1] socket() / bind() / listen() / accept(): TCP 서버 소켓 생성 및 접속 대기
    serv_sock=socket(PF_INET, SOCK_STREAM, 0);
    if(serv_sock==-1)
        error_handling("socket() error");

    memset(&serv_adr, 0, sizeof(serv_adr));
    serv_adr.sin_family=AF_INET;
    serv_adr.sin_addr.s_addr=htonl(INADDR_ANY);
    serv_adr.sin_port=htons(atoi(argv[1]));

    if(bind(serv_sock, (struct sockaddr*) &serv_adr, sizeof(serv_adr))==-1)
        error_handling("bind() error");
    if(listen(serv_sock, 5)==-1)
        error_handling("listen() error");

    // 퀴즈 진행을 전담하는 스레드 생성 (thread1.c의 함수포인터 기반 pthread_create 패턴 활용)
    pthread_create(&quiz_t_id, NULL, quiz_manager, NULL);
    pthread_detach(quiz_t_id);

    while(1)
    {
        clnt_adr_sz=sizeof(clnt_adr);
        clnt_sock=accept(serv_sock, (struct sockaddr*)&clnt_adr,&clnt_adr_sz);
        if(clnt_sock==-1)
            continue; // 한 클라이언트의 문제로 서버 전체가 멈추지 않도록 함

        // [주석6] critical section: 공유 데이터 players[]/player_cnt 에 새 플레이어 추가
        pthread_mutex_lock(&mutx);
        players[player_cnt].sock = clnt_sock;
        players[player_cnt].name[0] = 0;
        players[player_cnt].score = 0;
        players[player_cnt].answer = 0;
        players[player_cnt].answered = 0;
        players[player_cnt].connected = 1;
        player_cnt++;
        pthread_mutex_unlock(&mutx);

        // Lab7 원본과 달리 지역 변수 주소를 그대로 넘기지 않는다.
        // accept() 반복 중 clnt_sock 값이 바뀌어 새 스레드가 잘못된 소켓을 읽는 것을 막기 위해
        // 소켓 값마다 별도 메모리를 malloc 하여 전달한다.
        clnt_sock_ptr = malloc(sizeof(int));
        *clnt_sock_ptr = clnt_sock;

        // [주석2] pthread_create(): 클라이언트별 처리 스레드 생성
        pthread_create(&t_id, NULL, handle_player, (void*)clnt_sock_ptr);
        // [주석3] pthread_detach(): 종료된 스레드 자원을 자동 회수 (join 불필요)
        pthread_detach(t_id);

        printf("Connected client IP: %s \n", inet_ntoa(clnt_adr.sin_addr));
    }
    close(serv_sock);
    pthread_mutex_destroy(&mutx); // 정상 종료 시 mutex 해제
    return 0;
}

// AI 도움: OX 퀴즈 게임 흐름에 맞게 기존 Lab7 채팅 서버의 클라이언트 처리 구조를 변형하는 과정에서 도움을 받았음.
void * handle_player(void * arg)
{
    int clnt_sock=*((int*)arg); // 넘어온 소켓 값을 복사
    free(arg);                  // 복사 후 즉시 free (malloc으로 전달받은 메모리 해제)

    int str_len, idx;
    char buf[BUF_SIZE];
    char acc[BUF_SIZE*2];   // \n 단위 파싱을 위한 누적 버퍼
    int acc_len = 0;
    char line[BUF_SIZE];
    char out[BUF_SIZE];
    char leave_name[NAME_SIZE];
    int quit_flag = 0;

    acc[0] = 0;

    // TCP는 메시지 경계를 보장하지 않으므로 \n 을 기준으로 메시지를 분리해 파싱한다.
    while((str_len=read(clnt_sock, buf, BUF_SIZE-1))>0)
    {
        buf[str_len] = 0;
        if(acc_len + str_len >= (int)sizeof(acc)) acc_len = 0; // 비정상적으로 길면 버퍼 리셋
        memcpy(acc+acc_len, buf, str_len);
        acc_len += str_len;
        acc[acc_len] = 0;

        char * start = acc;
        char * nl;
        while((nl = strchr(start, '\n')) != NULL)
        {
            int line_len = nl - start;
            if(line_len >= BUF_SIZE) line_len = BUF_SIZE-1;
            memcpy(line, start, line_len);
            line[line_len] = 0;
            start = nl + 1;

            if(strncmp(line, "JOIN:", 5)==0)
            {
                // 닉네임 등록 (공유 데이터 접근이므로 mutex 보호)
                pthread_mutex_lock(&mutx);
                idx = find_player(clnt_sock);
                if(idx != -1)
                {
                    strncpy(players[idx].name, line+5, NAME_SIZE-1);
                    players[idx].name[NAME_SIZE-1] = 0;
                }
                pthread_mutex_unlock(&mutx);

                snprintf(out, sizeof(out), "[SERVER] %s joined.\n", line+5);
                broadcast_msg(out);
            }
            else if(strncmp(line, "ANS:", 4)==0)
            {
                char ans = line[4];
                if(ans=='o') ans='O';
                if(ans=='x') ans='X';

                // [주석8] 답안 저장 로직: 퀴즈 진행 중이고 중복 제출이 아닐 때만 저장 (critical section)
                int accepted = 0;
                pthread_mutex_lock(&mutx);
                idx = find_player(clnt_sock);
                if(idx != -1 && quiz_active==1 && players[idx].answered==0
                   && (ans=='O' || ans=='X'))
                {
                    players[idx].answer = ans;     // 답안 저장
                    players[idx].answered = 1;      // 중복 제출 방지 플래그
                    accepted = 1;
                }
                pthread_mutex_unlock(&mutx);

                if(accepted)
                {
                    pthread_mutex_lock(&mutx);
                    idx = find_player(clnt_sock);
                    if(idx != -1)
                        snprintf(out, sizeof(out), "[SERVER] %s submitted answer.\n", players[idx].name);
                    else
                        out[0] = 0;
                    pthread_mutex_unlock(&mutx);
                    broadcast_msg(out);
                }
                else
                {
                    // 퀴즈 비진행 중이거나 중복 제출이면 해당 클라이언트에게만 안내
                    char * notice = "[SERVER] Your answer was ignored (no active quiz or already answered).\n";
                    write(clnt_sock, notice, strlen(notice));
                }
            }
            else if(strncmp(line, "QUIT", 4)==0)
            {
                quit_flag = 1;
                break;
            }
        }

        // 남은(아직 \n 안 온) 부분을 버퍼 앞으로 당김
        acc_len = strlen(start);
        memmove(acc, start, acc_len+1);

        if(quit_flag) break;
    }

    // 접속 종료 처리: players[]에서 제거 후 퇴장 메시지 broadcast (공유 데이터 접근이므로 mutex 보호)
    leave_name[0] = 0;
    pthread_mutex_lock(&mutx);
    remove_player(clnt_sock, leave_name);
    pthread_mutex_unlock(&mutx);

    if(leave_name[0] != 0)
    {
        snprintf(out, sizeof(out), "[SERVER] %s left.\n", leave_name);
        broadcast_msg(out);
    }
    close(clnt_sock);
    return NULL;
}

// AI 도움: OX 퀴즈 출제/채점 흐름(문제 broadcast -> 시간 대기 -> 정답 판정 -> 점수 갱신)을 구성하는 과정에서 도움을 받았음.
void * quiz_manager(void * arg)
{
    int i;
    char out[BUF_SIZE];
    char board[BUF_SIZE];

    // 접속자가 1명 이상 생길 때까지 대기
    while(1)
    {
        pthread_mutex_lock(&mutx);
        int cnt = player_cnt;
        pthread_mutex_unlock(&mutx);
        if(cnt >= 1) break;
        sleep(1);
    }
    sleep(2); // 첫 접속 후 잠시 대기

    for(current_quiz=0; current_quiz<QUIZ_NUM; current_quiz++)
    {
        // 새 문제 시작: 모든 플레이어 답안 상태 초기화 후 퀴즈 활성화 (critical section)
        pthread_mutex_lock(&mutx);
        for(i=0; i<player_cnt; i++)
        {
            players[i].answered = 0;
            players[i].answer = 0;
        }
        quiz_active = 1;
        pthread_mutex_unlock(&mutx);

        // [주석7] OX 문제 출제 로직: quiz_bank.h의 문제를 순차적으로 broadcast
        snprintf(out, sizeof(out), "[Q%d] %s\n", current_quiz+1, quiz_bank[current_quiz].question);
        broadcast_msg(out);

        sleep(QUIZ_TIME); // 답안 제출 시간 대기

        // 시간 종료: 퀴즈 비활성화 후 정답 판정/점수 계산 (critical section)
        // [주석9] 점수 계산 로직: 정답을 맞힌 플레이어 점수 +1
        char correct = quiz_bank[current_quiz].answer;
        pthread_mutex_lock(&mutx);
        quiz_active = 0;
        for(i=0; i<player_cnt; i++)
        {
            if(players[i].connected==1 && players[i].answered==1
               && players[i].answer==correct)
                players[i].score++;
        }
        pthread_mutex_unlock(&mutx);

        // 정답/해설 broadcast
        snprintf(out, sizeof(out), "[RESULT] Answer: %c\n", correct);
        broadcast_msg(out);
        snprintf(out, sizeof(out), "[EXPLANATION] %s\n", quiz_bank[current_quiz].explanation);
        broadcast_msg(out);

        // [주석10] 점수판 broadcast 로직: 현재 점수판 생성 후 모든 클라이언트에 전송
        make_scoreboard(board, sizeof(board));
        snprintf(out, sizeof(out), "[SCOREBOARD]\n");
        strncat(out, board, sizeof(out) - strlen(out) - 1);
        broadcast_msg(out);

        sleep(3); // 다음 문제까지 잠시 대기
    }

    // 모든 문제 종료: 최종 점수판 전송
    make_scoreboard(board, sizeof(board));
    snprintf(out, sizeof(out), "[FINAL SCOREBOARD]\n");
    strncat(out, board, sizeof(out) - strlen(out) - 1);
    broadcast_msg(out);

    return NULL;
}

// 점수판 문자열 생성: players[] 읽기는 mutex 보호
void make_scoreboard(char * buf, int size)
{
    int i;
    char line[NAME_SIZE+32];
    buf[0] = 0;

    pthread_mutex_lock(&mutx); // [주석6] critical section: 점수판 생성 시 players[] 읽기
    for(i=0; i<player_cnt; i++)
    {
        if(players[i].connected==1 && players[i].name[0]!=0)
        {
            snprintf(line, sizeof(line), "%s: %d\n", players[i].name, players[i].score);
            if((int)(strlen(buf)+strlen(line)) < size-1)
                strcat(buf, line);
        }
    }
    pthread_mutex_unlock(&mutx);
}

/*
 * broadcast_msg(): connected==1 인 모든 클라이언트에게 msg 전송.
 * mutex를 잡은 채 write()를 호출하지 않는다. write()는 블로킹될 수 있어
 * 그동안 다른 스레드가 공유 데이터에 접근하지 못해 서버가 멈춘 것처럼 보일 수 있기 때문이다.
 * 순서: 1) lock  2) 접속 중 소켓을 지역 배열에 복사  3) unlock  4) lock 밖에서 write()
 */
void broadcast_msg(char * msg)
{
    int i;
    int socks[MAX_CLNT];
    int n = 0;
    int len = strlen(msg);

    // 1) lock  2) connected==1 소켓을 지역 배열에 복사  3) unlock
    pthread_mutex_lock(&mutx); // [주석6] critical section: broadcast 대상 소켓 배열 접근
    for(i=0; i<player_cnt; i++)
    {
        if(players[i].connected==1)
            socks[n++] = players[i].sock;
    }
    pthread_mutex_unlock(&mutx);

    // 4) 복사된 소켓 배열을 대상으로 lock 구간 밖에서 write() 수행
    for(i=0; i<n; i++)
    {
        if(write(socks[i], msg, len) <= 0)
        {
            // write() 실패 시 해당 클라이언트 제거는 별도로 mutex를 다시 잡고 처리
            char dummy[NAME_SIZE];
            pthread_mutex_lock(&mutx);
            remove_player(socks[i], dummy);
            pthread_mutex_unlock(&mutx);
        }
    }
}

// sock 으로 players[] 인덱스를 찾는다. 없으면 -1. (호출 전 반드시 mutex lock 상태여야 함)
int find_player(int sock)
{
    int i;
    for(i=0; i<player_cnt; i++)
        if(players[i].sock==sock)
            return i;
    return -1;
}

// players[]에서 sock 을 가진 플레이어를 제거하고 닉네임을 out_name으로 반환.
// (호출 전 반드시 mutex lock 상태여야 함)
void remove_player(int sock, char * out_name)
{
    int i;
    out_name[0] = 0;
    for(i=0; i<player_cnt; i++)
    {
        if(players[i].sock==sock)
        {
            strcpy(out_name, players[i].name);
            while(i < player_cnt-1)
            {
                players[i] = players[i+1]; // 뒤 원소를 앞으로 당겨 빈자리 채움
                i++;
            }
            player_cnt--;
            break;
        }
    }
}

void error_handling(char * msg)
{
    fputs(msg, stderr);
    fputc('\n', stderr);
    exit(1);
}
