// CUtlVector<T>::InsertMultipleBefore for Source 2 save/restore vector element types.
// src: SaveRestoreLevelHeader_t: CEntity2SaveRestore::OpenSaveFileAndExtractLevels (server.dll:0x72e49e -> 0x72ea6e -> 0x778640;
//      client.dll:0x72fb50); shrinks 3 CUtlString members at +0x30..+0x40 and copies 0x30 B matrix3x4_t + 3 CUtlStrings + 2 bools.
//      entitytable_t: BEGIN_DATADESC(entitytable_t) (server.dll:0x7324a0) and CEntitySaveRestoreBlockHandler ("ETABLE",
//      server.dll:0x733250 -> 0xa57530 -> 0xa586b0; client.dll:0x94bc40); embeds CEntityKeyValues (entity_common.h) at +0x48.
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/mathlib_types.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

extern void SetIdentityMatrix(matrix3x4_t& mat); // src: public/mathlib/mathlib.h; server.dll:0xb8e9b0, client.dll:0xb57de0

// guess: struct and member names; layout and ctor/dtor/copy proven by server.dll:0x72ea6e..0x72eb5d and 0x778640.
struct SaveRestoreLevelHeader_t {
    SaveRestoreLevelHeader_t()
        : m_bActive(false)
        , m_bLandmark(false) {
        SetIdentityMatrix(m_matTransform);
    }

    matrix3x4_t m_matTransform; // +0x00
    CUtlString m_sLevelName;    // +0x30
    CUtlString m_sMapName;      // +0x38
    CUtlString m_sLandmarkName; // +0x40
    bool m_bActive;             // +0x48
    bool m_bLandmark;           // +0x49
};
static_assert(sizeof(SaveRestoreLevelHeader_t) == 0x50, "SaveRestoreLevelHeader_t size");

// src: BEGIN_DATADESC(entitytable_t) at server.dll:0x7324a0 (all 13 field names and offsets verified).
struct entitytable_t {
    entitytable_t()
        : edictindex(-1)
        , saveentityindex(-1)
        , restoreentityindex(-1)
        , hEnt(0xffffffffu)
        , classname(nullptr)
        , globalname(nullptr)
        , entityname(nullptr) {
    }

    int32_t id;                            // +0x00
    int32_t edictindex;                    // +0x04
    int32_t saveentityindex;               // +0x08
    int32_t restoreentityindex;            // +0x0c
    uint32_t hEnt;                         // +0x10
    int32_t location;                      // +0x14
    int32_t size;                          // +0x18
    int32_t flags;                         // +0x1c
    const char* classname;                 // +0x20
    const char* globalname;                // +0x28
    const char* entityname;                // +0x30
    Vector landmarkModelSpace;             // +0x38
    CEntityKeyValues m_PrecacheEntityKeys; // +0x48
};
static_assert(offsetof(entitytable_t, m_PrecacheEntityKeys) == 0x48, "entitytable_t::m_PrecacheEntityKeys offset");
static_assert(sizeof(entitytable_t) == 0xb8, "entitytable_t size");

// src: server.dll:0x778640 (383 B, 3 chunks), client.dll:0x72fb50 (383 B, 3 chunks)
template int CUtlVector<SaveRestoreLevelHeader_t>::InsertMultipleBefore(int, int);

// src: server.dll:0xa586b0 (391 B, 3 chunks), client.dll:0x94bc40 (391 B, 3 chunks)
template int CUtlVector<entitytable_t>::InsertMultipleBefore(int, int);
