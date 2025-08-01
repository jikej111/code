#include <iostream>
#include <unistd.h>
#include <string>
#include <pthread.h>`

__thread int g_val = 100; //使用__thread 修饰的变量可以别不同的线程拥有，且互不影响
void *threadrun(void *args)
{
    while (true)
    {
        std::cout << "new thread running ...g_val= " << g_val<<" &g_val= "<<&g_val << std::endl;
        g_val++;
        sleep(1);
    }
}

int main()
{
    pthread_t tid;
    pthread_create(&tid, nullptr, threadrun, (void *)"thread-1");
    while(true)
    {
        std::cout<<"main thread running ... g_val= "<<g_val<<" &g_val= "<<&g_val<<std::endl;
        sleep(1);   
    }

    pthread_join(tid,nullptr);
 
    return 0;
}