// src: disasm client.dll:0x93f590 (62 B) - neighbor of 0x93f570 event forwarders; calls slot 6 (+0x30) on arg3 if non-null and forwards to 0x93f760
// src: guess - OnSelectTargetObject forwards target name/handle to helper 0x93f760 (client.dll:0x93f590)
#include <stdint.h>

class ITargetQuery {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual const char* GetTargetKey(); // slot 6 (+0x30)
};

extern void DispatchTargetSelection(void* pSelf, const char* pszKey); // src: client.dll:0x93f760

bool OnSelectTargetObject(void* pSelf, void* pUnused, ITargetQuery* pTarget) {
    DispatchTargetSelection(pSelf, pTarget ? pTarget->GetTargetKey() : nullptr);
    return true;
}
