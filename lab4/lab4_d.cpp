#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <iostream>

using namespace std;

int main(int argc, char *argv[], char *envp[]) {

    cout<<"Дочерний процесс:"<<" PID ="<<getpid()<<" PPID ="<<getppid()<<endl;

    for (int i = 0; i < argc; i++) {
        cout<<"Аргументы:"<<argv[i]<<" ";
        sleep(1);
    }

    cout<<"Переменные окружения: "<<endl;
    for (int i = 0; envp[i] != NULL; i++) {
        cout<<envp[i]<<" ";
    }

    cout<<"Дочерний процесс завершен"<<endl;
    exit(5);
}