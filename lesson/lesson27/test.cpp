#include<iostream>
#include<cstring>
#include<cerrno>
#include<unistd.h>
#include<sys/wait.h>
#include<string>
#define size 1024

std::string GetOtherMessage()
{
    static int cent=0;
    std::string messageid=std::to_string(cent);
    cent++;

    pid_t selfpid=getpid();
    std::string messagepid=std::to_string(selfpid);

    std::string message="messageid:";
    message+=messageid;
    message+=messagepid;
    return message;
}

void SubProcessWrite(int wfd)
{
    std::string message="father,I am your son ";
    int pipesize=0;
    char c='A';
    while(true)
    {
        std::string info=message+GetOtherMessage();
        write(wfd,info.c_str(),sizeof(info));
        sleep(1);

        // write(wfd,&c,sizeof(c));
        // std::cout<<"pipesize: "<<pipesize++<<"write character is: "<<c++<<std::endl;
        // if(c=='G')
        // break;
    }
}

void FatherProcessRead(int rfd)
{
    char inbuffer[size];
    while(true)
    {
        ssize_t n=read(rfd,inbuffer,sizeof(inbuffer)-1);
        if(n>0)
        {
            inbuffer[n]=0;
            std::cout<<"father process get message:"<<inbuffer<<std::endl;
        }
        else if (n==0)
        {
            //表示写端已经退出，读端已经读到文件的末尾
            std::cout<<"client quit,father get return val"<<n<<" "<<" father quit too"<<std::endl;
            break;
        }else
        {
            //读取失败
            std::cout<<"reader error"<<std::endl;
            break;
        }

        sleep(1);
        break;
    }
}

int main()
{
    //创建管道
    int pipefd[2];
    int n=pipe(pipefd);
    if(n!=0)
    {
        std::cout<<"errno"<<errno<<" "<<"errstring"<<strerror(errno)<<std::endl;
        return 1;
    }
    std::cout<<"pipefd[0]:"<<pipefd[0]<<" "<<"pipefd[1]:"<<pipefd[1]<<std::endl;

    //创建子进程
    pid_t id=fork();
    if(id==0)
    {
        //子进程---(写)
        std::cout<<"子进程已经关闭了读端，准备发消息"<<std::endl;
        close(pipefd[0]);
        SubProcessWrite(pipefd[1]);
        sleep(1);

    }
    //父进程---(读)
    std::cout<<"父进程已经关闭了写端，准备收消息"<<std::endl;
    sleep(1);
    close(pipefd[1]);
    FatherProcessRead(pipefd[0]);
    std::cout<<"5s,father process close rfd "<<std::endl;
    sleep(5);
    close(pipefd[0]);

    int status=0;
    pid_t rid=waitpid(id,&status,0);
    if(rid>0)
    {
        std::cout<<"wait child process done,exit signal: "<<(status&0x7f)<<std::endl;
    }


    return 0;
}  