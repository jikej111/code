#include<iostream>
#include<stdio.h>
#include<memory>
#include"TcpServer.hpp"
#include"Command.hpp"

int main(int argc,char* argv[])
{
    if(argc!=2)
    {
        std::cerr<<" Usage: "<<argv[0]<<"local_post"<<std::endl;
        exit(0);
    }

    int port=std::stoi(argv[1]);
    Command command;
    std::unique_ptr<TcpServer> tsvr=std::make_unique<TcpServer>(std::bind(&Command::HandlerCommand,&command,
        std::placeholders::_1,std::placeholders::_2),port);
    
    tsvr->InitSerever();
    tsvr->Loop();
}