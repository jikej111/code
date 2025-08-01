#include <iostream>
#include <string>
#include <pthread.h>
#include <queue>

const static int cap_default = 5;
template <class T>
class BlockQueue
{
private:
    bool IsFull()
    {
        return _block_queue.size()==_max_cap;
    }

    bool IsEmpty()
    {
        return _block_queue.empty();
    }

public:
    BlockQueue(int cap=cap_default) : _max_cap(cap)
    {
        pthread_mutex_init(&_mutex, nullptr);
        pthread_cond_init(&_p_cond, nullptr);
        pthread_cond_init(&_c_cond, nullptr);

    }

    void Pop(T* out) // 出队列（消费者）
    {
        pthread_mutex_lock(&_mutex);
        while(IsEmpty())//使用while原因是为了防止出现伪唤醒
        {
            //等待
            pthread_cond_wait(&_c_cond,&_mutex);
        }
        //唤醒或者没空
        *out=_block_queue.front();   
        _block_queue.pop();
        pthread_mutex_unlock(&_mutex);
        //生产者生产
        pthread_cond_signal(&_p_cond);//唤醒生产者 
    }

    void Equeue(const T &in) // 入队列（生产者）
    {
        pthread_mutex_lock(&_mutex);
        while (IsFull())
        {
            //等待
            pthread_cond_wait(&_p_cond,&_mutex);
        }
        //唤醒或者没有满
        _block_queue.push(in);//输入队列内容
        pthread_mutex_unlock(&_mutex);
         //消费者消费
        pthread_cond_signal(&_c_cond);//唤醒消费者

    
    }

    ~BlockQueue()
    {
        pthread_mutex_destroy(&_mutex);
        pthread_cond_destroy(&_p_cond);
        pthread_cond_destroy(&_c_cond);
    }

private:
    std::queue<T> _block_queue;
    int _max_cap;           //
    pthread_mutex_t _mutex; // 互斥量
    pthread_cond_t _p_cond; // 生产者条件变量
    pthread_cond_t _c_cond; // 消费者条件变量
};