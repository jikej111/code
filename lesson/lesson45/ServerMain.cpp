#include "TcpServer.hpp"
#include "Http.hpp"

HttpResponse login(HttpRequest& req)
{
    HttpResponse resp;
    std::cout<<"外部已经拿到参数了"<<std::endl;
    req.GetBodyText();
    std::cout<<"*********************"<<std::endl;
    resp.AddCode(200,"OK");
    resp.AddBody("<html><h1>result done!</h1></html>");
    std::cout<<"hhhh"<<std::endl;
    return resp;
}

// ./tcpserver 8888
int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " local-port" << std::endl;
        exit(0);
    }
    uint16_t port = std::stoi(argv[1]);

    HttpServer hserver;

    hserver.InsertService("/login",login);

    std::unique_ptr<TcpServer> tsvr=std::make_unique<TcpServer>(
        std::bind(&HttpServer::HandlerHttpRequest,&hserver,std::placeholders::_1),
        port
    );
    tsvr->Loop();


    return 0;
}
