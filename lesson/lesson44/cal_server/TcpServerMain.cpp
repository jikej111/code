#include<iostream>
#include<string>
#include<functional>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include"log.hpp"
#include"InetAddr.hpp"
#include "Socket.hpp"
#include"TcpServer.hpp"
#include"IOService.hpp"

// ./tcpserver 8899
int main(int argc,char* argv[])
{
    if(argc!=2)
    {
        std::cerr<<"Usage: "<<argv[1]<<std::endl;
        exit(0);
    }
    
    uint16_t port= std::stoi(argv[1]);

    IOService service;
    std::unique_ptr<TcpServer> tsvr=std::make_unique<TcpServer>(
        std::bind(&IOService::IOExcute,&service,std::placeholders::_1,
        std::placeholders::_2),
    port);
    tsvr->Loop();
    return 0;

}
