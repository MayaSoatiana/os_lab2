#pragma once

#ifdef _WIN32
    #include <windows.h>
    typedef HANDLE OsThread;
#else
    #include <pthread.h>
    typedef pthread_t OsThread;
#endif

int CreateThread(OsThread* thread, void* (*routine)(void*), void* arg);
int JoinThread(OsThread thread);
