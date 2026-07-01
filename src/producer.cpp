#include "../include/SharedMemoryIPC.h"

int main()
{
    SharedMemoryIPC ipc;

    if (!ipc.createSharedMemory())
    {
        std::cout << "Producer failed to create shared memory!\n";
        return 1;
    }

    std::string msg;

    while (true)
    {
        std::cout << "Enter message (type 'exit' to stop): ";
        std::getline(std::cin, msg);

        ipc.writeMessage(msg.c_str());

        if (msg == "exit")
            break;
    }

    ipc.cleanup(); // producer removes everything
    return 0;
}