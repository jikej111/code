#include<memory>

#include"UdpServer.hpp"
#include"Dict.hpp"

using namespace log_ns;
// ./udp_server server_ip server_port
int main(int argc,char* argv[])
{
    //测试
    //UdpServer u1;
    //UdpServer u2=u1;//不能这样干
    //UdpServer u3(u1);

    if(argc!=2)
    {
        std::cerr<<"Usage: "<<std::endl;
    }

    //std::string ip=argv[1];
    uint16_t port=std::stoi(argv[1]);
    EnableScreen();

    Dict dict("./dict.txt");
    //绑定Dict类中的Translate函数里的this指针和我们输入的变量word
    func_t translate=std::bind(&Dict::Translate,&dict,std::placeholders::_1);
    std::unique_ptr<UdpServer> usvr=std::make_unique<UdpServer>(translate,port);
    usvr->InitServer();
    usvr->Start();

    return 0;
}