#include<iostream>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<cstring>
#include<string>

//./udp_client server_ip server_port
int main(int argc,char* argv[])
{
    if(argc!=3)
    {
        std::cerr<<"Usage: "<<std::endl;
    }

    //1.创建客户端socket
    int sockfd=socket(AF_INET,SOCK_DGRAM,0);
    if(sockfd<0)
    {
        std::cerr<<"create socket error\n"<<std::endl;
        exit(1);
    }
    //注意：客户端的socket不用我们自己显示的bind,在客户端第一次向服务器sendto消息时自动bind
    //客户端的socket不用我们自己显示的进行设置，os 会帮助我们进行分配port
    
    //2.读取服务器端的ip和port
    std::string ip=argv[1];
    uint16_t port=std::stoi(argv[2]);//将字符串转化为int

    //3.设置服务端信息
    struct sockaddr_in server;
    memset(&server,0,sizeof(server));
    server.sin_family=AF_INET;
    server.sin_port=htons(port);
    server.sin_addr.s_addr=inet_addr(ip.c_str());

    //4.发送消息并自动绑定,读取消息
    while(true)
    {
        std::string line;
        std::cout<<"Please Enter# ";
        std::getline(std::cin,line);
        //发消息
        int n=sendto(sockfd,line.c_str(),sizeof(line),0,(struct sockaddr*)&server,sizeof(server));//解决发给谁的问题（发给服务器）
        if(n>0)
        {
            //读取消息
            struct sockaddr_in temp;
            socklen_t len=sizeof(temp);
            char buffer[1024];
            ssize_t m=recvfrom(sockfd,buffer,sizeof(buffer),0,(struct sockaddr*)&temp,&len);
            if(m>0)
            {
                buffer[m]=0;
                std::cout<<buffer<<std::endl;
            }
            else
            {
                break;
            }
        }
        else
        {
            break;
        }


    }

    //5.关闭socket文件
    ::close(sockfd);

    return 0;

}
