#pragma once
#include<iostream>
#include<string>
#include<vector>
#include<pthread.h>

#include"ThreadPool.hpp"
#include"Thread.hpp"
#include"InetAddr.hpp"
#include"LockGuard.hpp"

using task_t=std::function<void()>;
class Route
{
public:
    Route()
    {
        pthread_mutex_init(&_mutex,nullptr);
    }

    //检查用户是否在 在线列表中(在：不做处理:不在：添加到用户列表里)
    void CheckOnlineUser(InetAddr& who)
    {
        LockGuard lockguard(&_mutex);
        for(auto& user:_online_user)
        {
            if(who==user)
            {
                LOG(DEBUG,"[%s] is exits\n",who.AddrStr().c_str());
                return ;
            }
        }
        LOG(DEBUG,"[%s] is not exits\n",who.AddrStr().c_str());
        _online_user.push_back(who);
    }

    //移除用户(std::vector删除元素时，需要使用迭代器删除)
    void offline(InetAddr& who)
    {
        LockGuard lockguard(&_mutex);
        auto iter=_online_user.begin();
        for(;iter!=_online_user.end();iter++)
        {
            if(!(*iter==who))
            {
                LOG(DEBUG,"[%s] is erase\n",who.AddrStr().c_str());
                _online_user.erase(iter);
                break;
            }
        }

    }

    //转发消息具体实现
    void ForwardHelper(int sockfd,const std::string message,InetAddr& addr)
    {
        LockGuard lockguard(&_mutex);
        std::string send_message="["+addr.AddrStr()+"]#"+message;
        for(auto& user:_online_user)
        {
            struct sockaddr_in peer=user.Addr();
            LOG(DEBUG,"Forward message to %s,message is %s\n",addr.AddrStr().c_str(),message);
            ::sendto(sockfd,message.c_str(),sizeof(message)-1,0,(struct sockaddr* )&peer,sizeof(peer));
        }
    }

    //转发消息
    void Forward(int sockfd,const std::string message,InetAddr& addr)
    {
        //1.检查是否在 用户在线列表
        CheckOnlineUser(addr);
        //2。测试一下offline()函数
        if(message=="quit"||message=="Q")
            offline(addr);
        //3.转发消息
        //ForwardHelper(sockfd,message,addr);
        task_t t=std::bind(&Route::ForwardHelper,this,sockfd,message,addr);
        ThreadPool<task_t>::GetInstance()->Equeue(t);//zhe

    }

    ~Route()
    {
        pthread_mutex_destroy(&_mutex);
    }
private:
    std::vector<InetAddr> _online_user;//用户在线列表
    pthread_mutex_t _mutex;

};
