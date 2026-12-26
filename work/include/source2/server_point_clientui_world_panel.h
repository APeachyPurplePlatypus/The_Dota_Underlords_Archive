#pragma once
// src: RTTI (.?AVCPointClientUIWorldPanel@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPointClientUIWorldPanel 0x840 [23 fields], base CBaseClientUIEntity 0x7e8 [14 fields]);
//      imp (tier0.dll!g_pMemAlloc);
//      reads server_entities.h read-only.
// Standalone Source 2 server CPointClientUIWorldPanel header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "networkvar.h"

struct CWorldPanelMemory {
    ~CWorldPanelMemory() {
        Purge();
    }
    void Purge() {
        if ((m_nGrowSize & 0xC0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c
};
static_assert(sizeof(CWorldPanelMemory) == 0x10, "CWorldPanelMemory size");

struct CWorldPanelCSSVector {
    ~CWorldPanelCSSVector() {
        m_Size = 0;
        m_Memory.Purge();
    }

    int32_t m_Size;             // +0x00
    uint32_t m_nReserved04;     // +0x04
    CWorldPanelMemory m_Memory; // +0x08..+0x18
};
static_assert(sizeof(CWorldPanelCSSVector) == 0x18, "CWorldPanelCSSVector size");

struct datamap_t;

// ---- CBaseClientUIEntity (schema server.dll.json: sizeof 0x7e8, 14 fields, base CBaseModelEntity 0x638) ----
class CBaseClientUIEntity : public CBaseModelEntity {
public:
    typedef CBaseClientUIEntity ThisClass;

    void Enable();  // virtual slot 216, src: server.dll:0x09e950; guess: name (sets the schema member m_bEnabled)
    void Disable(); // virtual slot 217, src: server.dll:0x09e990; guess: name

    CNetworkVar(bool, m_bEnabled);     // +0x638
    CUtlSymbolLarge m_DialogXMLName;   // +0x640
    CUtlSymbolLarge m_PanelClassName;  // +0x648
    CUtlSymbolLarge m_PanelID;         // +0x650
    CEntityOutput m_CustomOutput0;     // +0x658
    CEntityOutput m_CustomOutput1;     // +0x680
    CEntityOutput m_CustomOutput2;     // +0x6a8
    CEntityOutput m_CustomOutput3;     // +0x6d0
    CEntityOutput m_CustomOutput4;     // +0x6f8
    CEntityOutput m_CustomOutput5;     // +0x720
    CEntityOutput m_CustomOutput6;     // +0x748
    CEntityOutput m_CustomOutput7;     // +0x770
    CEntityOutput m_CustomOutput8;     // +0x798
    CEntityOutput m_CustomOutput9;     // +0x7c0
};
static_assert(offsetof(CBaseClientUIEntity, m_bEnabled) == 0x638, "CBaseClientUIEntity::m_bEnabled");
static_assert(offsetof(CBaseClientUIEntity, m_CustomOutput0) == 0x658, "CBaseClientUIEntity::m_CustomOutput0");
static_assert(sizeof(CBaseClientUIEntity) == 0x7e8, "CBaseClientUIEntity size");

// ---- CPointClientUIWorldPanel (schema server.dll.json: sizeof 0x840, 23 fields, base CBaseClientUIEntity 0x7e8) ----
class CPointClientUIWorldPanel : public CBaseClientUIEntity {
public:
    typedef CPointClientUIWorldPanel ThisClass;
    static datamap_t m_DataMap; // src: server.dll:0x1139580 (the map the recorded data description of CPointClientUIWorldPanel fills; named by its entity class info)
    CPointClientUIWorldPanel(); // server.dll:0x9e450 (schema class ops 0x9f2d0)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // guess: name (inlined into op 0 of the class ops)
    ~CPointClientUIWorldPanel() override; // server.dll:0x09e740 (scalar deleting dtor, 192 B)
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x09e800 (also of CPointClientUIWorldTextPanel and CPointHintUi)

    // src: str "IsGrabbable" / "IgnoreUserInput" / "AcceptUserInput" / "AddCSSClasses" / "RemoveCSSClasses"
    //      (script bindings in the class description builder server.dll:0x09f420)
    bool IsGrabbable();                             // server.dll:0x09d700
    void IgnoreUserInput();                         // server.dll:0x09ebe0
    void AcceptUserInput();                         // server.dll:0x09ec20
    void AddCSSClasses(const char* pszClasses);     // server.dll:0x09ed80
    void RemoveCSSClasses(const char* pszClasses);  // server.dll:0x09f0c0

    CNetworkVar(bool, m_bIgnoreInput);          // +0x7e8
    bool m_bLit;                                // +0x7e9
    bool m_bFollowPlayerAcrossTeleport;         // +0x7ea
    float m_flWidth;                            // +0x7ec
    float m_flHeight;                           // +0x7f0
    float m_flDPI;                              // +0x7f4
    float m_flInteractDistance;                 // +0x7f8
    float m_flDepthOffset;                      // +0x7fc
    uint32_t m_unOwnerContext;                  // +0x800
    uint32_t m_unHorizontalAlign;               // +0x804
    uint32_t m_unVerticalAlign;                 // +0x808
    uint32_t m_unOrientation;                   // +0x80c
    bool m_bAllowInteractionFromAllSceneWorlds; // +0x810
    CWorldPanelCSSVector m_vecCSSClasses; // +0x818..+0x830
    bool m_bOpaque;                       // +0x830
    bool m_bNoDepth;                      // +0x831
    bool m_bRenderBackface;               // +0x832
    bool m_bUseOffScreenIndicator;        // +0x833
    bool m_bExcludeFromSaveGames;         // +0x834
    bool m_bGrabbable;                    // +0x835
    bool m_bOnlyRenderToTexture;          // +0x836
    bool m_bDisableMipGen;                // +0x837
    int32_t m_nExplicitImageLayout;       // +0x838
    uint32_t m_nReserved83c;              // +0x83c
};
static_assert(offsetof(CPointClientUIWorldPanel, m_bIgnoreInput) == 0x7e8, "WorldPanel::m_bIgnoreInput");
static_assert(offsetof(CPointClientUIWorldPanel, m_vecCSSClasses) == 0x818, "WorldPanel::m_vecCSSClasses");
static_assert(offsetof(CPointClientUIWorldPanel, m_bExcludeFromSaveGames) == 0x834, "WorldPanel::m_bExcludeFromSaveGames");
static_assert(sizeof(CPointClientUIWorldPanel) == 0x840, "CPointClientUIWorldPanel size");
