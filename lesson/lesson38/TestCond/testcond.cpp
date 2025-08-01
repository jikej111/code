#include<iostream>
#include<string>
#include<pthread.h>
#include<unistd.h>


const int num=5;

pthread_mutex_t gmutex=PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t gcond=PTHREAD_COND_INITIALIZER;

void* wait(void* args)
{
    std::string name=static_cast<const char*>(args);
    while(true)
    {
        pthread_mutex_lock(&gmutex);
        pthread_cond_wait(&gcond,&gmutex);//多线程在此等待
        std::cout<<"I am "<<name<<std::endl;
        usleep(10000);
        pthread_mutex_unlock(&gmutex);
        
    }
}

int main()
{
    //创建多个线程
    pthread_t threads[num];
    for(int i=0;i<num;i++)
    {
        char* name=new char[1024];
        snprintf(name,1024,"thread_%d",i+1);
        pthread_create(threads+i,nullptr,wait,(void*)name);
        usleep(10000);
    }                    
    sleep(1);
    //主线程唤醒新线程
    while(true)
    {
        pthread_cond_signal(&gcond);//单次唤醒一次
        std::cout<<" 唤醒线程 "<<std::endl;
        sleep(2);
    }
   
    for(int i=0;i<num;i++)
    {
        pthread_join(threads[i],nullptr);
        std::cout<<"thread wait success "<<std::endl;
    }

    return 0;
}


    


