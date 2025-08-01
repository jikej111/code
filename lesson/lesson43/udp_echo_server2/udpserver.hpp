#include<iostream>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<string>

static const int gsockfd=-1;
static const uint16_t glocalport=8888;

class UdpServer
{
public:
    //构造函数初始化
    UdpServer(uint16_t local_port=glocalport)
        : _sockfd(gsockfd),
        _local_port(local_port),
         _isrunning(false)
    {

    }

    //初始化函数创建套接字和bind
    void Init()
    {
         //1、创建套接字文件
       _sockfd=socket(AF_INET, SOCK_DGRAM, 0);
       if(_sockfd<0)
       {
            std::cerr << "Create socket failed!" << std::endl;
            exit(EXIT_FAILURE);        
       }

       //2、设置sockaddr_in后，bind端口号和IP地址
       struct sockaddr_in local_addr;
       local_addr.sin_family=AF_INET;
       local_addr.sin_port=htons(_local_port);//端口号的主机序列转化为网络序列
       local_addr.sin_addr.s_addr=INADDR_ANY;//绑定任意IP地址
       int n =bind(_sockfd,(struct sockaddr*)&local_addr,sizeof(local_addr));
       if(n==-1)//bind()绑定失败返回-1，绑定成功返回0
       {
            std::cerr << "Bind port failed!" << std::endl;
            exit(EXIT_FAILURE);
       }

    }


    void Start()
    {
        _isrunning =true;
        std::cout<<"UDP echo server is running"<<_local_port<<std::endl;

        char buffer[1024];//接收缓冲区
        size_t n=sizeof(buffer);

        while(_isrunning)
        {
            struct sockaddr_in client;//客户端地址
            socklen_t len=sizeof(client);
            //3、接收数据
            ssize_t n= recvfrom(_sockfd,buffer,len-1,0,(struct sockaddr*)&client,&len);
            if(n<0)
            {
                std::cerr<<"Receive data failed"<<std::endl;
            }
            else 
            {
                buffer[n]=0;//将受到的数据以0结尾
                //打印出IP和port号
                std::cout<<"Recvice data form client:"<<inet_ntoa(client.sin_addr)
                <<":"<<static_cast<int>(ntohs(client.sin_port))<<std::endl;

                std::cout<<"Data:"<<buffer<<std::endl; 

                //4、将收到的数据发送过去
                std::string echo_string="Udp Echo Serever:";
                echo_string+=buffer;
                ssize_t m=sendto(_sockfd,echo_string.c_str(),echo_string.size(),0,(struct sockaddr*)&client,len);
                if(m<0)
                {
                    std::cerr<<"Send data falied"<<std::endl;
                }
            }
        }
    }

    ~UdpServer()
    {
        if(_sockfd>=0)//说明套接字创建OK，调用析构函数直接关闭套接字
        {
            close(_sockfd);//关闭套接字
            _sockfd=gsockfd;//将_sockfd置为-1
            std::cout<<"UdpServer closed"<<std::endl;
        }
    }
    


private:
    int _sockfd;//创建套接字用于网络通信
    uint16_t _local_port;//本地端口号
    //std::string _local_ip;//本地IP地址（绑定的是云服务器，不需要将代码修改为自己的IP地址）
    bool _isrunning;//服务器是否运行
};
