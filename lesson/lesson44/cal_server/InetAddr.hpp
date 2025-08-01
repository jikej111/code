#pragma once
#include <iostream>
#include <string>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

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

    InetAddr()
    {}

    //重载==运算符
    bool operator==(const InetAddr& addr)
    {
        return (this->_ip==addr._ip&&this->_port==addr._port);
    }
    void operator=(const InetAddr& addr)
    {
        *this=addr;
    }

    uint16_t Port()
    {
        return _port;
    }

    std::string Ip()
    {
        return _ip;
    }

    std::string AddrStr()
    {
       return _ip+":"+std::to_string(_port);
    }

    struct sockaddr_in Addr()
    {
        return _addr;
    }

    ~InetAddr()
    {
    }

private:
    std::string _ip;
    uint16_t _port;
    struct sockaddr_in _addr;
};