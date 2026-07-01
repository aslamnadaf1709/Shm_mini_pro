#include "../include/SharedMemoryIPC.h"

SharedMemoryIPC::SharedMemoryIPC()
{
    shm_fd = -1;
    data = nullptr;
    semEmpty = nullptr;
    semFull = nullptr;
}

SharedMemoryIPC::~SharedMemoryIPC()
{
    // Destructor does not automatically cleanup to avoid accidental deletion

}

bool SharedMemoryIPC::createSharedMemory()
{
    shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (shm_fd < 0)
    {
        perror("shm_open failed");
        return false;
    }

    if (ftruncate(shm_fd, sizeof(SharedData)) == -1)
    {
        perror("ftruncate failed");
        return false;
    }

    data = (SharedData *)mmap(0, sizeof(SharedData), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (data == MAP_FAILED)
    {
        perror("mmap failed");
        return false;
    }

    semEmpty = sem_open(SEM_EMPTY, O_CREAT, 0666, 1); // initially empty = 1
    semFull = sem_open(SEM_FULL, O_CREAT, 0666, 0);   // initially full = 0

    if (semEmpty == SEM_FAILED || semFull == SEM_FAILED)
    {
        perror("sem_open failed");
        return false;
    }

    std::cout << "[Producer] Shared Memory + Semaphores Created Successfully!\n";
    return true;
}

bool SharedMemoryIPC::openSharedMemory()
{
    shm_fd = shm_open(SHM_NAME, O_RDWR, 0666);
    if (shm_fd < 0)
    {
        perror("shm_open failed");
        return false;
    }

    data = (SharedData *)mmap(0, sizeof(SharedData), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (data == MAP_FAILED)
    {
        perror("mmap failed");

        return false;
    }

    semEmpty = sem_open(SEM_EMPTY, 0);
    semFull = sem_open(SEM_FULL, 0);

    if (semEmpty == SEM_FAILED || semFull == SEM_FAILED)
    {
        perror("sem_open failed");
        return false;
    }

    std::cout << "[Consumer] Connected to Shared Memory Successfully!\n";
    return true;
}

void SharedMemoryIPC::writeMessage(const char *msg)
{
    sem_wait(semEmpty); // wait until buffer is empty

    strncpy(data->buffer, msg, BUFFER_SIZE);
    data->buffer[BUFFER_SIZE - 1] = '\0';

    std::cout << "[Producer] Written: " << data->buffer << "\n";

    sem_post(semFull); // signal buffer is full
}

void SharedMemoryIPC::readMessage(char *out)
{
    sem_wait(semFull); // wait until buffer is full

    strncpy(out, data->buffer, BUFFER_SIZE);
    out[BUFFER_SIZE - 1] = '\0';

    std::cout << "[Consumer] Read: " << out << "\n";

    sem_post(semEmpty); // signal buffer is empty
}

void SharedMemoryIPC::cleanup()
{
    if (data)
        munmap(data, sizeof(SharedData));

    if (shm_fd != -1)
        close(shm_fd);

    shm_unlink(SHM_NAME);

    sem_close(semEmpty);
    sem_close(semFull);

    sem_unlink(SEM_EMPTY);
    sem_unlink(SEM_FULL);

    std::cout << "[Cleanup] Shared Memory and Semaphores Removed!\n";
}