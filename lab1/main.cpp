#include <iostream>
#include <pthread.h>
#include <unistd.h>

using namespace std;
pthread_t id1, id2;
typedef struct{
    int flag;
    int num;
} thread_args;

void *proc1(void *args) {
    printf("Поток 1 начал работу\n");
    thread_args *targs = (thread_args *)args; 
    while (targs->flag == 0) {
        cout<< targs->num;
        fflush(stdout);
        sleep(1);
    }
    pthread_attr_t attr;
    pthread_getattr_np(pthread_self(), &attr);  // Получаем текущие атрибуты потока

    int detachstate;
    size_t stacksize;
    int policy;
    struct sched_param param;

    pthread_attr_getdetachstate(&attr, &detachstate);
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_getschedpolicy(&attr, &policy);
    pthread_attr_getschedparam(&attr, &param);

    printf("Атрибуты потока:\n");
    printf("  Состояние отделения: %s\n", detachstate == PTHREAD_CREATE_JOINABLE ? "PTHREAD_CREATE_JOINABLE" : "PTHREAD_CREATE_DETACHED");
    printf("  Размер стека: %zu байт\n", stacksize);
    printf("  Политика планирования: %s\n",
        policy == SCHED_OTHER ? "SCHED_OTHER" :
        policy == SCHED_FIFO ? "SCHED_FIFO" :
        policy == SCHED_RR ? "SCHED_RR" : "UNKNOWN");
    printf("  Приоритет: %d\n", param.sched_priority);
    pthread_attr_destroy(&attr);

    pthread_exit((void*)1);
}

void *proc2(void *args) {
    printf("Поток 2 начал работу\n");
    thread_args *targs = (thread_args *)args; 
    while (targs->flag == 0) {
        cout<< targs->num;
        fflush(stdout);
        sleep(1);
    }
    pthread_exit((void*)2);
}

int main() {
    printf("Программа начала работу\n");
    thread_args args1;
    thread_args args2;
    args1.flag = 0;
    args1.num = 1;
    args2.flag = 0;
    args2.num = 2;
    int *exitcode1, *exitcode2;
    printf("Нажмите ENTER для завершения работы\n");
    pthread_create(&id1, NULL, proc1, &args1);
    pthread_create(&id2, NULL, proc2, &args2);
    getchar();
    args1.flag = 1;
    args2.flag = 1;
    pthread_join(id1, (void**)&exitcode1);
    printf("exitcode = %p\n",exitcode1);
    printf("Поток 1 закончил работу\n");
    pthread_join(id2, (void**)&exitcode2);
    printf("exitcode = %p\n",exitcode2);
    printf("Поток 2 закончил работу\n");
    sleep(3);
    printf("Программа завершена\n");
    return 0;
}