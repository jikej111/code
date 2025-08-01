#pragma once
#include <iostream>
#include <string>
#include "log.hpp"
#include "Socket.hpp"
#include"InetAddr.hpp"
using namespace socket_ns;
class IOService
{

public:
    IOService()
    {
    }

    ~IOService()
    {
    }

    void IOExcute(SockSPtr sockfd,InetAddr& addr)
    {
        std::string message;
        ssize_t n=sockfd->Recv(&message);
        if(n>0)
        {
            LOG(INFO,"get message from client [%s],message is %s \n",addr.AddrStr().c_str(),message.c_str());
            std::string hello="hello";
            sockfd->Send(hello);
        }
        else if(n==0)
        {
            LOG(INFO,"get message done...\n");
        }
        else
        {
            LOG(FATAL,"get message error...\n");
        }
        

    }
};
