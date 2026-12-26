// src: RTTI (.?AVCSoundOpvarSetEntity@@ in server.dll, vtable 0xf7e7b0 slot 7);
//      schema (work/schemas/server.dll.json: CSoundOpvarSetEntity 0x488, m_nGUID +0x440 [8B], m_bSetOnSpawn +0x478);
//      str ("invalid" at server.dll:0xc92a98);
//      reuses work/include/source2/server_entity_input_ops.h read-only (AllocPooledString 0xb299e0, SoundEventGuid_t, CBaseHandle).
// Reconstructed Source 2 server CSoundOpvarSetEntity::Spawn (server.dll:0x94cbe0, 99 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <float.h>
#include "source2/server_entity_input_ops.h"

struct CSoundOpvarEventGuid {
    SoundEventGuid_t m_nGuid; // +0x00 (4 B sound event guid)
    CBaseHandle m_hEntity;    // +0x04 (4 B entity handle, INVALID_EHANDLE_INDEX = -1)

    void Invalidate() {
        m_nGuid = SoundEventGuid_t{0};
        m_hEntity = CBaseHandle();
    }
};
static_assert(sizeof(CSoundOpvarEventGuid) == 0x08, "CSoundOpvarEventGuid size");

class CSoundOpvarSetEntity : public CBaseEntity {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // server.dll:0x94cbe0
    void SetOpvar();                                         // server.dll:0x94ce00

    CSoundOpvarEventGuid m_nGUID;       // +0x440 (schema, 8 B)
    CUtlSymbolLarge m_iszStackName;     // +0x448 (schema)
    CUtlSymbolLarge m_iszOperatorName;  // +0x450 (schema)
    CUtlSymbolLarge m_iszOpvarName;     // +0x458 (schema)
    int32_t m_nOpvarType;               // +0x460 (schema)
    int32_t m_nOpvarIndex;              // +0x464 (schema)
    float m_flOpvarValue;               // +0x468 (schema)
    CUtlSymbolLarge m_OpvarValueString; // +0x470 (schema)
    bool m_bSetOnSpawn;                 // +0x478 (schema)
    float m_flLastOpvarValue;           // +0x47c
    CUtlSymbolLarge m_iszLastOpvar;     // +0x480
};
static_assert(offsetof(CSoundOpvarSetEntity, m_nGUID) == 0x440, "CSoundOpvarSetEntity::m_nGUID");
static_assert(offsetof(CSoundOpvarSetEntity, m_bSetOnSpawn) == 0x478, "CSoundOpvarSetEntity::m_bSetOnSpawn");
static_assert(offsetof(CSoundOpvarSetEntity, m_flLastOpvarValue) == 0x47c, "CSoundOpvarSetEntity::m_flLastOpvarValue");
static_assert(offsetof(CSoundOpvarSetEntity, m_iszLastOpvar) == 0x480, "CSoundOpvarSetEntity::m_iszLastOpvar");
static_assert(sizeof(CSoundOpvarSetEntity) == 0x488, "CSoundOpvarSetEntity size");

// server.dll:0x94cbe0 (99 B, vtable slot 7)
void CSoundOpvarSetEntity::Spawn(const CEntityKeyValues* pKeyValues) {
    CBaseEntity::Spawn(pKeyValues);
    m_nGUID.Invalidate();
    m_flLastOpvarValue = FLT_MAX;
    m_iszLastOpvar = AllocPooledString("invalid");
    if (m_bSetOnSpawn) {
        SetOpvar();
    }
}
