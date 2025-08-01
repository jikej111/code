#include<iostream>
#include<string>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>

class InetAddr
{
private:
    // 将网络序列转为主机序列
    void ToHost(struct sockaddr_in &addr)
    {
        _port = ntohs(addr.sin_port);
        _ip = inet_ntoa(addr.sin_addr);
    }

public:
    InetAddr(struct sockaddr_in &addr)
        : _addr(addr)
    {
        ToHost(addr);
    }

    uint16_t Port()
    {
        return _port;
    }
    
    std::string Ip()
    {
        return _ip;
    }

    ~InetAddr()
    {
    }

private:
    std::string _ip;
    uint16_t _port;
    struct sockaddr_in _addr;
};