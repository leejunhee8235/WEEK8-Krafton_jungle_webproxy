// 명령행에서 host, port 받기
// -> 서버에 연결하기
// -> RIO 버퍼 초기화
// -> stdin에서 한 줄 읽기
// -> 서버에 보내기
// -> 서버가 돌려준 한 줄 읽기
// -> stdout에 출력하기
// -> EOF가 나면 닫고 종료

#include "csapp.h"

int main(int argc, char **argv){
    int clientfd;
    char *host, *port, buf[MAXLINE];
    rio_t rio;

    if(argc != 3){
        fprintf(stderr, "usage: %s <host> <port>\n",argv[0]);
        exit(1);
    }
    host = argv[1];
    port = argv[2];

    clientfd = Open_clientfd(host, port);
    Rio_readinitb(&rio, clientfd);

    while(Fgets(buf, MAXLINE, stdin)!= NULL){
        Rio_writen(clientfd, buf, strlen(buf));
        Rio_readlineb(&rio, buf, MAXLINE);
        Fputs(buf, stdout);
    }

    Close(clientfd);
    exit(0);

}