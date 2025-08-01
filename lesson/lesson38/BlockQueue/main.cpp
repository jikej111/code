#include"BlockQueue.hpp"
#include<pthread.h>
#include<ctime>
#include<unistd.h>
#include"Task.hpp"


void* Consumer(void* args)
{
    BlockQueue<Task_t>* bq=static_cast<BlockQueue<Task_t>*>(args);
    while(true)
    {
        sleep(1);
        //获取数据
        Task_t t;
        bq->Pop(&t);
        //处理数据
        //t.Excute();
        t();
        //std::cout<<"Comnsumer->:"<<t<<std::endl;
    }

}
 
void* Productor(void* args)
{
    sleep(2);
    srand(time(nullptr)^ getpid());
    BlockQueue<Task_t>* bq=static_cast<BlockQueue<Task_t>*>(args);
    while(true)
    {
        //构建数据
        // int x=rand()%10+1;
        // usleep(x*1000);
        // int y=rand()%10+1;
        // Task_t t(x,y);
        //生产数据
        bq->Equeue(Download);
        std::cout<<"productor->consumer "<<std::endl;
    }
         
}

int main()
{
    //创建一块公有队列，用于存放数据
    
    BlockQueue<Task_t>* bq=new BlockQueue<Task_t>();
    //创建生产者、消费者线程
    pthread_t c,p;
    pthread_create(&c,nullptr,Consumer,(void*)bq);
    pthread_create(&p,nullptr,Productor,(void*)bq);
    //等待线程并回收
    pthread_join(c,nullptr);
    pthread_join(p,nullptr);
    return 0;
}