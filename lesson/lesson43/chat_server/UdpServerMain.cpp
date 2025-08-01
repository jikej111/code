#include<memory>
#include<iostream>
#include<functional>
#include"UdpServer.hpp"
#include"Route.hpp"

using namespace log_ns;
// ./udp_server server_ip server_port
int main(int argc,char* argv[])
{
    //测试
    //UdpServer u1;
    //UdpServer u2=u1;//不能这样干
    //UdpServer u3(u1);

    if(argc!=2)
    {
        std::cerr<<"Usage: "<<std::endl;
    }

    //std::string ip=argv[1];
    uint16_t port=std::stoi(argv[1]);
    EnableScreen();
    Route messageRoute;
    server_t message_route=std::bind(&Route::Forward,&messageRoute,
    std::placeholders::_1,std::placeholders::_2,std::placeholders::_3);

    std::unique_ptr<UdpServer> usvr=std::make_unique<UdpServer>(message_route,port);
    usvr->InitServer();
    usvr->Start();

    return 0;
}