#pragma once
// src: RTTI (.?AVCHeroModelChangeModifier@@, .?AVCIconModifier@@ in client.dll);
//      disasm client.dll:0x8d97c0 (37 B, str "skin"), client.dll:0x8d9fe0 (37 B, str "force_display")
//      (Track B legacy src=None rebinds);
//      reads frozen source2/gameeventmanager.h read-only.
// Canonical Source 2 economy asset modifier subclasses header (client.dll).

#include <stddef.h>
#include <stdint.h>

#include "source2/gameeventmanager.h"

class CEconAssetModifierBase {
public:
    virtual ~CEconAssetModifierBase() {}

    uint64_t m_nModifierType;  // +0x08
    const char* m_pszAsset;    // +0x10
    const char* m_pszModifier; // +0x18
    KeyValues* m_pKeyValues;   // +0x20
    uint64_t m_nFlags;         // +0x28
};
static_assert(offsetof(CEconAssetModifierBase, m_pKeyValues) == 0x20, "m_pKeyValues");
static_assert(sizeof(CEconAssetModifierBase) == 0x30, "CEconAssetModifierBase size");

class CHeroModelChangeModifier : public CEconAssetModifierBase {
public:
    int32_t m_nSkin; // +0x30

    void ParseKeyValues(); // src: client.dll:0x8d97c0 (37 B)
};
static_assert(offsetof(CHeroModelChangeModifier, m_nSkin) == 0x30, "CHeroModelChangeModifier::m_nSkin");

class CIconModifier : public CEconAssetModifierBase {
public:
    int32_t m_bForceDisplay; // +0x30

    void ParseKeyValues(); // src: client.dll:0x8d9fe0 (37 B)
};
static_assert(offsetof(CIconModifier, m_bForceDisplay) == 0x30, "CIconModifier::m_bForceDisplay");
