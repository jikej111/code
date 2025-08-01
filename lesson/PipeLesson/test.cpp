#include<iostream>
#include<unistd.h>
#include<string>
#include<cerrno>
#include<cstring>
#include<sys/wait.h>
#include<sys/types.h>

using namespace std;

const int size=1024;
//定义，一个全局变量缓冲区，fork之后，子进程可以继承，是否也是一种通信
//不是，这样的话，只能给是父->子且会发生写时拷，父子之间的数据各自无法看到
string GetOtherMessage()
{
    static int cnt=0;
    string messageid=to_string(cnt);
    cnt++;
    pid_t self_id=getpid();
    string stringpid=to_string(self_id);
    string message=" messageid:";
    message+=messageid;
    message+=" stringid:";
    message+=stringpid;
    return message;

}

void SubProcessWrite(int wfd)
{
    string message="Father,I am your son";
    // while(true)
    // {
    //     string info=message+GetOtherMessage();
    //     write(wfd,info.c_str(),info.size());
    //     //cerr<<info<<endl;
    //     sleep(1);//子进程写慢一点

    // } 
    // int pipesize=0;
    // while(true)
    // {
    //     char c='a';
    //     write(wfd,&c,1);
    //     cout<<"pipesize:"<<++pipesize<<endl;
    //     break;
    // }
    char a='A';
    int pipesize=0;
    while(true)
    {
        write(wfd,&a,1);
        cout<<"pipesize: "<<++pipesize<<" a:"<<a++<<endl;
        if(a=='G') break;
        sleep(1);
    }
    cout<<"child quit"<<endl;
}

void FatherProcessRead(int rfd)
{
    //sleep(500);
    char buffer[size];
    while(true)
    {
        size_t n=read(rfd,buffer,sizeof(buffer)-1);     
        if(n>0)
        {
            buffer[n]=0;
            cout<<"father get meesage:"<<buffer<<endl;
        }
        if(n==0)
        {
            cout<<"father return n: "<<n<<endl;
            break;
        }
        if(n<0)
        {
            cout<<"father read fail,father quit"<<endl;
            break;
        }
    }
    
}

int main()
{
    //1.创建管道
    int pipefd[2];//输入型参数
    int n=pipe(pipefd);
    if(n!=0)
    {   
        cout<<"errno:"<<errno<<":"<<"errstring:"<<strerror(errno)<<endl;
        return 1;
    }
    cout<<"pipefd[0]:"<<pipefd[0]<<" "<<"pipefd[1]:"<<pipefd[1]<<endl;
    //pipefd[0]:表示读数据（嘴巴）  pipefd[1]:表示写数据（笔）    
    sleep(1);

    pid_t id=fork();
    if(id==0)
    {
        sleep(1);
        cout<<"子进程关闭不用的文件，准备发消息了"<<endl;
        //子进程(写)
        //2.关闭不用的fd
        close(pipefd[0]);
        if(fork()>0) exit(0);
        //在子进程中创建子进程（孙子进程）
        //3.进行相关读写操作
        SubProcessWrite(pipefd[1]);
        close(pipefd[1]);
        exit(0);
    }
    //父进程（读）
    sleep(1);
    cout<<"父进程关闭不用的文件，准备接收消息了"<<endl;
    close(pipefd[1]);
    FatherProcessRead(pipefd[0]);
    close(pipefd[0]);
    //父进程等待子进程
    pid_t rid=waitpid(id,nullptr,0);
    if(rid>0)
    {
        cout<<"wait child process done"<<endl;
    }
    return 0;
}
