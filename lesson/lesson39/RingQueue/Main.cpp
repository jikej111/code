#include"RingQueue.hpp"
#include<pthread.h>
#include<unistd.h>
#include<ctime>
#include"Task.hpp"

void* Customer(void* args)
{
    RingQueue<Task>* rq=static_cast<RingQueue<Task>*>(args);
    while(true)
    {
      
        //int data=0;
        Task t;
        //消费
        rq->Pop(&t);
        //处理数据
        t();
        std::cout<<"Cunstomer-> "<<t.result()<<std::endl;
    }
}


void* Productor(void* args)
{
    RingQueue<Task>* rq=static_cast<RingQueue<Task>*>(args);
    while(true)
    {
        sleep(1);
        //构造数据
        int x=rand()%10+1;
        usleep(x*1000);
        int y=rand()%10+1;
        Task t(x,y);  
        
        //生产数据
        rq->Push(t);
        std::cout<<"Productor-> "<<t.debug()<<std::endl;

    }
}

int main()
{
    srand(time(nullptr)^getpid());
    //创造生产者——消费者线程（单-单）
    RingQueue<Task>* rq=new RingQueue<Task>();
    pthread_t c1,c2,c3,p1,p2,p3;
    pthread_create(&c1,nullptr,Customer,(void*)rq);
    pthread_create(&c2,nullptr,Customer,(void*)rq);
    pthread_create(&c3,nullptr,Customer,(void*)rq);
    pthread_create(&p1,nullptr,Productor,(void*)rq);
    pthread_create(&p2,nullptr,Productor,(void*)rq);
    pthread_create(&p3,nullptr,Productor,(void*)rq);

    pthread_join(c1,nullptr);
    pthread_join(c2,nullptr);
    pthread_join(c3,nullptr);
    pthread_join(p1,nullptr);
    pthread_join(p2,nullptr);
    pthread_join(p3,nullptr);



    return 0;
}
