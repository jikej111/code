#pragma once
#include <iostream>
#include <cstring>
#include <functional>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <pthread.h>
#include <memory>

#include "log.hpp"
#include "InetAddr.hpp"

//using namespace log_ns;
namespace socket_ns
{
    using namespace log_ns;
    
    const static int gbacklog=8;
    class Socket;
    // using SockSPtr = std::shared_ptr<Socket>;

    // const static int gbacklog = 8;

    enum
    {
        SOCKET_ERRTOR,
        BIND_ERROR,
        LISTEN_ERROR
    };
    //之前那样可以编译吗

    class Socket
    {
    public:
        
        virtual void CreateSocketOrDie() = 0;
        virtual void CreateBindOrDie(uint16_t port) = 0;
        virtual void CreateListenOrDie(int gbacklog) = 0;
        virtual std::shared_ptr<Socket> Accept(InetAddr *cliaddr) = 0;
        virtual bool Connector(const std::string &peerip, uint16_t peerort) = 0;
        virtual int Sockfd() = 0;
        virtual void Close() = 0;

        virtual ssize_t Recv(std::string* out)=0;
        virtual ssize_t Send(const std::string& in)=0;

    public:
        void BuildListenSocket(uint16_t port) // 创建监听套接字
        {
            CreateSocketOrDie();
            CreateBindOrDie(port);
            CreateListenOrDie(gbacklog);
        }

        void BulidClientSocket(const std::string &peerip, uint16_t peerport) // 创建客户端套接字
        {
            CreateSocketOrDie();
            Connector(peerip, peerport);
        }
    };

    
    using SockSPtr = std::shared_ptr<Socket>;
   
    class TcpSocket : public Socket
    {

    public:
        TcpSocket()
        {
        }

        TcpSocket(int sockfd)
            : _sockfd(sockfd)
        {
        }
        ~TcpSocket()
        {
        }

        void CreateSocketOrDie() override
        {
            // 1.创建sockfd并设置sockaddr
            _sockfd = ::socket(AF_INET, SOCK_STREAM, 0);
            if (_sockfd < 0)
            {
                LOG(FATAL, "create sockfd error\n");
                exit(SOCKET_ERRTOR);
            }
            LOG(INFO, "socket create success\n");
        }

        void CreateBindOrDie(uint16_t port) override
        {
            struct sockaddr_in local;
            memset(&local, 0, sizeof(local));
            local.sin_family = AF_INET;
            local.sin_port = htons(port);
            local.sin_addr.s_addr = INADDR_ANY;
            std::cout << "heheh" << std::endl;
            // 2、bind sockfd和scokaddr  bind()函数
            if (::bind(_sockfd, (struct sockaddr *)&local, sizeof(local)) < 0)
            {
                LOG(FATAL, "bind sockfd error\n");
                exit(BIND_ERROR);
            }
            LOG(INFO, "bind sockfd success\n");
        }

        void CreateListenOrDie(int gbacklog) override
        {
            if (::listen(_sockfd, gbacklog) < 0)
            {
                LOG(FATAL, "listen error\n");
                exit(LISTEN_ERROR);
            }
            LOG(INFO, "listen success\n");
        }

        std::shared_ptr<Socket> Accept(InetAddr *cliaddr) override
        {
            struct sockaddr_in client;
            socklen_t len = sizeof(client);
            // 1.获取新链接
            int sockfd = accept(_sockfd, (struct sockaddr *)&client, &len);
            if (sockfd < 0)
            {
                LOG(WARNING, "accept error\n");
                return nullptr;
            }
            *cliaddr = InetAddr(client);
            LOG(INFO, "link %s success sockfd:%d \n", cliaddr->AddrStr().c_str(), sockfd);
            return std::make_shared<TcpSocket>(sockfd);
        }

        bool Connector(const std::string &peerip, uint16_t peerort) override
        {
            struct sockaddr_in server;
            memset(&server, 0, sizeof(server));
            server.sin_family = AF_INET;
            server.sin_port = htons(peerort);
            // inet_pton(AF_INET,server_ip.c_str(),&server.sin_addr);
            server.sin_addr.s_addr = inet_addr(peerip.c_str());
            std::cout << "hhhhhh" << std::endl;
            // 链接服务器connect()
            int n = connect(_sockfd, (struct sockaddr *)&server, sizeof(server));
            if (n < 0)
            {
                std::cerr << "connect error" << std::endl;
                return false;
            }
            return true;
        }

        ssize_t Recv(std::string* out) override
        {
            char inbuffer[1024];
            ssize_t n=::recv(_sockfd,inbuffer,sizeof(inbuffer)-1,0);
            if(n>0)
            {
                inbuffer[n]=0;
                *out=inbuffer;
            }
            return n;
        }

        ssize_t Send(const std::string& in) override
        {
            return ::send(_sockfd,in.c_str(),in.size(),0);
        }


        int Sockfd() override
        {
            return _sockfd;
        }

        void Close() override
        {
            close(_sockfd);
        }

    private:
        int _sockfd; // 可以是listensockfd,也可是普通sockfd
    };
}