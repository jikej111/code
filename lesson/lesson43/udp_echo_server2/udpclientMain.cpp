#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>


// 客户端在未来一定要知道服务器的IP地址和端口号
// ./udp_client server-ip server-port
// ./udp_client 127.0.0.1 8888
int main(int argc,char* argv[])
{
    //1、解析命令行参数
    if(argc!=3)
    {
        std::cerr<<"Usage: "<<argv[0]<<"server_ip server_port"<<std::endl;
        exit(EXIT_FAILURE);
    }
    
    std::string server_ip=argv[1];
    uint16_t server_port=std::stoi(argv[2]);

    //2、创建UDP套接字
    int sockfd=socket(AF_INET,SOCK_DGRAM,0);
    if(sockfd<0)
    {
        std::cerr<<"CREATE SOCKET FAILED!"<<std::endl;
        exit(EXIT_FAILURE);
    }
    //3、绑定端口号地址(客户端和服务端通信的时候，bind的IP和port是服务端的IP和port)
    struct sockaddr_in server;
    memset(&server,0,sizeof(server));//将server结构体清理为零
    server.sin_family=AF_INET;
    server.sin_port=htons(server_port);
    server.sin_addr.s_addr=inet_addr(server_ip.c_str());//将IP地址字符串转换为网络字节序的整数
    // 注意：客户端通常不需要bind，因为它会自动分配一个临时端口号和IP地址

    //4、发送数据，并接收数据(里面有异常的判断)
    while(true)
    {
        std::string line;
        std::cout<<"Please input your message: ";
        std::getline(std::cin,line);
        if(line.empty())
        {
            std::cout<<"Input is empty ,pleasr try again."<<std::endl;
            continue;
        }


        //发送数据
        ssize_t send_n=sendto(sockfd,line.c_str(),line.size(),0,(struct sockaddr*)&server,sizeof(server));
        if(send_n==-1)
        {
            std::cerr<<"Send data failed!"<<std::endl;
            break;
        }
        else
        {
            struct sockaddr_in temp;
            socklen_t len=sizeof(temp);
            //接收数据
            char buffer[1024];
            ssize_t recv_n=recvfrom(sockfd,buffer,sizeof(buffer)-1,0,(struct sockaddr*)&temp,&len);
            if(recv_n==-1)
            {
                std::cerr<<"获取数据失败"<<std::endl;
                break;
            }
            else
            {
                buffer[recv_n]=0;
                std::cout<<"Recvfrom server: "<<buffer<<std::endl;
                std::cout<<"From IP: "<<inet_ntoa(temp.sin_addr)
                <<", Port: "<<static_cast<int>(ntohs(temp.sin_port))<<std::endl;
            }

        }

        
        
    }

}

