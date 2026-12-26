// src: RTTI (.?AVCPlayerResource@@); str "CPlayerResource", "ResourceThink", and member names in server.dll .data (0x11c4080..0x11c4490)
// server.dll 0x07c240 (253 B): DataMapInit<CPlayerResource> (BEGIN_DATADESC for CPlayerResource, base CBaseEntity).
// Canonical recipe (game area): --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "source2/server_player_resource.h"

struct inputdata_t;
class ISaveRestoreOps;

typedef void (CBaseEntity::*inputfunc_t)(inputdata_t& data);

struct typedescription_t {
    fieldtype_t fieldType;               // +0x00
    const char* fieldName;               // +0x08
    int32_t fieldOffset;                 // +0x10
    uint16_t fieldSize;                  // +0x14
    int32_t flags;                       // +0x18
    const char* externalName;            // +0x20
    ISaveRestoreOps* pSaveRestoreOps;    // +0x28
    inputfunc_t inputFunc;               // +0x30
    datamap_t* td;                       // +0x38
    int32_t fieldSizeInBytes;            // +0x40
    float fieldTolerance;                // +0x44
    typedescription_t* override_field;   // +0x48
    uint16_t override_count;             // +0x50
    void* pReserved58;                   // +0x58
    void* pReserved60;                   // +0x60
};
static_assert(sizeof(typedescription_t) == 0x68, "typedescription_t size");

extern const char* ConcatDataDescFuncName(const char* pClassName, const char* pFuncName); // guess: server.dll 0xbff0e0
extern datamap_t g_BaseEntityDataMap;     // server.dll 0x118d388 (CBaseEntity::m_DataMap)
datamap_t g_PlayerResourceDataMap = { nullptr, 0, 0, "CPlayerResource", nullptr, 0, 0, nullptr, nullptr }; // server.dll 0x11cc190 (CPlayerResource::m_DataMap)

template <typename T> void DataMapInit(T*);

template <> void DataMapInit<CPlayerResource>(CPlayerResource*) {
    g_PlayerResourceDataMap.baseMap = &g_BaseEntityDataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { FIELD_VOID, "m_iPing", static_cast<int32_t>(offsetof(CPlayerResource, m_iPing)), 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { FIELD_VOID, "m_iScore", static_cast<int32_t>(offsetof(CPlayerResource, m_iScore)), 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { FIELD_VOID, "m_iDeaths", static_cast<int32_t>(offsetof(CPlayerResource, m_iDeaths)), 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { FIELD_VOID, "m_bConnected", static_cast<int32_t>(offsetof(CPlayerResource, m_bConnected)), 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { FIELD_VOID, "m_iTeam", static_cast<int32_t>(offsetof(CPlayerResource, m_iTeam)), 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { FIELD_VOID, "m_bAlive", static_cast<int32_t>(offsetof(CPlayerResource, m_bAlive)), 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { FIELD_VOID, "m_iHealth", static_cast<int32_t>(offsetof(CPlayerResource, m_iHealth)), 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { FIELD_VOID, "m_nUpdateCounter", static_cast<int32_t>(offsetof(CPlayerResource, m_nUpdateCounter)), 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { FIELD_VOID, ConcatDataDescFuncName("CPlayerResource", "ResourceThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(&CPlayerResource::ResourceThink), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    g_PlayerResourceDataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    g_PlayerResourceDataMap.dataDesc = &dataDesc[1];
}
