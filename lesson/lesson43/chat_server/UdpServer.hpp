#pragma once
#include<iostream>
#include<unistd.h>
#include<string>
#include<cstring>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<functional>

#include"nocopy.hpp"
#include"log.hpp"
#include"LockGuard.hpp"
#include"InetAddr.hpp"

using namespace log_ns;
using server_t=std::function<void(int ,const std::string message,InetAddr& who)>;

static const  int gsockfd=-1;   
static const uint16_t glocalport=8888;

enum{

    SOCKET_ERROR=1,
    BIND_ERROR

};

class UdpServer:public nocopy
{
public:
    // UdpServer(const std::string& localip,const uint16_t localport=glocalport)
    // :_sockfd(gsockfd),_localport(localport),_localip(localip),_isrunning(false)
    // {

    // }

    UdpServer(server_t func,const uint16_t localport)
    :_func(func),_sockfd(gsockfd),_localport(localport),_isrunning(false)
    {

    }

    void InitServer()
    {
        //1.创建socket
        _sockfd=socket(AF_INET,SOCK_DGRAM,0);
        if(_sockfd<0)
        {
            LOG(FATAL,"socket error\n");
            exit(SOCKET_ERROR);
        }
        LOG(DEBUG,"socket create success,sockfd=%d\n",_sockfd);
        //2.bind
        struct sockaddr_in local;
        local.sin_family=AF_INET;
        local.sin_port=htons(_localport);//主机序列转为网络序列
        //local.sin_addr.s_addr=inet_addr(_localip.c_str());//1.转为四字节  2.需要网络序列的ip
        local.sin_addr.s_addr=INADDR_ANY;
        //调用bind函数
        int n= bind(_sockfd,(struct sockaddr*)&local,sizeof(local));
        if(n<0)
        {
            LOG(FATAL,"bind error\n");
            exit(BIND_ERROR);
        }
        LOG(DEBUG,"socket bind success\n");

    }

    void Start()
    {
        _isrunning=true;
        char message[1024];
        while(_isrunning)
        {
            struct sockaddr_in peer;
            socklen_t len=sizeof(peer);
            ssize_t n= recvfrom(_sockfd,message,sizeof(message)-1,0,(struct sockaddr*)&peer,&len);
            if(n>0)
            {
                InetAddr addr(peer);

                message[n]=0;
                LOG(DEBUG,"[%s]# %s\n",addr.AddrStr().c_str(),message);
                _func(_sockfd,message,addr);
                LOG(DEBUG,"return udpserver\n");
            }
        }
    }
         
    ~UdpServer()
    {
        if(_sockfd>gsockfd)
            close(_sockfd);
    }
private:
    int _sockfd;//文件描述符
    uint16_t _localport;//端口号
   // std::string  _localip;//ip地址
    bool _isrunning;
    server_t _func;
};

