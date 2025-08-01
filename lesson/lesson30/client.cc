#include "Shm.hpp"

int main() 
{
    Shm shm(gpathname, gproj_id, gUser);
    shm.Zero();
    char* shmadder=(char*)shm.Adder();
    shmadder="hello ";

    return 0;
}  