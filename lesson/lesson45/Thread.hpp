#pragma once
#include <iostream>
#include <string>
#include <pthread.h>
#include <functional>
#include "Log.hpp"
// #include "log.hpp"

namespace ThreadMoudle
{ 
    //typedef void (*func_t)(ThreadData* td); // 函数指针类型
    using func_t=std::function<void(const std::string& name)>;

    class Thread
    {
    public:
        void Excute()
        {
            _isrunning = true;
            _func(_name);
            _isrunning = false; // 函数回调完后的状态值设置为false，可直接跳过线程stop阶段，直接等待
        }

    public:
        Thread(const std::string name, func_t func)
            : _name(name), _func(func)
        {
            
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
            int n = pthread_create(&_tid, nullptr, ThreadRoutine,(void*)this);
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
                
            }
        }

        void join()
        {
            pthread_join(_tid, nullptr);
            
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
        
    };
}