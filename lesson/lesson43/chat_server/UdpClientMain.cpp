#include <iostream>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <string>
#include<functional>

#include "Thread.hpp"

using namespace ThreadMoudle;

int InitSockfd()
{
    // 1.创建客户端socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0)
    {
        std::cerr << "create socket error" << std::endl;
        exit(1);
    }
    return sockfd;
}

void RecverMessage(int sockfd, std::string &name)
{

    while (true)
    {
        struct sockaddr_in peer;
        socklen_t len = sizeof(peer);
        char buffer[1024];
        int n = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&peer, &len);
        if (n > 0)
        {
            buffer[n] = 0;
            std::cerr << buffer << std::endl;
        }
        else
        {
            std::cerr << "recvfrom error" << std::endl;
        }
    }
}


void SenderMessage(int sockfd,std::string server_ip,uint16_t server_port,std::string& name)
{
    struct sockaddr_in server;
    memset(&server,0,sizeof(server));
    server.sin_family=AF_INET;
    server.sin_port=htons(server_port);
    server.sin_addr.s_addr=inet_addr(server_ip.c_str());
    std::string cli_profix=name+"# ";
    while(true)
    {
        std::string line;
        std::cout<<cli_profix;
        std::getline(std::cin,line);
        int n=sendto(sockfd,line.c_str(),sizeof(line),0,(struct sockaddr*)&server,sizeof(server));
        if(n<0)
        break;
    }
}

//./udp_client server_ip server_port
int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        std::cerr << "Usage: " << std::endl;
    }

    // 1.读取服务器端的ip和port
    std::string server_ip = argv[1];
    uint16_t server_port = std::stoi(argv[2]); // 将字符串转化为int
    int sockfd = InitSockfd();                 // 创建网路通信socket

    // 2.创建两个线程，一个用来读消息，一个用来发消息
    
    Thread recver("recver_thread", std::bind(&RecverMessage, sockfd, std::placeholders::_1));
    Thread sender("senger_thread", std::bind(&SenderMessage, sockfd, server_ip, server_port, std::placeholders::_1));
    //std::bind(&RecverMessage, sockfd, std::placeholders::_1)
    recver.start();
    sender.start();
    recver.join();
    sender.join();

    ::close(sockfd);
    // // 3.设置服务端信息
    // struct sockaddr_in server;
    // memset(&server, 0, sizeof(server));
    // server.sin_family = AF_INET;
    // server.sin_port = htons(port);
    // server.sin_addr.s_addr = inet_addr(ip.c_str());

    // // 4.发送消息并自动绑定,读取消息
    // while (true)
    // {
    //     std::string line;
    //     std::cout << "Please Enter# ";
    //     std::getline(std::cin, line);
    //     // 发消息
    //     int n = sendto(sockfd, line.c_str(), sizeof(line), 0, (struct sockaddr *)&server, sizeof(server)); // 解决发给谁的问题（发给服务器）
    //     if (n > 0)
    //     {
    //         // 读取消息
    //         struct sockaddr_in temp;
    //         socklen_t len = sizeof(temp);
    //         char buffer[1024];
    //         ssize_t m = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&temp, &len);
    //         if (m > 0)
    //         {
    //             buffer[m] = 0;
    //             std::cout << buffer << std::endl;
    //         }
    //         else
    //         {
    //             break;
    //         }
    //     }
    //     else
    //     {
    //         break;
    //     }
    // }

    // 5.关闭socket文件
   // ::close(sockfd);

    return 0;
}
