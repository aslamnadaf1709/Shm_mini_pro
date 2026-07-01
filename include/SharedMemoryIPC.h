#ifndef SHARED_MEMORY_IPC_H
#define SHARED_MEMORY_IPC_H

#include <iostream>
#include <cstring>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <semaphore.h>

#define SHM_NAME "/my_ipc_shm"
#define SEM_EMPTY "/my_sem_empty"
#define SEM_FULL "/my_sem_full"

#define BUFFER_SIZE 256

struct SharedData
{
    char buffer[BUFFER_SIZE];
};

class SharedMemoryIPC
{
private:
    int shm_fd;
    SharedData *data;

    sem_t *semEmpty;
    sem_t *semFull;

public:
    SharedMemoryIPC();
    ~SharedMemoryIPC();

    bool createSharedMemory();
    bool openSharedMemory();

    void writeMessage(const char *msg);
    void readMessage(char *out);

    void cleanup();
};

#endif