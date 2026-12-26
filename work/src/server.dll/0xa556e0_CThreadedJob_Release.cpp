// src: RTTI CThreadedJob
#include <stddef.h>
#include <intrin.h>
void operator delete(void*, size_t);

class CRefCounted {
public:
    virtual ~CRefCounted() {}
    virtual bool OnFinalRelease() { return true; }
    int Release() {
        int nRefs = _InterlockedDecrement(&m_nRefs);
        if (nRefs != 0)
            return nRefs;
        if (OnFinalRelease())
            delete this;
        return 0;
    }
    volatile long m_nRefs;  // volatile: interlocked refcount word, as _InterlockedDecrement takes a volatile long*
};

class CJobBase {
public:
    virtual void Execute() {}
};

class CThreadedJob : public CJobBase, public CRefCounted {
public:
    int Release() { return CRefCounted::Release(); }
};
int Call(CThreadedJob* pJob) { return pJob->Release(); }
