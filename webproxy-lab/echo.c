#include "csapp.h"  // RIO 함수와 wrapper 함수 선언 포함

void echo(int connfd)
{
    size_t n;         // 한 번 읽은 바이트 수
    char buf[MAXLINE]; // 한 줄을 담을 버퍼
    rio_t rio;        // connfd 전용 RIO 버퍼 상태 구조체

    Rio_readinitb(&rio, connfd); // connfd를 읽기 위한 버퍼드 입력 상태 초기화

    while ((n = Rio_readlineb(&rio, buf, MAXLINE)) != 0) {
        // 클라이언트가 보낸 텍스트 한 줄을 읽음
        // EOF면 0이 반환되므로 루프 종료

        printf("server received %d bytes\n", (int)n);
        // 서버 쪽 콘솔에 로그 출력
        // (클라이언트에게 보내는 데이터가 아니라 서버 확인용 메시지)

        Rio_writen(connfd, buf, n);
        // 방금 받은 줄을 그대로 다시 클라이언트에게 보냄
        // 이 한 줄이 "echo" 동작 그 자체임
    }
}