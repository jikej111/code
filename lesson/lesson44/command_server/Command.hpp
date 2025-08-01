#include <set>
#include <string>
#include <cstdio>
#include <cstring>
#include "InetAddr.hpp"
#include "log.hpp"

using namespace log_ns;
class Command
{

public:
    Command()
    {
        // 白名单
        _safe_command.insert("ls");
        _safe_command.insert("touch");
        _safe_command.insert("pwd");
        _safe_command.insert("whoami");
        _safe_command.insert("which");
    }

    bool SafeCheck(const std::string &cmdstr)
    {
        for (auto &cmd : _safe_command)
        {
            // 只比较命令字符串的前面字符
            if (strncmp(cmd.c_str(), cmdstr.c_str(), cmd.size()))
            {
                return true;
            }
        }
        return false;
    }

    std::string Excute(const std::string &cmdstr)
    {
        if (!SafeCheck(cmdstr))
        {
            return "unsafe!!!";
        }
        std::string result;
        FILE *fp = popen(cmdstr.c_str(), "r"); // 执行外部命令
        if (fp)
        {
            // 按行读取
            char line[1024];
            while (fgets(line, sizeof(line), fp))
            {
                result += line;
            }
            return result.empty() ? "success" : result;
        }
        return "Excute error";
    }

    void HandlerCommand(int sockfd, InetAddr &addr)
    {
        // 长服务
        while (true)
        {
            // 接收命令
            char commandbuffer[1024];
            ssize_t n = recv(sockfd, commandbuffer, sizeof(commandbuffer) - 1, 0);
            if (n > 0)
            {
                commandbuffer[n] = 0;
                LOG(INFO, "get command from [client %s] success,command is %s\n", addr.AddrStr().c_str(), commandbuffer);
                std::string result = Excute(commandbuffer);
                // 转发结果给客户端
                send(sockfd, result.c_str(), result.size(), 0);
            }
            else if (n == 0) // 读到文件末尾
            {
                LOG(INFO, "client %s quit\n", addr.AddrStr().c_str());
                break;
            }
            else
            {
                LOG(FATAL, "read error");
                break;
            }
        }
    }

    ~Command()
    {
    }

private:
    std::set<std::string> _safe_command;
};