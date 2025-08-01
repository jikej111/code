#include"ThreadPool.hpp"
#include<unistd.h>
#include"Task.hpp"
#include"log.hpp"
using namespace log_ns;

int main()
{
    // std::cout<<GetCurrTime()<<std::endl;
    // EnableFILE();
    // LOG(DEBUG,"hello %d,world %d,hello %d",100,10,1);
    //Log lg;
    // lg.Enable(SCREEN_TYPE);
    // lg.logMessage("Main.cpp",10,DEBUG,"hello %d,world %d,hello %d",100,10,1);
    //lg.Enable(FILE_TYPE);
    // lg.logMessage("Main.cpp",10,DEBUG,"hello %d,world %d,hello %d",100,10,1);
    // lg.logMessage("Main.cpp",10,DEBUG,"hello %d,world %d,hello %d",100,10,1);
    // lg.logMessage("Main.cpp",10,DEBUG,"hello %d,world %d,hello %d",100,10,1);
    // lg.logMessage(__FILE__,__LINE__,DEBUG,"hello %d,world %d,hello %d",100,10,1);
   
    
    // ThreadPool<Task>* tp=new ThreadPool<Task>();
    // tp->Init();
    // tp->Start();
    // int cent=10;
    // while(cent)
    // {
    //     //像线程池推送任务
    //     sleep(1);
    //     Task t(1,1);
    //     tp->Equeue(t);
    //     LOG(DEBUG,"equeue a task :%s\n",t.debug().c_str());
    //     cent--;
    // }

    // tp->Stop();
    // LOG(INFO,"Thread Pool quit...\n");


    int cnt = 10;
    while(cnt)
    {
        // 不断地向线程池推送任务
        sleep(1);
        Task t(1,1);
        ThreadPool<Task>::GetInstance()->Equeue(t);
        LOG(INFO, "equeue a task, %s\n", t.debug().c_str());
        sleep(1);
        cnt--;
    }

    ThreadPool<Task>::GetInstance()->Stop();
    LOG(INFO, "thread pool stop!\n");

    // sleep(5);
    
    return 0;
}
