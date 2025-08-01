// 进程池的创建
#include <iostream>
#include <unistd.h>
#include <string>
#include <vector>
#include <sys/wait.h>
#include "Task.hpp"
using namespace std;

// void work(int rfd)
// {
//     while (true)
//     {
//         int command = 0;
//         int n = read(rfd, &command, sizeof(command));
//         if (n == sizeof(int)) // 获取到命令，直接执行命令
//         {
//             cout << "pid:" << getpid() << "header task:" << endl;
//             Excute_Task(command);
//         }
//         else if (n == 0) // 读到末尾，退出循环。返回到主函数，关闭pipefd[1],达到退出子进程的目的
//         {
//             cout << "pid:" << getpid() << "subprocess quit" << endl;
//             break;
//         }
//     }
// }


// 形参规范
// const &：输入型参数
//& ：输入输出行参数
//* ；输出型参数

// master的创建
class Channel
{
public:
    Channel(int wfd, pid_t subprocessid, const string &name) 
    : _wfd(wfd), _subprocessid(subprocessid), _name(name)
    {
    }

    ~Channel()
    {
    }

    void ChannelClose()
    {
        close(_wfd);
    }

    void Wait()
    {
        pid_t rid = waitpid(_subprocessid, nullptr, 0);
        if (rid > 0)
        {
            cout << "pid: " << _subprocessid << "  wait success" << endl;
        }
    }
    int getwfd()
    {
        return _wfd;
    }
    pid_t getsubprocessid()
    {
        return _subprocessid;
    }

    string getname()
    {
        return _name;
    }

private:
    int _wfd;            // 可以去创建管道文件
    pid_t _subprocessid; // 可以创建子进程
    string _name;
};

// 创建信道和子进程
void CreateChannelAndSub(int num, vector<Channel> *channels,task_t task)
{
    for (int i = 0; i < num; i++)
    {
        // 创建管道
        int pipefd[2] = {0};
        int n = pipe(pipefd);
        if (n < 0)
            exit(1);

        // 创建子进程
        pid_t id = fork();
        if (id == 0)
        {
            //解决bug
            if(!channels->empty())
            {
                //在创建新的管道之前，关闭继承下来的写端(此时创建的新的管道，没有里面原来创建的写端)
                //关闭的是子进程的写端，并不影响父进程的写端（父子继承的独立性）
                for(auto& channel: *channels) channel.ChannelClose();
            }
            // 进入子进程
            close(pipefd[1]);
            dup2(pipefd[0],0);
            //work(pipefd[0]);
            //work();
            task();
            close(pipefd[0]);
            exit(0);
        }
        // 父进程
        close(pipefd[0]);
        string channle_name = "Channel" + to_string(i);
        channels->push_back(Channel(pipefd[1], id, channle_name));
        // close(pipefd[1]);
    }
}

int Next_Channel(int channel)
{
    static int next = 0;
    channel = next;
    next++;
    // next%=channel;//进行轮询（从0->channel一直循环操作，保证每个数都能多次被用到）
    return channel;
}

void Send_Task_Command(Channel &channel, int taskcommand)
{
    write(channel.getwfd(), &taskcommand, sizeof(taskcommand));
}

void CtrlSubProcessOneTime(vector<Channel> channels)
{
    // a.选择一个任务
    int task_command = Select_Task();
    // b.选择一个管道和子进程
    int channel_index = Next_Channel(channels.size());
    // c.发送任务
    Send_Task_Command(channels[channel_index], task_command);

    cout << "taskcomand: " << task_command << "channel: " << channels[channel_index].getname()
         << " subprocess:" << channels[channel_index].getsubprocessid() << endl;
}

void CtrlSubProcess(vector<Channel> channels, int times = -1)
{
    //
    if (times > 0)
    {
        while (times--)
        {
            CtrlSubProcessOneTime(channels);
        }
    }
    else
    {
        while (true)
        {
            CtrlSubProcessOneTime(channels);
        }
    }
}

void CleanUpSubProcess(vector<Channel> channels)
{
    // a.关闭所有的写端口,达到关闭所有的管道的目的
    for (auto &channel : channels)
    {
        channel.ChannelClose();
    }
    // b.在关闭完所有的子进程后，我们需要对子进程进行等待回收
    for (auto &channel : channels)
    {
        channel.Wait();
    }
}
//    ./ProcessPool 5
int main(int argc, char *argv[])
{

    if (argc != 2)
    {
        return 1;
    }

    int num = stoi(argv[1]);
    Init_Task();
    vector<Channel> channels;

    // 1.创建信道和子进程
    CreateChannelAndSub(num, &channels,work);
    // 2.控制一个子进程
    CtrlSubProcess(channels, 10);
    // 3.回收管道和子进程
    CleanUpSubProcess(channels);

    // for(auto& channel:channels)
    // {
    //     cout<<"+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++"<<endl;
    //     cout<<"_wid: "<<channel.getwfd()<<endl;
    //     cout<<"_subprocessid: "<<channel.getsubprocessid()<<endl;
    //     cout<<"_name: "<<channel.getname()<<endl;
    // }

    //sleep(100);
    return 0;
}