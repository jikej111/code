#include<iostream>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<string>
#include<cstring>
#include<memory>


class TcpServer
{
public:
    TcpServer(uint16_t port)
    :_port(port),_listensockfd(-1),_isrunning(false)
    {

    }

    void InitServer()
    {
        //1、创建监听套接字
        _listensockfd=socket(AF_INET,SOCK_STREAM,0);
        if(_listensockfd<0)
        {
            std::cerr << "Create socket error" << std::endl;
            exit(EXIT_FAILURE); 
        }
        //2、设置sockaddr_in并bind
        struct sockaddr_in local;
        memset(&local, 0, sizeof(local));
        local.sin_family=AF_INET;
        local.sin_port=htohs(_port);
        //3、accept()并返回套接字
        //4、循环读取数据（read函数）
        //5、发送数据（write函数）
    }


private:
    int _listensockfd; ////服务器端socket
    uint16_t _port;
    bool _isrunning;   
};