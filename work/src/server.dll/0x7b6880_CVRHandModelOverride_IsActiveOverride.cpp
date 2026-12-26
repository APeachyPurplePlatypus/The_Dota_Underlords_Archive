// src: RTTI (.?AVCVRHandModelOverride@@ in server.dll:0x7b6880, 144 B).
//      Uses frozen work/src/server.dll/include/w174_dac_entity_lookup.h read-only.
#include <stddef.h>
#include <stdint.h>

#include "include/w174_dac_entity_lookup.h"

class CVRHandModelOverride;

class CVRHandOwnerProbe : public CBaseEntity {
public:
    CVRHandModelOverride* CallGetActiveHandOverride() {
        typedef CVRHandModelOverride* (*Fn)(CVRHandOwnerProbe*);
        return (*reinterpret_cast<Fn* const*>(this))[0x898 / 8](this);
    }
};

class CVRHandModelOverride : public CBaseEntity {
public:
    bool IsActiveHandOverride() const; // server.dll:0x7b6880 (144 B)

    uint64_t m_aOverrideFields[(0x7f0 - sizeof(CBaseEntity)) / sizeof(uint64_t)];
    CBaseHandle m_hOverrideOwner; // +0x7f0
};
static_assert(offsetof(CVRHandModelOverride, m_hOverrideOwner) == 0x7f0, "m_hOverrideOwner");

bool CVRHandModelOverride::IsActiveHandOverride() const {
    CBaseEntity* pOwner = GameEntityFromHandle(m_hOverrideOwner);
    if (!pOwner) {
        return false;
    }
    return static_cast<CVRHandOwnerProbe*>(pOwner)->CallGetActiveHandOverride() == this;
}
