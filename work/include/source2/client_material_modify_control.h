#pragma once
// src: RTTI .?AVC_MaterialModifyControl@@; schema (C_MaterialModifyControl sizeof 0x810, 15 fields); inline constructor in
//      the schema class ops client.dll:0x7fb770 (store order = Source SDK C_MaterialModifyControl constructor).
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

#include "resource_strong_handle.h"

class C_MaterialModifyControl : public C_BaseEntity {
public:
    C_MaterialModifyControl() {
        m_iFrameStart = 0;
        m_iFrameEnd = 0;
        m_bWrap = false;
        m_flFramerate = 0.0f;
        m_bNewAnimCommandsSemaphore = false;
        m_bOldAnimCommandsSemaphore = false;
        m_flFloatLerpStartValue = 0.0f;
        m_flFloatLerpEndValue = 0.0f;
        m_flFloatLerpTransitionTime = 0.0f;
        m_nModifyMode = 0;
        m_hMaterial.m_pBinding = nullptr;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void OnDataChanged(int updateType); // client.dll:0x7fb680, slot 86 (+0x2b0)

    char m_szMaterialName[255];       // +0x04d8
    char m_szMaterialVar[255];        // +0x05d7
    char m_szMaterialVarValue[255];   // +0x06d6
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hMaterial; // +0x07d8 guess: name; the material named by m_szMaterialName
    bool m_bHasNewAnimationCommands;  // +0x07e0
    int32_t m_iFrameStart;            // +0x07e4
    int32_t m_iFrameEnd;              // +0x07e8
    bool m_bWrap;                     // +0x07ec
    float m_flFramerate;              // +0x07f0
    bool m_bNewAnimCommandsSemaphore; // +0x07f4
    bool m_bOldAnimCommandsSemaphore; // +0x07f5
    float m_flFloatLerpStartValue;    // +0x07f8
    float m_flFloatLerpEndValue;      // +0x07fc
    float m_flFloatLerpTransitionTime;// +0x0800
    float m_flAnimationStartTime;     // +0x0804
    int32_t m_nModifyMode;            // +0x0808
};
static_assert(offsetof(C_MaterialModifyControl, m_szMaterialVarValue) == 0x6d6, "C_MaterialModifyControl::m_szMaterialVarValue");
static_assert(offsetof(C_MaterialModifyControl, m_hMaterial) == 0x7d8, "C_MaterialModifyControl::m_hMaterial");
static_assert(offsetof(C_MaterialModifyControl, m_nModifyMode) == 0x808, "C_MaterialModifyControl::m_nModifyMode");
static_assert(sizeof(C_MaterialModifyControl) == 0x810, "C_MaterialModifyControl size");
