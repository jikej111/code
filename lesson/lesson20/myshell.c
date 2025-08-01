#include<stdio.h>
#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<sys/wait.h>
#include<sys/types.h>
#include<string.h>
#include<errno.h>

#define SIZE 512
#define NUM 32
#define ZERO '\0'
#define SPL " "
#define SkipPath(p)do{p+=strlen(p)-1;while(*p!='/') p--;}while(0)

char* g_Argv[NUM];//定义一个全局变量，用来存放分割后的命令
char cwd[SIZE*2];//定义cwd存放cd后改变的环境变量
int lastcode=0;

void Die()
{
    exit(1);
}

const char* GetHomeName()
{
    const char* home_name=getenv("HOME");
    if(home_name==NULL) return "/root";
    else
        return home_name;
}

const char* GetUserName()
{
    const char* user_name=getenv("USER");
    if(user_name==NULL) return "None";
    else
        return user_name;
}

const char* GetHostName()
{
    const char* host_name=getenv("HOSTNAME");
    if(host_name==NULL) return "None";
    else
        return host_name;
}

const char* GetCwd()
{
    const char* cwd=getenv("PWD");
    if(cwd==NULL) return "None";
    else
        return cwd;
}

 void MakeCommandLinePrint()
{
    char line[SIZE];
    const char* user_name=GetUserName();
    const char* host_name=GetHostName();
    const char* cwd=GetCwd();
    SkipPath(cwd);
    snprintf(line,sizeof(line),"[%s@%s:%s]>",user_name,host_name,cwd+1);
    printf("%s",line);
    fflush(stdout);
}

int GetUserCommand(char command[],size_t size)
{
    char* s=fgets(command,size,stdin);
    if(s==NULL) return -1;
    command[strlen(command)-1]=ZERO;
    return strlen(command);
}


void SplitCommand(char command[],size_t size) 
{
    g_Argv[0]=strtok(command,SPL);
    int index=1;
    while((g_Argv[index++]=strtok(NULL,SPL)));

}

void cd()
{
    const char* path=g_Argv[1];
    if(path==NULL)
    {
        path=GetHomeName();
    }else
    {
        chdir(path);
    }
    
    //刷新当前路径
    char temp[SIZE];
    getcwd(temp,sizeof(temp));

    snprintf(cwd,sizeof(cwd),"PWD=%s",temp);

    putenv(cwd);
}

int CheckBuild()
{
    int yes = 0;
    if (strcmp(g_Argv[0], "cd") == 0)
    {
        yes = 1;
        cd();
    }
    else if(strcmp(g_Argv[0],"echo")==0&&strcmp(g_Argv[1],"$?")==0)
    {
        yes=1;
        printf("%d\n",lastcode);

    }
   
    return yes;
   

}
 
        

void ExecueCommand()
{
    pid_t id=fork();
    if(id<0) Die();
    else if(id==0)
    {
        execvp(g_Argv[0],g_Argv);
        exit(errno);
    }else
    {
        //father process  
        int status=0;
        pid_t rid=waitpid(id,&status,0);
        if(rid>0)
        {
            lastcode=WEXITSTATUS(status);
            if(lastcode!=0) 
            printf("%s: %s %d\n",g_Argv[0],strerror(lastcode),lastcode);

        }
    }
}

int main()
{
    int quit=0;
    while (!quit)
    {
        // 1.打印命令行字符串
        MakeCommandLinePrint();
        // 2.获取命令
        char command[SIZE];
        int n = GetUserCommand(command, sizeof(command));
        (void)n;

        // 3.分割命令
        SplitCommand(command, sizeof(command));
        //4.检查是否是内键命令
        int yes=CheckBuild();
        if(yes==1) continue;
        // 5.执行命令(进程替换)./
        ExecueCommand();
    }
    return 0;
}