// src: RTTI (.?AVIGameSystem@@ base vtable at client.dll:0xd08e00, build 552)
// src: guess - concrete IGameSystem subclass holding 3 strong resource handles
// client.dll:0x6e1cf0 (363 B) CGameSystemStrongHandles3::`scalar deleting destructor'

#include <stddef.h>
#include <stdint.h>

#include "source2/resource_strong_handle.h"

class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class CGameSystemStrongHandles3 : public IGameSystem {
public:
    virtual ~CGameSystemStrongHandles3() = default;

    uint64_t m_nField08;                                    // +0x08
    uint64_t m_nField10;                                    // +0x10
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hRes0;   // +0x18
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hRes1;   // +0x20
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hRes2;   // +0x28
    uint64_t m_nField30;                                    // +0x30
};
static_assert(sizeof(CGameSystemStrongHandles3) == 0x38, "CGameSystemStrongHandles3 size");

extern void RegisterGameSystem(IGameSystem* pSys);

void InitGameSystemStrongHandles3() {
    RegisterGameSystem(new CGameSystemStrongHandles3());
}
