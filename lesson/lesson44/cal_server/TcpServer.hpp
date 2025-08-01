#pragma once
#include<iostream>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<cstring>
#include<string>
#include<sys/wait.h>
#include<functional>

#include"log.hpp"
#include"Socket.hpp"
#include"InetAddr.hpp"
#include"Thread.hpp"

using namespace socket_ns;
using namespace log_ns;
using namespace ThreadMoudle;
using server_io_t = std::function<void(SockSPtr,InetAddr&)>;

const static int gsockfd=-1; 
//const static int gbacklog=8;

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
    TcpServer(server_io_t server,uint16_t port)
    :_server(server),_port(port)
    ,_listensockfd(std::make_shared<TcpSocket>()),_isrunning(false)
    {
        _listensockfd->BuildListenSocket(_port);//创建聆听套接字
    }

   

//内部类
class ThreadData
{
public:
    ThreadData(TcpServer* self,SockSPtr sockfd,InetAddr addr)
    :_self(self),_sockfd(sockfd),_addr(addr)
    {

    }
public:
    TcpServer* _self;
    SockSPtr _sockfd;
    InetAddr _addr;
};

   static void* Excute(void* args)
    {
        ThreadData* td=static_cast<ThreadData*>(args);
        pthread_detach(pthread_self());
        td->_self->_server(td->_sockfd,td->_addr);
        td->_sockfd->Close();
        delete td;
        return nullptr;
    }

    void Loop()
    {
        _isrunning=true;
        while(_isrunning)
        {
            InetAddr client;
            //1.获取新链接
            SockSPtr newsockfd=_listensockfd->Accept(&client);
            if(newsockfd==nullptr)
            {
                LOG(WARNING,"accept error\n");
                continue;
            }
           
            LOG(INFO,"link %s success sockfd:%d \n",client.AddrStr().c_str(),newsockfd->Sockfd());
           

            //2.多线程采取线程分离
            pthread_t tid;
            ThreadData* td=new ThreadData(this,newsockfd,client);
            pthread_create(&tid,nullptr,Excute,(void*)td);

        }
        _isrunning=false;
    }

    ~TcpServer()
    {

    }
private:
    uint16_t _port;//端口号
    SockSPtr _listensockfd;
    bool _isrunning;
    server_io_t _server;//回调函数
};
