#include<iostream>
#include<memory>
#include<TcpServer.hpp>

// ./tcpserver 8899
int main(int argc,char* argv[])
{
    if(argc!=2)
    {
        std::cerr<<"Usage: "<<argv[0]<<"localport: "<<std::endl;
        exit(1);
    }
    //解析端口号
    uint16_t port=std::stoi(argv[1]);

    //创建TcpServer对象
    std::unique_ptr<TcpServer> tsvr=std::make_unique<TcpServer>(port);
    tsvr->InitServer();
    tsvr->Loop();
    return 0;
}

#include<json/json.h>
bool xuleihua(std::string* str)
{
    Json::Value root;
    root["x"]=_x;
    root["y"]=_y;
    root["oper"]=_oper;

    Json::FasterWriter writer;
    std::string ret=writer.write(root);//将Json::Value对象转为JSON字符串
    *str=ret;
    return true;
}

bool fanxuliehua(const std::string& str)
{
    Json::Value root;
    Json::Reader reader;
    reader.parse(str,root);//将传入的JSON字符串转为Json::Value对象
    _x=root["x"].asInt();
    _y=root["y"].asInt();
    _oper=root["oper"].asInt();
    return true;
}