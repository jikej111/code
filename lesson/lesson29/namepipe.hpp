#pragma once
#include <iostream>
#include <cstdio>
#include <cerrno>
#include <string>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include<fcntl.h>
using namespace std;

// 定义一个公有的管道文件路径
const string com_path = "./mkfifo";

#define Creater 1
#define User 2
#define Defaultfd -1
#define Read O_RDONLY
#define Write O_WRONLY
#define SIZE 4096


// 创建一个有名管道类，实现有名管道的创建和删除
class NamePiped
{
private:
    bool OpenNamePipe(int model)
    {
        _fd=open(_path_fifo.c_str(),model);
        if(_fd<0)
        {
            return false;
        }
        return true;
    }

public:
    NamePiped(const string &path_fifo, int who)
        : _path_fifo(path_fifo), _id(who), _fd(Defaultfd)
    {
        if (_id == Creater)
        {
            int res = mkfifo(_path_fifo.c_str(), 0666);
            if (res != 0)
            {
                perror("mkfifo");
            }
            cout << "create namepipe suceess" << endl;
        }
    }

    ~NamePiped()
    {
        sleep(2000);
        if (_id == Creater)
        {
            int ret = unlink(_path_fifo.c_str());
            if (ret != 0)
            {
                perror("unlink");
            }
            cout<<"free namepipe success"<<endl;
        }
        if(_fd!=Defaultfd)
        {
            close(_fd);
        }
    }

   bool OpenForWrite()
   {
        return OpenNamePipe(Write);
   }

   bool OpenForRead()
   {
        return OpenNamePipe(Read);
   }

   int WritePathPipe(const string& in)//输入行参数，不需要修改
   {
        return write(_fd,in.c_str(),sizeof(in));
   }

   int ReadPathPipe(string* out)//输出型参数
   {
        char buffer[SIZE];
        int n=read(_fd,buffer,sizeof(buffer));
        if(n>0)
        {
            buffer[n]=0;
            *out=buffer;
        }
        return n;

   }

private:
    const string _path_fifo; // 文件路径名
    int _id;                 // 表示身份
    int _fd;                 // 文件描述符
};
