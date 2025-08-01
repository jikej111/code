#pragma once
#include<iostream>
#include<ctime>
#include<cstdlib>
#include<sys/types.h>
#include<unistd.h>
using namespace std;
#define NUM 3//制定函数指针数组大小为3

typedef void (*task_t)();//定义一个函数指针类型，名为task_t

task_t tasks[NUM];//函数指针类型的数组

void Print_Task()
{
    cout<<"I am print"<<endl;
}

void Down_Task()
{
    cout<<"I am down task"<<endl;
}

void Flush_Task()
{
    cout<<"I am flush task"<<endl;
} 

void Init_Task()//初始化模块
{
    srand(time(nullptr)^getpid());
    tasks[0]=Print_Task;
    tasks[1]=Down_Task;
    tasks[2]=Flush_Task;
}

void Excute_Task(int number)//执行模块
{
    if(number<0||number>2) return ;
    tasks[number]();//通过函数指针的方式直接去调用
}

int Select_Task()
{
    return rand()%NUM;
}

//优化一：使用dup2重定向，从以前的pipifd[0]读数据，到现在直接从键盘读数据
void work()
{
    while (true)
    {
        int command = 0;
        int n = read(0, &command, sizeof(command));
        if (n == sizeof(int)) // 获取到命令，直接执行命令
        {
            cout << "pid:" << getpid() << "header task:" << endl;
            Excute_Task(command);
        }
        else if (n == 0) // 读到末尾，退出循环。返回到主函数，关闭pipefd[1],达到退出子进程的目的
        {
            cout << "pid:" << getpid() << "subprocess quit" << endl;
            break;
        }
    }
}