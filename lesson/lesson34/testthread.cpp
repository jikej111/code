#include<iostream>     
#include<unistd.h>
//新线程
void* threadStart(void *argcs)
{
    while(true)
    {
        std::cout<<"new thread running..."<<std::endl;
        sleep(1);
    }
}
int main()
{
    //创建一个线程
    pthread_t tid;
    pthread_create(&tid,nullptr,threadStart,(void*)"thread_neew");

    //主线程
    while(true)
    {
        sleep(1);
        std::cout<<"main thread running..."<<std::endl;
    }
    return 0;
}