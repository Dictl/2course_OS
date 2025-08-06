#include <sys/queue.h>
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

struct entry {
    int data;
    STAILQ_ENTRY(entry) entries;
};
STAILQ_HEAD(stailhead, entry);
struct stailhead request_queue;
pthread_mutex_t queue_mutex = PTHREAD_MUTEX_INITIALIZER;

int listen_sock = -1, client_sock = -1;
volatile int flag_received = 1, flag_transfer = 1, flag_waiting = 1;

void* receive_requests(void* arg) {
    while (flag_received) {
        int recv_data;
        ssize_t bytes = recv(client_sock, &recv_data, sizeof(int), 0);
        if (bytes > 0) {
            struct entry* elem = (struct entry*)malloc(sizeof(struct entry));
            elem->data = recv_data;
            pthread_mutex_lock(&queue_mutex);
            STAILQ_INSERT_TAIL(&request_queue, elem, entries);
            pthread_mutex_unlock(&queue_mutex);
            printf("RECV. Принят запрос #%d\n", recv_data);
        }
        sleep(1);
    }
    pthread_exit(NULL);
}

void* process_requests(void* arg) {
    while (flag_transfer) {
        pthread_mutex_lock(&queue_mutex);
        struct entry* elem = STAILQ_FIRST(&request_queue);
        if (elem) {
            STAILQ_REMOVE_HEAD(&request_queue, entries);
        }
        pthread_mutex_unlock(&queue_mutex);

        if (elem) {
            clock_t clk = clock();
            send(client_sock, &clk, sizeof(clock_t), 0);
            printf("SEND. Ответ на запрос #%d: clock = %ld\n", elem->data, (long)clk);
            free(elem);
        } else {
            sleep(1);
        }
    }
    pthread_exit(NULL);
}

void* wait_connections(void* arg) {
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    while (flag_waiting) {
        client_sock = accept(listen_sock, (struct sockaddr*)&client_addr, &client_len);
        if (client_sock >= 0) {
            printf("Клиент подключился: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
            int flags = fcntl(client_sock, F_GETFL, 0);
            fcntl(client_sock, F_SETFL, flags | O_NONBLOCK);

            pthread_t recv_thread, proc_thread;
            pthread_create(&recv_thread, NULL, receive_requests, NULL);
            pthread_create(&proc_thread, NULL, process_requests, NULL);

            flag_waiting = 0;

            pthread_join(recv_thread, NULL);
            pthread_join(proc_thread, NULL);
        } else {
            sleep(1);
        }
    }
    pthread_exit(NULL);
}

int main() {
    signal(SIGPIPE, SIG_IGN);
    STAILQ_INIT(&request_queue);

    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    struct sockaddr_in serv_addr = {0};
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    bind(listen_sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr));
    listen(listen_sock, 1);

    int flags = fcntl(listen_sock, F_GETFL, 0);
    fcntl(listen_sock, F_SETFL, flags | O_NONBLOCK);

    pthread_t wait_thread;
    pthread_create(&wait_thread, NULL, wait_connections, NULL);

    printf("Сервер запущен. Ожидание соединения...\n");
    getchar();

    flag_received = 0;
    flag_transfer = 0;
    flag_waiting = 0;

    pthread_join(wait_thread, NULL);

    if (client_sock >= 0) {
        shutdown(client_sock, 2);
        close(client_sock);
    }
    close(listen_sock);

    struct entry* n1 = STAILQ_FIRST(&request_queue);
    while (n1) {
        struct entry* n2 = STAILQ_NEXT(n1, entries);
        free(n1);
        n1 = n2;
    }
    STAILQ_INIT(&request_queue);

    printf("Сервер завершён.\n");
    return 0;
}