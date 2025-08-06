#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <string.h>
#include <arpa/inet.h>
#include <signal.h>

#define PORT 12345

int sock = -1;
volatile int flag_send = 1, flag_recv = 1, flag_connect = 1;

void* send_requests(void* arg) {
    int num = 1;
    while (flag_send) {
        send(sock, &num, sizeof(int), 0);
        printf("SEND. Запрос #%d\n", num);
        num++;
        sleep(1);
    }
    pthread_exit(NULL);
}

void* recv_responses(void* arg) {
    while (flag_recv) {
        clock_t resp;
        ssize_t bytes = recv(sock, &resp, sizeof(clock_t), 0);
        if (bytes > 0) {
            printf("RECV. Ответ: clock = %ld\n", (long)resp);
        }
        sleep(1);
    }
    pthread_exit(NULL);
}

void* connect_server(void* arg) {
    struct sockaddr_in serv_addr = {0};
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    while (flag_connect) {
        if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == 0) {
            struct sockaddr_in addr;
            socklen_t len = sizeof(addr);
            getsockname(sock, (struct sockaddr*)&addr, &len);
            printf("Клиентский сокет: %s:%d\n", inet_ntoa(addr.sin_addr), ntohs(addr.sin_port));

            int flags = fcntl(sock, F_GETFL, 0);
            fcntl(sock, F_SETFL, flags | O_NONBLOCK);

            pthread_t send_thread, recv_thread;
            pthread_create(&send_thread, NULL, send_requests, NULL);
            pthread_create(&recv_thread, NULL, recv_responses, NULL);

            flag_connect = 0;

            pthread_join(send_thread, NULL);
            pthread_join(recv_thread, NULL);
        } else {
            sleep(1);
        }
    }
    pthread_exit(NULL);
}

int main() {
    signal(SIGPIPE, SIG_IGN);
    sock = socket(AF_INET, SOCK_STREAM, 0);

    pthread_t conn_thread;
    pthread_create(&conn_thread, NULL, connect_server, NULL);

    printf("Клиент запущен. Ожидание соединения...\n");
    getchar();

    flag_send = 0;
    flag_recv = 0;
    flag_connect = 0;

    pthread_join(conn_thread, NULL);

    shutdown(sock, 2);
    close(sock);

    printf("Клиент завершён.\n");
    return 0;
}