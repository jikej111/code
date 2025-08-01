#pragma once
#include <iostream>
#include <string>
#include <pthread.h>

namespace ThreadMoudle
{ 
    class ThreadData
    {

    public:
        ThreadData(std::string &name, pthread_mutex_t *lock)
            : _name(name), _lock(lock)
        {
        }

    public:
        std::string _name;
        pthread_mutex_t* _lock;
    };

    typedef void (*func_t)(ThreadData* td); // 函数指针类型

    class Thread
    {
    public:
        void Excute()
        {
            _isrunning = true;
            _func(_td);
            std::cout << _name << " is running... " << std::endl;
            _isrunning = false; // 函数回调完后的状态值设置为false，可直接跳过线程stop阶段，直接等待
        }

    public:
        Thread(const std::string &name, func_t func,ThreadData* td)
            : _name(name), _func(func),_td(td)
        {
            std::cout << _name << " cread done..." << std::endl;
        }

        ~Thread()
        {
        }

        std::string status()
        {
            if (_isrunning)
                return "running";
            else
                return "sleep";
        }

        static void *ThreadRoutine(void *args)
        {
            Thread *self = static_cast<Thread *>(args);
            self->Excute();
            return nullptr;
        }

        bool start()
        { 
            int n = pthread_create(&_tid, nullptr, ThreadRoutine, this);
            if (n != 0)
                return false;
            return true;
        }

        void stop()
        {
            if (_isrunning)
            {
                pthread_cancel(_tid);
                _isrunning = false;
                std::cout << _name << " stop done... " << std::endl;
            }
        }

        void join()
        {
            pthread_join(_tid, nullptr);
            std::cout << _name << " join done... " << std::endl;
            delete _td;
        }

        std::string Name()
        {
            return _name;
        }

    private:
        std::string _name;
        pthread_t _tid;
        bool _isrunning;
        func_t _func; // 线程需要执行的回调函数
        ThreadData* _td;
    };
}