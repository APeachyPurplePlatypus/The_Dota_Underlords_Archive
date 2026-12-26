#pragma once
// src: RTTI CMaterialModifyControl; schema (work/schemas/server.dll.json: CMaterialModifyControl 0x768, base CBaseEntity 0x440);
//      datadesc strings at server.dll:0x88f130 ("InputStartAnimSequence", "StartAnimSequence", "InputStartFloatLerp", "StartFloatLerp").
// Own declaration of the whole class; every field after the material strings is a networked variable (networkvar.h).
#define SOURCE2_NO_GLOBAL_NEW
#include <stdlib.h>
#include <string.h>
#include "../../../include/source2/server_entities.h"
#include "networkvar.h"
#include "w165_variant_string.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int nDestLen, const char* pFormat, ...); // src: imp:tier0.dll!V_snprintf
extern "C" __declspec(dllimport) void Warning(const char* pMsgFormat, ...); // src: imp:tier0.dll!Warning
const char* FUN_b155d0(CEntityIdentity* pIdentity); // src: server.dll:0xb155d0 (entity debug name; name unknown)

#define MATERIAL_MODIFY_STRING_SIZE 255

// Networked fixed-size string (Source networkvar.h CNetworkString idiom): GetForModify() notifies the owning
// entity directly (offset, no array index, default path), then hands out the buffer.
#define CNetworkString(name, length)                                                                     \
    class NetworkVar_##name;                                                                              \
    friend class NetworkVar_##name;                                                                       \
    typedef ThisClass MakeANetworkVar_##name;                                                             \
    class NetworkVar_##name {                                                                             \
    public:                                                                                               \
        operator const char*() const { return m_Value; }                                                  \
        const char* Get() const { return m_Value; }                                                       \
        char* GetForModify() {                                                                            \
            NetworkStateChanged();                                                                        \
            return m_Value;                                                                               \
        }                                                                                                 \
                                                                                                          \
    protected:                                                                                            \
        inline void NetworkStateChanged() {                                                               \
            ((MakeANetworkVar_##name*)(((char*)this) - offsetof(MakeANetworkVar_##name, name)))           \
                ->NetworkStateChanged((uint32_t)offsetof(MakeANetworkVar_##name, name), -1, -1);          \
        }                                                                                                 \
                                                                                                          \
    private:                                                                                              \
        char m_Value[length];                                                                             \
    };                                                                                                    \
    NetworkVar_##name name;

enum MaterialModifyMode_t {
    MATERIAL_MODIFY_MODE_NONE = 0,
    MATERIAL_MODIFY_MODE_SETVAR = 1,
    MATERIAL_MODIFY_MODE_ANIM_SEQUENCE = 2,
    MATERIAL_MODIFY_MODE_FLOAT_LERP = 3,
};

class CMaterialModifyControl : public CBaseEntity {
public:
    typedef CMaterialModifyControl ThisClass;

    void InputSetMaterialVar(inputdata_t& inputdata);              // server.dll:0x88f9d0
    void InputSetMaterialVarToCurrentTime(inputdata_t& inputdata); // server.dll:0x88faa0
    void InputStartAnimSequence(inputdata_t& inputdata); // server.dll:0x88fb80
    void InputStartFloatLerp(inputdata_t& inputdata);    // server.dll:0x88fe30

    const char* GetClassname() const {
        const char* pszName = m_pEntity->m_designerName;
        return pszName ? pszName : "";
    }
    const char* GetDebugName() const { return FUN_b155d0(m_pEntity); }

    CNetworkString(m_szMaterialName, MATERIAL_MODIFY_STRING_SIZE);     // +0x440
    CNetworkString(m_szMaterialVar, MATERIAL_MODIFY_STRING_SIZE);      // +0x53f
    CNetworkString(m_szMaterialVarValue, MATERIAL_MODIFY_STRING_SIZE); // +0x63e
    CNetworkVar(int, m_iFrameStart);                        // +0x740
    CNetworkVar(int, m_iFrameEnd);                          // +0x744
    CNetworkVar(bool, m_bWrap);                             // +0x748
    CNetworkVar(float, m_flFramerate);                      // +0x74c
    CNetworkVar(bool, m_bNewAnimCommandsSemaphore);         // +0x750
    CNetworkVar(float, m_flFloatLerpStartValue);            // +0x754
    CNetworkVar(float, m_flFloatLerpEndValue);              // +0x758
    CNetworkVar(float, m_flFloatLerpTransitionTime);        // +0x75c
    CNetworkVar(int, m_nModifyMode);                        // +0x760
};
static_assert(offsetof(CMaterialModifyControl, m_szMaterialVar) == 0x53f, "CMaterialModifyControl::m_szMaterialVar");
static_assert(offsetof(CMaterialModifyControl, m_iFrameStart) == 0x740, "CMaterialModifyControl::m_iFrameStart");
static_assert(offsetof(CMaterialModifyControl, m_flFramerate) == 0x74c, "CMaterialModifyControl::m_flFramerate");
static_assert(offsetof(CMaterialModifyControl, m_bNewAnimCommandsSemaphore) == 0x750, "CMaterialModifyControl::m_bNewAnimCommandsSemaphore");
static_assert(offsetof(CMaterialModifyControl, m_nModifyMode) == 0x760, "CMaterialModifyControl::m_nModifyMode");
static_assert(sizeof(CMaterialModifyControl) == 0x768, "CMaterialModifyControl size");
