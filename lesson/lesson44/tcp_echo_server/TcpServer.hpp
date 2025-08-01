#pragma once
#include<iostream>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<cstring>
#include<string>
#include<sys/wait.h>

#include"log.hpp"
#include"InetAddr.hpp"
#include"Thread.hpp"
#include"ThreadPool.hpp"

using namespace log_ns;
using namespace ThreadMoudle;
using task_t =std::function<void()>;

const static int gsockfd=-1; 
const static int gbacklog=8;

enum
{
    SOCKET_ERRTOR,
    BIND_ERROR,
    LISTEN_ERROR
};

class TcpServer
{
public:
    //外界调用的时候:./tcpserver 8899
    TcpServer(uint16_t port)
    :_port(port),_listensockfd(gsockfd),_isrunning(false)
    {

    }

    void InitSerever()
    {
        //1.创建sockfd并设置sockaddr
        _listensockfd=socket(AF_INET,SOCK_STREAM,0);
        if(_listensockfd<0)
        {
            LOG(FATAL,"create sockfd error\n");
            exit(SOCKET_ERRTOR);
        }
        LOG(INFO,"socket create success\n");
        int op = 1;
        setsockopt(_listensockfd, SOL_SOCKET, SO_REUSEADDR, &op, sizeof(op));
        struct sockaddr_in local;
        memset(&local,0,sizeof(local));
        local.sin_family=AF_INET;
        local.sin_port=htons(_port);
        local.sin_addr.s_addr=INADDR_ANY;
        std::cout<<"heheh"<<std::endl;
        //2、bind sockfd和scokaddr  bind()函数
        if(bind(_listensockfd,(struct sockaddr*)&local,sizeof(local))<0)
        {
            LOG(FATAL,"bind sockfd error\n");
            exit(BIND_ERROR);
        }
        LOG(INFO,"bind sockfd success\n");
        //3、获取链接accept()函数
        if(listen(_listensockfd,gbacklog)<0)
        {
            LOG(FATAL,"listen error\n");
            exit(LISTEN_ERROR);
        }
        LOG(INFO,"listen success\n");

    }

    void Server(int sockfd,InetAddr addr)
    {
        //长服务
        while(true)
        {
            char inbuffer[1024];
            ssize_t n=read(sockfd,inbuffer,sizeof(inbuffer)-1);
            if(n>0)
            {
                inbuffer[n]=0;
                LOG(INFO,"get massage from client %s,message is %s\n",addr.AddrStr().c_str(),inbuffer);
                std::string echo_string ="[server echo]# ";
                echo_string+=inbuffer;

                //写文件
                write(sockfd,echo_string.c_str(),sizeof(echo_string));
            }
            else if(n==0)//读到文件结尾
            {
                LOG(INFO,"client %s quit",addr.AddrStr().c_str());
                break;
            }
            else
            {
                LOG(ERROR,"read error\n");
                break;
            }
        }
    }

//内部类
class TcpServerData
{
public:
    TcpServerData(TcpServer* self,int sockfd,InetAddr addr)
    :_self(self),_sockfd(sockfd),_addr(addr)
    {

    }
public:
    TcpServer* _self;
    int _sockfd;
    InetAddr _addr;
};

   static void* Excute(void* args)
    {
        TcpServerData* td=static_cast<TcpServerData*>(args);
        pthread_detach(pthread_self());
        td->_self->Server(td->_sockfd,td->_addr);
        delete td;
        return nullptr;
    }

    void Loop()
    {
        _isrunning=true;
        while(_isrunning)
        {
            struct sockaddr_in client;
            socklen_t len=sizeof(client);
            //1.获取新链接
            int sockfd=accept(_listensockfd,(struct sockaddr*)&client,&len);
            if(sockfd<0)
            {
                LOG(WARNING,"accept error\n");
                sleep(1);
                continue;
            }
            InetAddr addr(client);
            LOG(INFO,"link %s success sockfd:%d \n",addr.AddrStr().c_str(),sockfd);
            //0.version 0
            //Server(sockfd,addr);

            // //1.version 1(多进程版本)
            // int id=fork();
            // if(id==0)
            // {
            //     //child进程
            //     fork();
            //     exit(0);

            //     //孙子进程
            //     Server(sockfd,addr);
            // }
            // //father进程
            // int n=waitpid(id,nullptr,0);
            // if(n>0)
            // {
            //     LOG(INFO,"wait success\n");
            //     exit(0);
            // }

            //2.多线程采取线程分离
            // pthread_t tid;
            // TcpServerData* td=new TcpServerData(this,sockfd,addr);
            // pthread_create(&tid,nullptr,Excute,(void*)td);

            //3、线程池版本
            // task_t t=std::bind(&TcpServer::Server,this,sockfd,addr);
            // ThreadPool<task_t>::GetInstance()->Equeue(t);
        }
        _isrunning=false;
    }

    ~TcpServer()
    {

    }
private:
    uint16_t _port;//端口号
    int _listensockfd;
    bool _isrunning;
};
