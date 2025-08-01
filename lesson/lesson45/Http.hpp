#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <fstream>

const static std::string base_sep = "\r\n";
const static std::string line_sep = ": ";
const static std::string prefixpath = "wwwroot";
const static std::string homepage = "index.html";
const static std::string httpversion = "HTTP/1.0";
const static std::string spacesep = " ";
const static std::string suffixsep = ".";
const static std::string html = "404.html";
const static std::string args_sep = "?";

class HttpRequest
{
public:
    // 只对空行进行初始化
    HttpRequest() : _blank_line(base_sep), _path(prefixpath)
    {
    }

    // 按行读取
    std::string GetLine(std::string &reqstr)
    {
        auto pos = reqstr.find(base_sep); // 找分隔符“\r\n”
        if (pos == std::string::npos)
            return std::string();                 // 没有找到返回
        std::string line = reqstr.substr(0, pos); // substr(前闭后开区间]
        reqstr.erase(0, line.size() + base_sep.size());
        return line.empty() ? base_sep : line;
    }

    void ParseReqline()
    {
        std::stringstream ss(_req_line);
        ss >> _method >> _url >> _version; // 以空格为分隔符将请求行的数据进行分离
       

        // 如果method是Get的话，对url处理（Get会把输入的参数放在URL里）
        if (strcasecmp(_method.c_str(), "GET") == 0)
        {
            auto pos = _url.find(args_sep);
            if (pos != std::string::npos)
            {
                _body_text = _url.substr(pos + args_sep.size());
                _url.resize(pos);
            }
        }

        _path += _url;

        if (_path[_path.size() - 1] == '/')
        {
            _path += homepage;
        }

        // wwwroot/index.html(找出.html)在—_path中找
        auto pos = _path.rfind(suffixsep);
        if (pos != std::string::npos)
        {
            _suffix = _path.substr(pos);
        }
        else
        {
            _suffix = ".default";
        }
    }

    void ParseReqHeader()
    {
        for (auto &header : _req_headers)
        {
            auto pos = header.find(line_sep);
            if (pos == std::string::npos)
                continue;
            std::string k = header.substr(0, pos);
            std::string v = header.substr(pos + line_sep.size());
            if (k.empty() || v.empty())
                continue;
            _headers_kv.insert(std::make_pair(k, v));
        }
    }

    // 反序列化
    void Deserialize(std::string &reqstr)
    {
        _req_line = GetLine(reqstr); // 请求行获取
        std::string header;
        do
        {
            header = GetLine(reqstr);
            if (header.empty())
                break;
            if (header == base_sep)
                break;
            _req_headers.push_back(header); // 报头获取

        } while (true);
        // 正文获取
        if (!reqstr.empty())
        {
            _body_text = reqstr;
        }

        // 进一步序列化
        ParseReqline();   // 对请求行进行细分序列化
        ParseReqHeader(); // 对报头进行k_v序列化
    }

    void Print()
    {
        std::cout << "-------------------------------" << std::endl;
        std::cout << "###: " << _req_line << std::endl;
        for (auto &header : _req_headers)
        {
            std::cout << "@@@: " << header << std::endl;
        }
        std::cout << "***: " << _blank_line << std::endl;
        std::cout << ">>>: " << _body_text << std::endl;

        std::cout << "Method: " << _method << std::endl;
        std::cout << "URL: " << _url << std::endl;
        std::cout << "Version: " << _version << std::endl;

        for (auto head_kv : _headers_kv)
        {
            std::cout << ")))" << head_kv.first << "->" << head_kv.second << std::endl;
        }
    }

    std::string Url()
    {
        LOG(DEBUG, "client want url %s\n", _url.c_str());
        return _url;
    }

    std::string Path()
    {
        LOG(DEBUG, "client want path %s\n", _path.c_str());
        return _path;
    }

    std::string Suffix()
    {

        return _suffix;
    }

    std::string Method()
    {
        LOG(DEBUG, "client request methon is %s\n", _method.c_str());
        return _method;
    }

    std::string GetBodyText()
    {
        LOG(DEBUG, "Client request method is %s, args: %s, request path: %s,_body_text is %s\n",
            _method.c_str(), _body_text.c_str(), _path.c_str(),_body_text.c_str());
        return _body_text;
    }

    ~HttpRequest()//
    {
    }

private:
    // 基本的http格式
    std::string _req_line;                 // 请求行
    std::vector<std::string> _req_headers; // 请求报头
    std::string _blank_line;               // 空行
    std::string _body_text;                // 正文

    // 进一步序列化
    std::string _method;                                      // 请求方法
    std::string _url;                                         // 统一资源定位
    std::string _path;                                        // 请求资源路径
    std::string _suffix;                                      // 请求资源文件后缀名
    std::string _version;                                     // 版本
    std::unordered_map<std::string, std::string> _headers_kv; // 报头K_V存储
};

class HttpResponse
{
public://
    HttpResponse() : _version(httpversion), _blank_line(base_sep)
    {
    }

    void AddCode(int code, const std::string &desc)
    {
        _status_code = code;
        _desc = desc;
    }

    void AddHeader(const std::string &k, const std::string &v)
    {
        _headers_kv[k] = v;
    }
    
    void AddBody(const std::string &_body_txt)
    {
        _resp_body_text = _body_txt;
        // std::cout<<_resp_body_text<<std::endl;
    }
    // 序列化
    std::string Serialize()
    {
        // 构建状态行
        _status_line = _version + spacesep + std::to_string(_status_code) + spacesep + _desc + base_sep;
        // 构建报头
        for (auto &header : _headers_kv)
        {
            std::string header_line = header.first + line_sep + header.second + base_sep;
            _resp_headers.push_back(header_line);
        }
        // 空行和正文

        // 正式序列化
        std::string responsestr = _status_line;
        for (auto &line : _resp_headers)
        {
            responsestr += line;
        }
        responsestr += _blank_line;
        responsestr += _resp_body_text;

        return responsestr;
    }

    ~HttpResponse()
    {
    }

private:
    // 最近基本的格式
    std::string _status_line;
    std::vector<std::string> _resp_headers;
    std::string _blank_line;
    std::string _resp_body_text;

    // 细分
    std::string _version; // 版本
    int _status_code;     // 状态码
    std::string _desc;    // 状态码描述
    std::unordered_map<std::string, std::string> _headers_kv;
};

using func_t = std::function<HttpResponse(HttpRequest &)>;

class HttpServer
{
public:
    HttpServer()
    {

        _mine_type.insert(std::make_pair(".html", "text/html"));
        _mine_type.insert(std::make_pair(".jpg", "image/jpg"));
        _mine_type.insert(std::make_pair(".png", "image/png"));
        _mine_type.insert(std::make_pair(".default", "text/html"));

        _code_to_desc.insert(std::make_pair(100, "Continue"));
        _code_to_desc.insert(std::make_pair(200, "OK"));
        _code_to_desc.insert(std::make_pair(201, "Create"));
        _code_to_desc.insert(std::make_pair(404, "NOT Found"));
    }

    std::string GetFileContent(const std::string &path)
    {
        std::ifstream in(path, std::ios::binary); // 二进制读文件
        if (!in.is_open())
        {
            // LOG(DEBUG, "open file error\n");
            return std::string();
        }

        in.seekg(0, in.end);
        int filesize = in.tellg(); // 获取content的大小
        in.seekg(0, in.beg);

        std::string content;
        content.resize(filesize);
        in.read((char *)content.c_str(), filesize);
        in.close();
        return content;
    }

    std::string HandlerHttpRequest(std::string &reqstr) // 回调函数
    {
        std::cout << "-------------------" << std::endl;
        std::cout << reqstr;
        std::cout << "-------------------" << std::endl;


        // 请求
        HttpRequest req;
        HttpResponse resp;
        req.Deserialize(reqstr);
        req.Method();  
        req.GetBodyText(); 

        if (req.Path() == "wwwroot/redir")
        {
            // 处理重定向静态页面
            std::string redir_path = "https://www.qq.com";
            resp.AddCode(302, _code_to_desc[302]);
            resp.AddHeader("Location", redir_path);
        }
        else if (!req.GetBodyText().empty())
        {
            if (IsServiceExit(req.Path()))
                resp = _service_list[req.Path()](req);
        }
        else
        {
            std::string content = GetFileContent(req.Path());
            if (content.empty())
            {
                // 处理404.html静态页面
                // std::cout<<"hello"<<std::endl;
                content = GetFileContent("wwwroot/404.html");
                // std::cout<<"hhehehh"<<std::endl;
                resp.AddCode(404, _code_to_desc[404]);
                resp.AddHeader("Content-Length", std::to_string(content.size()));
                resp.AddHeader("Content-Type", _mine_type[".html"]);
                resp.AddBody(content);
            }
            else
            {
                // 处理正常静态界面
                resp.AddCode(200, _code_to_desc[200]);
                resp.AddHeader("Content-Length", std::to_string(content.size()));
                resp.AddHeader("Content-Type", _mine_type[req.Suffix()]);
                resp.AddBody(content);
            }
        }
        std::cout<<"wwwww"<<std::endl;
        return resp.Serialize();
    }

    // 插入方法
    void InsertService(const std::string &service_name, func_t f)
    {
        std::string s = prefixpath + service_name;
        _service_list[s] = f;
    }

    // 检查方法是否存在
    bool IsServiceExit(const std::string &service_name)
    {
        auto iter = _service_list.find(service_name);
        if (iter != _service_list.end())
            return true;
        else
            return false;
    }

    ~HttpServer()
    {
    }

private:
    std::unordered_map<std::string, std::string> _mine_type;
    std::unordered_map<int, std::string> _code_to_desc;
    std::unordered_map<std::string, func_t> _service_list; // 服务列表
};