#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

#include "log.hpp"

using namespace log_ns;

const  static std::string sep=": ";

class Dict
{

private:
    //加载字典文件
    void LoadDict(const std::string& path)
    {
        //1.读文件的方式打开文件
        std::ifstream in(path);
        if(!in.is_open())
        {
            LOG(FATAL,"open %s faile\n",path.c_str());
        }
        //2.按行读取文件内容
        std::string line;
        while(std::getline(in,line))
        {
            LOG(DEBUG,"load info %s ,success\n",line.c_str());
            if(line.empty())
                continue;
            auto pos=line.find(sep);
            if(pos==std::string::npos)
                continue;
            //提取字符串
            std::string key=line.substr(0,pos);
            if(key.empty())
                continue;
            std::string value=line.substr(pos+sep.size());
            if(value.empty())
                continue;
            //将k_v数据插入unodered_map里
            _dict.insert(std::make_pair(key,value));

        }
        //3.关闭文件
        LOG(DEBUG,"close %s done\n",path.c_str());
        in.close();
    }

public:
    Dict(const std::string dict_path)
        : _dict_path(dict_path)
    {
        LoadDict(_dict_path);
    }

    //输入单词进行翻译
    std::string Translate(std::string word)
    {
        if(word.empty())
            return "None";
        auto iter=_dict.find(word);
        if(iter==_dict.end())
            return "None";
        else
            return iter->second;

    }

    ~Dict()
    {
    }

private:
    std::unordered_map<std::string, std::string> _dict; // 字典结构
    std::string _dict_path;                             // 字典文件路径
};


