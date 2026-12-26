// src: RTTI (.?AVIToolObject@@ base vtable at client.dll:0xd08d80, build 552)
// src: guess - IToolObject subclass releasing sub-object (+0x2a0) and 8 strong handles
// client.dll:0x982a10 (773 B) CToolObjectStrongHandles::~CToolObjectStrongHandles

#include <stddef.h>
#include <stdint.h>

#include "source2/resource_strong_handle.h"

class IToolObject {
public:
    virtual ~IToolObject() {}
};

struct ToolSubObj2A0_t {
    void* m_pPtr;
    void Destroy(); // src: client.dll:0xaf4d00

    ~ToolSubObj2A0_t() {
        if (m_pPtr) {
            Destroy();
        }
    }
};

class __declspec(novtable) CToolObjectStrongHandles : public IToolObject {
public:
    virtual ~CToolObjectStrongHandles();

    uint64_t m_nHeader[(0x198 - 0x08) / 8];                       // +0x008..+0x197
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hArray[2];    // +0x198..+0x1a7
    uint64_t m_nState1A8[(0x1f0 - 0x1a8) / 8];                     // +0x1a8..+0x1ef
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hRes1F0;      // +0x1f0
    uint64_t m_nState1F8[(0x210 - 0x1f8) / 8];                     // +0x1f8..+0x20f
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hRes210;      // +0x210
    uint64_t m_nState218[(0x230 - 0x218) / 8];                     // +0x218..+0x22f
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hRes230;      // +0x230
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hRes238;      // +0x238
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hRes240;      // +0x240
    uint64_t m_nState248[(0x260 - 0x248) / 8];                     // +0x248..+0x25f
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hRes260;      // +0x260
    uint64_t m_nState268[(0x2a0 - 0x268) / 8];                     // +0x268..+0x29f
    ToolSubObj2A0_t m_Sub2A0;                                    // +0x2a0
};
static_assert(offsetof(CToolObjectStrongHandles, m_hArray) == 0x198, "m_hArray");
static_assert(offsetof(CToolObjectStrongHandles, m_hRes1F0) == 0x1f0, "m_hRes1F0");
static_assert(offsetof(CToolObjectStrongHandles, m_hRes210) == 0x210, "m_hRes210");
static_assert(offsetof(CToolObjectStrongHandles, m_hRes230) == 0x230, "m_hRes230");
static_assert(offsetof(CToolObjectStrongHandles, m_hRes238) == 0x238, "m_hRes238");
static_assert(offsetof(CToolObjectStrongHandles, m_hRes240) == 0x240, "m_hRes240");
static_assert(offsetof(CToolObjectStrongHandles, m_hRes260) == 0x260, "m_hRes260");
static_assert(offsetof(CToolObjectStrongHandles, m_Sub2A0) == 0x2a0, "m_Sub2A0");

CToolObjectStrongHandles::~CToolObjectStrongHandles() {
}
