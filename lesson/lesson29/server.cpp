#include"namepipe.hpp"
//对命名管道进行控制(创建和删除管道)
//负责读取数据
int main()
{
    //创建命名管道
    NamePiped pipe(com_path,Creater);
    if(pipe.OpenForRead())
    {
        cout<<"server open namepipe for read done"<<endl;
        while(true)
        {
            string message;
            int n=pipe.ReadPathPipe(&message);
            if(n>0)
            {
                cout<<"client say: "<<message<<endl;
            }else if(n==0)
            {
                cout<<"client quit server too "<<endl;
                break;
            }
            else
            {
                cout<<"pipe.ReadPathPipe() fail"<<endl;
                break;
            }
        }
    }
    return 0;
}