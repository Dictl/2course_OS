#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <signal.h>
#include <string.h>
#include <time.h>

int flag = 1;
int msgid;
clock_t start;
pid_t other_pid;
pthread_t thread;

typedef struct {
    long mtype;
    char buff[256];
} TMessage;

void handle_signal(int sig) {
    printf("Получен сигнал завершения. Завершаем работу.\n");
    flag = 0;
}

void *thread_func(void *arg) {
    TMessage message;
    message.mtype = 1;

    while (flag) {
        clock_t now = clock();
        double seconds = (double)(now - start) / CLOCKS_PER_SEC;

        snprintf(message.buff, sizeof(message.buff), "Время: %.4lf сек", seconds);
        printf("%s\n", message.buff);

        if (msgsnd(msgid, &message, sizeof(message.buff), IPC_NOWAIT) == -1) {
            perror("Ошибка отправки сообщения");
        }

        sleep(1);
    }

    pthread_exit((void*)1);
}

int main() {
    printf("Программа 1 начала работу\n");
    start = clock();

    key_t key = ftok("lab7", 'A');
    if (key == -1) {
        perror("Ошибка ftok");
        exit(1);
    }

    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("Ошибка msgget");
        exit(1);
    }

    struct sigaction sa;
    sa.sa_handler = handle_signal;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGUSR1, &sa, NULL) == -1) {
        perror("Ошибка установки обработчика сигнала");
        exit(1);
    }

    // Отправка своего PID
    TMessage pidMessage;
    pidMessage.mtype = 2;
    snprintf(pidMessage.buff, sizeof(pidMessage.buff), "%d", getpid());
    if (msgsnd(msgid, &pidMessage, sizeof(pidMessage.buff), IPC_NOWAIT) == -1) {
        perror("Ошибка отправки PID");
    }

    // Получение PID другой программы
    if (msgrcv(msgid, &pidMessage, sizeof(pidMessage.buff), 3, 0) == -1) {
        perror("Ошибка получения PID");
        exit(1);
    }
    other_pid = atoi(pidMessage.buff);
    printf("Получен PID другой программы: %d\n", other_pid);

    if (pthread_create(&thread, NULL, thread_func, NULL) != 0) {
        perror("Ошибка создания потока");
        exit(1);
    }

    getchar();
    flag = 0;

    if (kill(other_pid, SIGUSR2) == -1) {
        perror("Ошибка отправки сигнала");
    }

    pthread_join(thread, NULL);
    msgctl(msgid, IPC_RMID, NULL);
    printf("Программа завершена.\n");
    return 0;
}