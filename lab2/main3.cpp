#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

using namespace std;
pthread_t id1, id2;
pthread_mutex_t mutex;
pthread_mutexattr_t attr;
typedef struct{
    int flag;
    int num;
} thread_args;

void *proc1(void *args) {
    printf("Поток 1 начал работу\n");
    thread_args *targs = (thread_args *)args;
    while (targs->flag == 0) {
        pthread_mutex_lock(&mutex);
        for (int i=0; i<10; i++) {//критический участок
            cout<< targs->num;
            fflush(stdout);
            i++;
            sleep(1);
        }//критический участок закончен
        pthread_mutex_unlock(&mutex);
        sleep(1);
    }
    pthread_exit((void*)1);
}

void *proc2(void *args) {
    printf("Поток 2 начал работу\n");
    thread_args *targs = (thread_args *)args;
    while (targs->flag == 0) {
        while ( 1 ) {
        int rv = pthread_mutex_trylock(&mutex);
        if (rv == 0) {
            break;
         }else{
            printf("ошибка %s\n", strerror(rv));
            sleep(1);
         }
        }
        for (int i=0; i<10; i++) {//критический участок
            cout<< targs->num;
            fflush(stdout);
            i++;
            sleep(1);
        }//критический участок закончен
        pthread_mutex_unlock(&mutex);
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
    pthread_mutex_init(&mutex, &attr);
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
    pthread_mutex_destroy(&mutex);
    printf("Программа завершена\n");
    return 0;
}