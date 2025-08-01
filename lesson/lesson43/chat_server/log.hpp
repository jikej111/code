#pragma once
#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <ctime>
#include <time.h>
#include <string>
#include <cstring>
#include <stdarg.h>
#include <fstream>
#include "LockGuard.hpp"
#include <pthread.h>
namespace log_ns
{
    // 日志等级
    enum
    {
        DEBUG = 1,
        INFO,
        WARNING,
        ERROR,
        FATAL
    };

    std::string LevelToString(int level)
    {
        switch (level)
        {
        case DEBUG:
            return "DEBUG";
        case INFO:
            return "INFO";
        case WARNING:
            return "WARNING";
        case ERROR:
            return "ERROR";
        case FATAL:
            return "FATAL";
        default:
            return "UNKNOW";
        }
    }

    std::string GetCurrTime()
    {
        time_t now = time(nullptr);
        struct tm *curr_time = localtime(&now);
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "%2d-%02d-%02d %02d:%02d:%02d",
                 curr_time->tm_year + 1900,
                 curr_time->tm_mon + 1,
                 curr_time->tm_mday,
                 curr_time->tm_hour,
                 curr_time->tm_min,
                 curr_time->tm_sec);

        return buffer;
    }

    // 日志信息
    class logmessage
    {

    public:
        std::string _level; // 日志等级
        pid_t _id;          // pid
        std::string _filename;
        int _filenumber;
        std::string _curr_time;
        std::string _message_info;
    };

#define SCREEN_TYPE 1
#define FILE_TYPE 2

    std::string gfile = "./log.txt";
    pthread_mutex_t gmutex = PTHREAD_MUTEX_INITIALIZER;
    // 日志
    class Log
    {
    public:
        Log(const std::string &logfile = gfile) : _type(SCREEN_TYPE), _logfile(logfile)
        {
        }

        void Enable(int type) // 设置打印类型
        {
            _type = type;
        }

        void FlushLogToScreen(const logmessage &lg)
        {
            printf("[%s][%d][%s][%d][%s]  %s\n",
                   lg._level.c_str(),
                   lg._id,
                   lg._filename.c_str(),
                   lg._filenumber,
                   lg._curr_time.c_str(),
                   lg._message_info.c_str());
        }
        void FlushLogToFile(const logmessage &lg)
        {
            std::ofstream out(_logfile, std::ios::app); // 打开文件
            if (!out.is_open())
                return;
            char logtxt[1024];
            snprintf(logtxt, sizeof(logtxt), "[%s][%d][%s][%d][%s]  %s\n",
                     lg._level.c_str(),
                     lg._id,
                     lg._filename.c_str(),
                     lg._filenumber,
                     lg._curr_time.c_str(),
                     lg._message_info.c_str());
            out.write(logtxt, strlen(logtxt)); // 将logtxt里的数据写入
            out.close();
        }

        void FlushLog(const logmessage &lg)
        {
            LockGuard lockguard(&gmutex); // RAII锁
            switch (_type)
            {
            case SCREEN_TYPE:
                FlushLogToScreen(lg);
                break;
            case FILE_TYPE:
                FlushLogToFile(lg);
                break;
            }
        }

        void logMessage(std::string filename, int filenumber, int level, const char *format, ...)
        {
            // 1.处理数据
            logmessage lg;
            lg._level = LevelToString(level);
            lg._id = getpid();
            lg._filename = filename;
            lg._filenumber = filenumber;
            lg._curr_time = GetCurrTime();

            // 处理可变参数部分...(_message_info)
            va_list ap;
            va_start(ap, format);
            char log_info[128];
            vsnprintf(log_info, sizeof(log_info), format, ap);
            va_end(ap);
            lg._message_info = log_info;

            // 2.打印数据
            FlushLog(lg);
        }

        ~Log()
        {
        }

    private:
        int _type;            // 打印方式
        std::string _logfile; // 文件名
    };

    Log lg;
#define LOG(level, Format, ...)                                        \
    do                                                                 \
    {                                                                  \
        lg.logMessage(__FILE__, __LINE__, level, Format, ##__VA_ARGS__); \
    } while (0)
#define EnableScreen()          \
    do                          \
    {                           \
        lg.Enable(SCREEN_TYPE); \
    } while (0)
#define EnableFILE()          \
    do                        \
    {                         \
        lg.Enable(FILE_TYPE); \
    } while (0)
}