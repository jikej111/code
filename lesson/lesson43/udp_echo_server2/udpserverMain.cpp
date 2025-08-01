#include "udpserver.hpp"
#include <memory>
int main(int argc,char* argv[])
{
    //解析命令行参数
    uint16_t port=std::stoi(argv[1]);
    if(argc!=2)
    {
        std::cerr<<"Usage: "<<argv[0]<<"port "<<argv[1]<<std::endl;
        exit(EXIT_FAILURE);
    }

    //创建Udpservert对象
    std::unique_ptr<UdpServer> usvr=std::make_unique<UdpServer>(port);//创建一个udpserver的对象
    usvr->Init();
    usvr->Start();

    return 0;
}