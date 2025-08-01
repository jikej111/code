#include<memory>
#include<cstring>
#include<iostream>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<unistd.h>

//./client 127.0.0.1 8899 (执行客户端代码)
int main(int argc,char* argv[])
{
    if(argc!=3)
    {
        std::cerr<<"Usage: "<<argv[1]<<std::endl;
    }

    std::string server_ip=argv[1];
    uint16_t server_port=std::stoi(argv[2]);
    //创建客户端socket并设置addr
    int sockfd=socket(AF_INET,SOCK_STREAM,0);
    if(sockfd<0)
    {
        std::cerr<<"create sockfd error "<<std::endl;
    }

    struct sockaddr_in server;
    memset(&server,0,sizeof(server));
    server.sin_family=AF_INET;
    server.sin_port=htons(server_port);
    //inet_pton(AF_INET,server_ip.c_str(),&server.sin_addr);
    server.sin_addr.s_addr=inet_addr(server_ip.c_str());
    //std::cout<<"hhhhhh"<<std::endl;
    //链接服务器connect()
    int n=connect(sockfd,(struct sockaddr*)&server,sizeof(server));
    if(n<0)
    {
        std::cerr<<"connect error"<<std::endl;
        exit(2);
    }
    //发送消息
    while(true)
    {
        std::string message;
        std::cout<<"Please Enter# ";
        std::getline(std::cin,message);

        write(sockfd,message.c_str(),sizeof(message));
        char echo_buffer[10224];
        int n=read(sockfd,echo_buffer,sizeof(echo_buffer));
        if(n>0)
        {
            echo_buffer[n]=0;
            std::cout<<echo_buffer<<std::endl;
        }
        else
            break;
    }

    //关闭sockfd
    close(sockfd);

    
}