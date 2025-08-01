#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <unistd.h>
#include "Thread.hpp"
#include <pthread.h>
#include <functional>
#include "log.hpp"
#include "LockGuard.hpp"
using namespace ThreadMoudle;
using namespace log_ns;

// void task()
// {
//     while (true)
//     {
//         sleep(1);
//         std::cout << "this is a task..." << std::endl;
//     }
// }

const static int gnum = 5;
template <class T>
class ThreadPool
{
private:
    void LockQueue()
    {
        pthread_mutex_lock(&_mutex);
    }

    void UnLockQueue()
    {
        pthread_mutex_unlock(&_mutex);
    }

    void WakeUp()
    {
        pthread_cond_signal(&_cond);
    }

    void WakeUpAll()
    {
        pthread_cond_broadcast(&_cond);
    }

    bool IsEmpty()
    {
        return _task_queue.empty();
    }

    void Sleep()
    {
        pthread_cond_wait(&_cond, &_mutex);
    }

    void HandlerTask(const std::string &name)
    {
        while (true)
        {
            // 取任务
            LockQueue();
            while (IsEmpty() && _isrunning)
            {
                _sleep_thread_num++;
                LOG(INFO, "thread %s sleep begin...\n", name.c_str());
                Sleep();
                LOG(INFO, "thread %s wake up ...\n", name.c_str());
                _sleep_thread_num--;
            }
            if (IsEmpty() && !_isrunning)
            {
                LOG(INFO, "thread %s quit...\n", name.c_str());
                UnLockQueue();
                break;
            }
            // 有任务
            T t = _task_queue.front();
            _task_queue.pop();
            UnLockQueue();
            // 处理任务
            t();
            // std::cout << name << ": " << t.result() << std::endl;
            //LOG(DEBUG, "hander task done,task is %s...\n", t.result().c_str());
        }
    }

private:
    ThreadPool(int pthread_num = gnum)
        : _pthread_num(pthread_num), _isrunning(false), _sleep_thread_num(0)
    {
        pthread_mutex_init(&_mutex, nullptr);
        pthread_cond_init(&_cond, nullptr);
    }

    void Init()
    {
        func_t func = std::bind(&ThreadPool::HandlerTask, this, std::placeholders::_1);
        for (int i = 0; i < _pthread_num; i++)
        {
            std::string threadname = "thread-" + std::to_string(i + 1);
            _threads.emplace_back(threadname, func);
            LOG(DEBUG, "consturt thread %s done,init success... \n", threadname.c_str());
        }
    }

    void Start()
    {
        _isrunning = true;
        for (auto &thread : _threads)
        {
            thread.start();
            LOG(DEBUG, "start thread %s done...\n", thread.Name().c_str());
        }
    }

    ThreadPool(const ThreadPool<T> &) = delete;
    void operator=(const ThreadPool<T> &) = delete;

public:
    static ThreadPool<T> *GetInstance()
    {
        if (_tp == nullptr)
        {
            LockGuard lockguard(&_sign_mutex);
            if (_tp == nullptr)
            {
                _tp = new ThreadPool<T>();
                _tp->Init();
                _tp->Start();
                LOG(INFO, "thread pool create done ...\n");
            }
            else
            {
                LOG(INFO, "get thread pool...\n");
            }
        }
        return _tp;
    }

    void Stop()
    {
        LockQueue();
        _isrunning = false;
        WakeUpAll();
        UnLockQueue();
        LOG(INFO, "Thread Pool Stop Success...\n");
    }

    void Equeue(const T &in)
    {
        LockQueue();
        if (_isrunning)
        {
            _task_queue.push(in);
            if (_sleep_thread_num > 0)
                WakeUp();
        }
        UnLockQueue();
    }

    ~ThreadPool()
    {
        pthread_mutex_destroy(&_mutex);
        pthread_cond_destroy(&_cond);
    }

private:
    int _pthread_num;
    std::vector<Thread> _threads;
    std::queue<T> _task_queue;
    bool _isrunning;

    int _sleep_thread_num;
    pthread_mutex_t _mutex;
    pthread_cond_t _cond;

    static ThreadPool<T> *_tp;          // 静态类对象的地址
    static pthread_mutex_t _sign_mutex; // 静态的互斥锁
};

template <typename T>
ThreadPool<T> *ThreadPool<T>::_tp = nullptr;

template <typename T>
pthread_mutex_t ThreadPool<T>::_sign_mutex = PTHREAD_MUTEX_INITIALIZER;
