#include "csapp.h"  // 소켓 helper, 이름 변환 함수, wrapper 함수 선언 포함

void echo(int connfd);  // 실제 echo 서비스는 echo.c에 있으므로 함수 원형만 선언

int main(int argc, char **argv)
{
    int listenfd, connfd;  // listenfd: 대기용 소켓, connfd: 클라이언트 1명과 통신용 소켓
    socklen_t clientlen;   // accept에 넘길 클라이언트 주소 구조체 길이
    struct sockaddr_storage clientaddr; /* 어떤 주소 형식이 와도 담을 만큼 충분히 큰 구조체 */
    char client_hostname[MAXLINE], client_port[MAXLINE]; // 사람이 읽을 수 있는 호스트/포트 문자열

    if (argc != 2) {  // 실행 인자는 프로그램명 + port, 총 2개여야 함
        fprintf(stderr, "usage: %s <port>\n", argv[0]); // 사용법 출력
        exit(0);  // 인자가 틀리면 종료
    }

    listenfd = Open_listenfd(argv[1]); // 주어진 포트에서 연결 요청을 기다릴 listening fd 생성

    while (1) { // 서버는 계속 실행되므로 무한 루프
        clientlen = sizeof(struct sockaddr_storage); // accept 전에 clientaddr 구조체 길이 지정

        connfd = Accept(listenfd, (SA *)&clientaddr, &clientlen);
        // 연결 요청 하나를 수락하고, 클라이언트와 실제 통신할 새 fd(connfd)를 얻음
        // 동시에 clientaddr 안에 "누가 접속했는지" 주소 정보가 채워짐

        Getnameinfo((SA *)&clientaddr, clientlen,
                    client_hostname, MAXLINE,
                    client_port, MAXLINE, 0);
        // clientaddr 안의 소켓 주소를 사람이 읽을 수 있는
        // 호스트명 / 포트 문자열로 변환

        printf("Connected to (%s, %s)\n", client_hostname, client_port);
        // 서버 콘솔에 누가 접속했는지 로그 출력

        echo(connfd);  // 이 클라이언트가 보내는 줄들을 읽고 그대로 다시 보내는 서비스 수행

        Close(connfd); // 클라이언트 1명 처리가 끝났으니 그 연결만 닫음
    }

    exit(0); // 실제론 while(1) 때문에 거의 도달하지 않음
}