#include<iostream>
#include"Thread.hpp"
#include<unistd.h>
#include<vector>
#include"LockGuard.hpp"


using namespace ThreadMoudle;

// int gnum=10;

// void Print(const std::string& name)
// {
//     int cnt=1;
//     while(true)
//     {
//         std::cout<<name<<" is running... cnt= "<<cnt++<<std::endl;
//         sleep(1);
//     }
// }


int ticket=1000;

//pthread_mutex_t gmutex=PTHREAD_MUTEX_INITIALIZER;
// void route(ThreadData* td)
// {
//    // std::cout<<td->_name<<" : "<<"mutex address: "<<td->_lock<<std::endl;
//     while(true)
//     {
        
//         pthread_mutex_lock(td->_lock);
//         if(ticket>0)
//         {
//             usleep(1000);
//             printf("who: %s,get a ticket: %d\n",td->_name.c_str(),ticket);
//             ticket--;
//             pthread_mutex_unlock(td->_lock);
//         }
//         else
//         {
//             pthread_mutex_unlock(td->_lock);
//             break;
//         }
//     }
    
// }


void route(ThreadData* td)
{
   // std::cout<<td->_name<<" : "<<"mutex address: "<<td->_lock<<std::endl;
    while(true)
    {
        
        LockGuard lockguard(td->_lock);
        if(ticket>0)
        {
            usleep(1000);
            printf("who: %s,get a ticket: %d\n",td->_name.c_str(),ticket);
            ticket--;  
        } 
        else
        {
            break;
        }
    }
    
}

static int gnum=4;

int main()
{

    //创建局部锁
    pthread_mutex_t mutex;
    pthread_mutex_init(&mutex,nullptr);

    std::vector<Thread> threads;
    for(int i=0;i<gnum;i++)
    {
        std::string name="thread-"+std::to_string(i+1);
        ThreadData* td=new ThreadData(name,&mutex);
        threads.emplace_back(name,route,td);
    }

    
    for(auto& thread:threads)
    {
        thread.start();
    }

    for(auto& thread:threads)
    {
        thread.join();
    }
    pthread_mutex_destroy(&mutex);






    // Thread t1("thread_1",route);
    // Thread t2("thread_2",route);
    // Thread t3("thread_3",route);
    // Thread t4("thread_4",route);

    // t1.start();
    // t2.start();
    // t3.start();
    // t4.start();

    // t1.join();
    // t2.join();
    // t3.join();
    // t4.join();


    // //构建线程对象
    // std::vector<Thread> threads;
    // for(int i=0;i<gnum;i++)
    // {
    //     std::string name="thread-"+std::to_string(i+1);
    //     threads.emplace_back(name,Print);
    //     sleep(1);
    // }
    
    // //启动线程
    // for(auto& thread:threads)
    // {
    //     thread.start();
    // }
    // //停止线程
    // for(auto& thread:threads)
    // {
    //     thread.stop();
    // }
    // //等待线程
    // for(auto& thread:threads)
    // {
    //     thread.join();
    // }



    // Thread t("thread-1",Print);
    // t.start();
    // sleep(10);
    // std::cout<<"name: "<<t.Name()<<" , status: "<<t.status()<<std::endl;
    // t.stop();
    // sleep(1);
    // std::cout<<"name: "<<t.Name()<<" , status: "<<t.status()<<std::endl;
    // t.join();
    // std::cout<<"name: "<<t.Name()<<" , status: "<<t.status()<<std::endl;



    return 0;
}