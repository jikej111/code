#include"namepipe.hpp"
//往管道中写数据
int main()
{
    NamePiped pipe(com_path,User);
    if(pipe.OpenForWrite())
    {
        cout<<"client open namepipe for write"<<endl;
        while(true)
        {
            string message;
            getline(cin,message);
            pipe.WritePathPipe(message);
        }
    }
    return 0;
}