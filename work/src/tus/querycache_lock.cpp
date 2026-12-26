// src: str "C:\buildworker\dac_rel_win64\build\src\game\shared\querycache.cpp" (server.dll 0x92cbc0 unlocks the
//      object at 0x128c110 with that file name; same static in client.dll)
// src: imp:tier0.dll!??0CThreadRWLock_FastRead@@QEAA@_N@Z, ??1CThreadEvent@@QEAA@XZ, ??1CThreadSemaphore@@QEAA@XZ
// Atexit destructor of the query-cache reader/writer lock: server.dll 0xc45150, client.dll 0xc81680 (48 B).
// The lock's destructor is not exported by tier0: it is the implicit one, destroying the two events and the
// semaphore in reverse declaration order.
#include <stdint.h>
#include <stddef.h>

class CThreadSyncObject {
public:
    __declspec(dllimport) ~CThreadSyncObject();
    __declspec(dllimport) bool Wait(uint32_t dwTimeout);

protected:
    void* m_hSyncObject;
    bool m_bCreatedHandle;
};

class CThreadSemaphore : public CThreadSyncObject {
public:
    __declspec(dllimport) ~CThreadSemaphore();
};

class CThreadEvent : public CThreadSyncObject {
public:
    __declspec(dllimport) CThreadEvent(bool fManualReset);
    __declspec(dllimport) ~CThreadEvent();
    __declspec(dllimport) bool Set();
};

class CThreadRWLock_FastRead {
public:
    __declspec(dllimport) CThreadRWLock_FastRead(bool bAllowRecursiveWrite); // guess: parameter name
    __declspec(dllimport) void UnlockWrite(const char* pFileName, int nLine);

protected:
    __declspec(dllimport) void HandleFirstWriteLockTransition();

    uint32_t m_nState;                 // guess: reader count and writer bits (lock xadd 0x100000 at +0)
    uint32_t m_nFlags;                 // guess: tested with 0x100000 before taking the write lock
    CThreadSemaphore m_ReadSemaphore;  // guess: the object the writer waits on (+8)
    CThreadEvent m_WriteEvent;         // guess
    CThreadEvent m_ReadEvent;          // guess
    uint32_t m_nWriterThreadId;        // compared with GetCurrentThreadId()
    int m_nWriteDepth;                 // recursion count of the owning writer
};
static_assert(sizeof(CThreadRWLock_FastRead) == 0x40, "CThreadRWLock_FastRead size");

static CThreadRWLock_FastRead s_QueryCacheLock(true); // guess: name
