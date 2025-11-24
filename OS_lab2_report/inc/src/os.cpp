#include "os.h"

#ifdef _WIN32

struct WinThreadWrapper {
    void* (*user_routine)(void*);
    void* user_arg;
};

DWORD WINAPI WindowsThreadWrapper(LPVOID param) {
    WinThreadWrapper* wrapper = static_cast<WinThreadWrapper*>(param);
    wrapper->user_routine(wrapper->user_arg);
    delete wrapper;
    return 0;
}

int CreateThread(OsThread* thread, void* (*routine)(void*), void* arg) {
    WinThreadWrapper* wrapper = new WinThreadWrapper{routine, arg};
    *thread = CreateThread(NULL, 0, WindowsThreadWrapper, wrapper, 0, NULL);
    return (*thread != NULL) ? 0 : -1;
}

int JoinThread(OsThread thread) {
    DWORD result = WaitForSingleObject(thread, INFINITE);
    CloseHandle(thread);
    return (result == WAIT_OBJECT_0) ? 0 : -1;
}

#else

int CreateThread(OsThread* thread, void* (*routine)(void*), void* arg) {
    return pthread_create(thread, NULL, routine, arg);
}

int JoinThread(OsThread thread) {
    return pthread_join(thread, NULL);
}

#endif