#include"Shm.hpp"

int main()
{
    Shm shm(gpathname, gproj_id, gCreater);
    shm.Zero();
    char* shmadder=(char*)shm.Adder();

    while(true)
    {
        std::cout<<"shmadder memmory content : "<<shmadder<<std::endl;
        
    }

    

    return 0;

}