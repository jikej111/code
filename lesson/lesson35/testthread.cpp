#include <iostream>
#include <pthread.h>
#include <string>
#include <string> 
#include <unistd.h>
#include <vector>
#include<thread>

void threadrun(std::string name,int num)
{
    while(num--)
    {
        
        std::cout<<name<<"num: "<<num<<std::endl;
        sleep(1);
    }
}

int main()
{
    std::thread td(threadrun,"thread-1",10);
    td.join();
    return 0;
}




// class Thread
// {
// public:
//     Thread(std::string name, int num,int x,int y,int result=0)
//         : _name(name), _num(num),_x(x),_y(y),_result(result)
//     {
//     }

//     void ExCute()
//     {
//         _result=_x+_y;
//         std::cout<<std::to_string(_x)<<"+"<<std::to_string(_y)<<"="<<std::to_string(_result)<<std::endl;
//     }

//     std::string _name;
//     int _num;
//     int _x;
//     int _y;
//     int _result;
// };

// void *ThreadRun(void *args)
// {

//     Thread* td=static_cast<Thread*>(args);
//     int cnt = 5;
//     while (cnt--)
//     {
//         std::cout << "new thread running ..." << " cnt: " << cnt
//         <<" name: "<<td->_name<<" num: "<<td->_num<< std::endl;
//         td->ExCute();
//         sleep(1);
//     }
//     //return nullptr;
//     return (void* )td->_result;
// }

// std::string ToHex(pthread_t &tid)
// {
//     // std::cout<<"tid: "<<tid<<std::endl;
//     char buffer[128];
//     snprintf(buffer, sizeof(buffer), "0x%lx", tid);
//     return buffer;
// }

// const int num = 128;
// void *ThreadRun(void *args)
// {
   

//     std::string name = (char *)args;
//     while (true)
//     {
//         std::cout << "new thread running ..." << name << std::endl;
//         sleep(1);
//         break;
//     }

//     return args;//直接返回，函数结束
//     //终止一个线程
//    // pthread_exit(args);//使用pthread_exit()终止函数    


// }


// int main()
// {
//     // 创建多线程
//     std::vector<pthread_t> tids;
//     for (int i = 0; i < 10; i++)
//     {
//         // 线程的tid
//         pthread_t tid;
//         // 线程的名字
//         char *name = new char[128];
//         snprintf(name, 128, "thread%d", i + 1);
//         int n = pthread_create(&tid, nullptr, ThreadRun, name);

//         // 保存所有线程的id
//         tids.push_back(tid);
//        // tids.emplace_back(tid);
//     }

//     //分离所有线程
//     for(auto tid:tids)
//     {
//         pthread_detach(tid);
//     }

//     // join新线程
//     for (auto tid : tids)
//     {
//         //void* name=nullptr;
//         //pthread_cancel(tid);
//         void* result=nullptr; 
//         int n=pthread_join(tid, &result);
//         // std::cout<<ToHex(tid)<<std::endl;
//         // std::cout<<(const char*)result<<"quit..."<<std::endl;
//         //delete (const char*)name;
//         std::cout<<(long long int)result<<"quit...n= "<<n<<std::endl;
//     }
//     sleep(100);
//     //     // 创建新线程
//     //     pthread_t tid;
//     //     // int n=pthread_create(&tid,nullptr,ThreadRun,(void*)"thread1");    
//     //     //Thread td("thread1", 100);//这样实在栈上创建了td变量（会产生线程访问同一块的数据的问题）
//     //    // int n=pthread_create(&tid,nullptr,ThreadRun,(void*)"thread1");

//     //     Thread* td=new Thread("thread1",100,1,2);
//     //    // int n=pthread_create(&tid,nullptr,ThreadRun,(void*)"thread1");
//     //    int n = pthread_create(&tid, nullptr, ThreadRun, td);

//     //     std::cout << "tid: " << ToHex(tid) << std::endl;
//     //     // 等待新线程
//     //     //void* code=nullptr;
//     //     Thread* result=nullptr;
//     //     n = pthread_join(tid,(void**)&result);
//     //     if (n == 0)
//     //     {
//     //         std::cout << "main thread join success,new thread exit code: " <<result<<std::endl;
//     //     }
//     return 0; 
// }
