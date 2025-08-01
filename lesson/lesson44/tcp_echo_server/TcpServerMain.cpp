#include<iostream>
#include<stdio.h>
#include"TcpServer.hpp"
#include<memory>

//./serevr 8899
int main(int argc,char* argv[])
{
    if(argc!=2)
    {
        std::cerr<<" Usage: "<<argv[0]<<"local_post"<<std::endl;
        exit(0);
    }

    int port=std::stoi(argv[1]);
    std::unique_ptr<TcpServer> tsvr=std::make_unique<TcpServer>(port);
    
    tsvr->InitSerever();
    tsvr->Loop();
}