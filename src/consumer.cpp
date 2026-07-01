#include "../include/SharedMemoryIPC.h"

int main()
{
    SharedMemoryIPC ipc;

    if (!ipc.openSharedMemory())
    {
        std::cout << "Consumer failed to connect shared memory!\n";
        return 1;
    }

    char buffer[BUFFER_SIZE];

    while (true)
    {
        ipc.readMessage(buffer);

        if (strcmp(buffer, "exit") == 0)
        {
            std::cout << "Consumer exiting...\n";
            break;
        }
    }

    return 0;
}