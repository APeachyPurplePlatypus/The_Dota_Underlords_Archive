// client.dll: scalar deleting destructors of the Steam CCallbackImpl<sizeof_P> instances: the destructor unregisters the callback
// when it was registered, then the object (vptr, flags, callback id: 0x10 bytes) is deleted.
// src: RTTI CCallbackImpl, imp:steam_api64.dll!SteamAPI_UnregisterCallback
#include <stddef.h>
#include <stdint.h>
void operator delete(void*, size_t);
extern "C" __declspec(dllimport) void __cdecl SteamAPI_UnregisterCallback(class CCallbackBase* pCallback);
enum { k_ECallbackFlagsRegistered = 0x01, k_ECallbackFlagsGameServer = 0x02 };
class CCallbackBase {
public:
    CCallbackBase() { m_nCallbackFlags = 0; m_iCallback = 0; }
    virtual void Run(void* pvParam) = 0;
    virtual void Run(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall) = 0;
    virtual int GetCallbackSizeBytes() = 0;
    uint8_t m_nCallbackFlags;
    int m_iCallback;
};
template <int sizeof_P>
class CCallbackImpl : protected CCallbackBase {
public:
    virtual ~CCallbackImpl() {
        if (m_nCallbackFlags & k_ECallbackFlagsRegistered)
            SteamAPI_UnregisterCallback(this);
    }
protected:
    virtual void Run(void*) {}
    virtual void Run(void*, bool, uint64_t) {}
    virtual int GetCallbackSizeBytes() { return sizeof_P; }
};
template class CCallbackImpl<1>;
template class CCallbackImpl<16>;
template class CCallbackImpl<24>;
template class CCallbackImpl<32>;
template class CCallbackImpl<40>;
template class CCallbackImpl<48>;
template class CCallbackImpl<56>;
