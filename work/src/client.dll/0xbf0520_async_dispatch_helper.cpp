// src: guess - forward call with two by-value 12-byte structs and release sync event (client.dll:0xbf0520, 172 B)
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include)
#include <intrin.h>
#include <stdint.h>

class __declspec(dllimport) CThreadMultiWaitEvent {
public:
    void Set();
};

namespace panorama {

struct Vec3Data {
    float x;
    float y;
    float z;
};

struct CAsyncTaskSync {
    virtual void OnComplete() = 0;  // +0x00
    CThreadMultiWaitEvent m_Event;  // +0x08
    char m_ReservedEvent[0x18 - sizeof(CThreadMultiWaitEvent)];
    long m_nRefCount;               // +0x20
};

extern void DispatchRenderOp(
    void* pCtx,
    void* pTarget,
    uint64_t nArg3,
    uint64_t nArg4,
    void* pArg5,
    Vec3Data vArg6,
    Vec3Data vArg7,
    uint32_t nArg8,
    CAsyncTaskSync* pSync);

void DispatchRenderOpAndSignal(
    void* pCtx,
    void* pTarget,
    uint64_t nArg3,
    uint64_t nArg4,
    void* pArg5,
    Vec3Data vArg6,
    Vec3Data vArg7,
    uint32_t nArg8,
    CAsyncTaskSync* pSync) {
    DispatchRenderOp(pCtx, pTarget, nArg3, nArg4, pArg5, vArg6, vArg7, nArg8, pSync);
    if (pSync) {
        if (_InterlockedExchangeAdd(&pSync->m_nRefCount, -1) == 2) {
            pSync->OnComplete();
            _InterlockedDecrement(&pSync->m_nRefCount);
            pSync->m_Event.Set();
        }
    }
}

} // namespace panorama
