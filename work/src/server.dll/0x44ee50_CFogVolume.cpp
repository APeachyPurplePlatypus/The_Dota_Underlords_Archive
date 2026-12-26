// src: RTTI (.?AVCFogVolume@@ in server.dll:0x44ee50, 324 B)
//      RTTI base (.?AVCBaseModelEntity@@, vtable server.dll:0xedfd78)
//      RTTI member (.?AVCCollisionProperty@@, vtable server.dll:0xf084a0)
//      RTTI member (.?AVCGlowProperty@@, vtable server.dll:0xf2a0c0)
//      server.dll:0x7d01c0 (CBaseEntity::~CBaseEntity), server.dll:0xc03cd0 (memmove)
// Canonical Source 2 CFogVolume scalar deleting dtor (size 0x660).

#include <stddef.h>
#include <stdint.h>

extern "C" void* __cdecl memmove(void* dst, const void* src, size_t n); // src: server.dll:0xc03cd0

class ISceneSystem {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void CloseResourceHandle(void* pBinding) = 0; // +0x88
};
extern ISceneSystem* g_pSceneSystem; // src: server.dll:0x1254468 (SceneSystem_002)

struct CStrongHandleRaw {
    void* m_pBinding;
    ~CStrongHandleRaw() {
        void* p = m_pBinding;
        m_pBinding = nullptr;
        if (p) {
            g_pSceneSystem->CloseResourceHandle(p);
        }
    }
};

template <typename T>
struct CServerUtlVectorLite {
    int32_t m_Size;
    uint32_t m_nAlign04;
    T* m_pMemory;

    int Find(const T& src) const {
        for (int i = 0; i < m_Size; ++i) {
            if (m_pMemory[i] == src) {
                return i;
            }
        }
        return -1;
    }

    void Remove(int elem) {
        int numToMove = m_Size - elem - 1;
        if (numToMove > 0) {
            memmove(&m_pMemory[elem], &m_pMemory[elem + 1], static_cast<size_t>(numToMove) * sizeof(T));
        }
        --m_Size;
    }

    bool FindAndRemove(const T& src) {
        int elem = Find(src);
        if (elem != -1) {
            Remove(elem);
            return true;
        }
        return false;
    }
};

class CCollisionProperty {
public:
    virtual void Placeholder() {}
    uint8_t m_aData[0xa0]; // +0x08..+0xa8 // RULE-EXCEPTION: filler-member, opaque CCollisionProperty fields
    ~CCollisionProperty() {}
};

class CGlowProperty {
public:
    virtual void Placeholder() {}
    uint8_t m_aHead08[0x18];       // +0x08..+0x20 // RULE-EXCEPTION: filler-member, opaque CGlowProperty fields
    CStrongHandleRaw m_hMat20;     // +0x20 (+0x570)
    CStrongHandleRaw m_hMat28;     // +0x28 (+0x578)
    uint8_t m_aMid30[0x11];        // +0x30..+0x41 // RULE-EXCEPTION: filler-member, opaque CGlowProperty fields
    bool m_bFlashing;              // +0x41 (+0x591)
    uint8_t m_aTail42[0xbc];       // +0x42..+0xfe // RULE-EXCEPTION: filler-member, opaque CGlowProperty tail

    ~CGlowProperty() {
        if (m_bFlashing) {
            m_bFlashing = false;
        }
    }
};

class CBaseEntity {
public:
    virtual ~CBaseEntity(); // src: server.dll:0x7d01c0
    uint8_t m_aBase[0x4a0]; // +0x08..+0x4a8 // RULE-EXCEPTION: filler-member, opaque CBaseEntity prefix
};

class CBaseModelEntity : public CBaseEntity {
public:
    CCollisionProperty m_Collision; // +0x4a8
    CGlowProperty m_Glow;           // +0x550

    ~CBaseModelEntity() override {}
};
static_assert(sizeof(CBaseModelEntity) == 0x650, "CBaseModelEntity size");

class CFogVolume : public CBaseModelEntity {
public:
    uint8_t m_aMid650[0x0d]; // +0x650..+0x65d // RULE-EXCEPTION: filler-member, opaque scalar fields
    bool m_bInList;          // +0x65d
    uint8_t m_aTail65e[0x02]; // +0x65e..+0x660 // RULE-EXCEPTION: filler-member, opaque tail pad

    static CServerUtlVectorLite<CFogVolume*> s_FogVolumes; // src: server.dll:0x127a920

    CFogVolume();
    ~CFogVolume() override {
        if (m_bInList) {
            s_FogVolumes.FindAndRemove(this);
            m_bInList = false;
        }
    }
};
static_assert(offsetof(CFogVolume, m_bInList) == 0x65d, "m_bInList");
static_assert(sizeof(CFogVolume) == 0x660, "CFogVolume size");

// Emit scalar deleting dtor (server.dll:0x44ee50, 324 B)
CFogVolume::CFogVolume() {}
