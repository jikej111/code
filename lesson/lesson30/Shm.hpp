#ifndef __SHM_HPP__
#define __SHM_HPP__

#include <iostream>
#include <string>
#include<cstring>
#include <cerrno>
#include <cstdio>
#include <sys/ipc.h>
#include <sys/shm.h>
#include<sys/types.h>

const std::string gpathname = "/home/ubuntu/lesson/lesson30";
const int gproj_id = 0x66;
const int gCreater = 1;
const int gUser = 2;
const int gshmsize = 4096;

class Shm
{

private:
    key_t GetCommkey()
    {
        key_t k = ftok(_pathname.c_str(), _proj_id);
        if (k < 0)
        {
            perror("ftok()");
        }
        return k;
    }

    // 创建共享内存
    int GetShmHelper(key_t key, int size, int flag)
    {
        int shmid = shmget(key, size, flag);
        if (shmid < 0)
        {
            perror("shmget");
        }
        return shmid;
    }

    std::string RoleToString(int _who)
    {
        if (_who == gCreater)
        {
            return "Creater";
        }
        else if (_who == gUser)
        {
            return "User";
        }
        else 
            return "None";
    }

    void *AttachShm()
    {
        if (_shmadder != nullptr)
            DetachShm(_shmadder);
        void *shmadder = shmat(_shmid, nullptr, 0);
        if (shmadder == nullptr)
        {
            perror("shamt");
        }
        std::cout << "who: " << RoleToString(_who) << " attach done... " << std::endl;
        return shmadder;
    }

    void DetachShm(void *shmadder)
    {
        if (shmadder == nullptr)
            return;
        shmdt(shmadder);
        std::cout << "who: " << RoleToString(_who) << " detach done ..." << std::endl;
    }

public:
    Shm(const std::string &pathname, const int proj_id, const int who)
        : _pathname(pathname), _proj_id(proj_id), _who(who),_shmadder(nullptr)
    {
        _key = GetCommkey();
        if (_who == gCreater)
        {
            GetShmForCreate();
        }
        else if (_who == gUser)
        {
            GetShmForUser();
        }

        _shmadder = AttachShm();

        std::cout << "key: " << ToHex(_key) << std::endl;
        std::cout << "shmid: " << _shmid << std::endl;
    }

    ~Shm()
    {
        if (_who == gCreater)
        {
            int res = shmctl(_shmid, IPC_RMID, nullptr);
        }
        std::cout << "shm remove done" << std::endl;
    }

    std::string ToHex(key_t key)
    {
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "0x%x", key);
        return buffer;
    }

    bool GetShmForCreate()
    {
        if (_who == gCreater)
        {
            _shmid = GetShmHelper(_key, gshmsize, IPC_CREAT);
            if (_shmid >= 0)
            {
                std::cout << "shm create done" << std::endl;
                return true;
            }
        }
        return false;
    }

    bool GetShmForUser()
    {
        if (_who == gUser)
        {
            _shmid = GetShmHelper(_key, gshmsize, IPC_CREAT);
            if (_shmid >= 0)
            {
                std::cout << "shm get done" << std::endl;
                return true;
            }
        }
        return false;
    }

    void* Adder()
    {
        return _shmadder;
    }

    void Zero()
    {
        if(_shmadder)
        {
            memset(_shmadder,0,gshmsize);
        }
    }
private:
    const std::string _pathname;
    const int _proj_id;
    key_t _key;
    int _shmid;
    int _who;
    void *_shmadder;
};

#endif