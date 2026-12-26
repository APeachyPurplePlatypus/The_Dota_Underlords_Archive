#pragma once
// src: RTTI (.?AVC_PointClientUIHUD@@, .?AVC_BaseClientUIEntity@@, .?AVC_BaseModelEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json C_BaseClientUIEntity sizeof 1824, C_PointClientUIHUD sizeof 2272)
//      imp tier0.dll!g_pMemAlloc
// Canonical Source 2 C_PointClientUIHUD header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "panorama_panel2d.h"

class ISchemaSystemTypeScope;

struct CClientUIHudThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};

extern CClientUIHudThinkList g_ClientUIHudThinkList; // src: client.dll:0x10bda30

extern void ClientUIHud_BaseOnPostDataChanged(C_BaseModelEntity* pEnt, int32_t nUpdateType); // src: client.dll:0x5ff350
extern void ClientUIHud_BaseOnDataChanged(C_BaseEntity* pEnt, int32_t nUpdateType); // src: client.dll:0x7ca2b0
extern void ClientUIEntity_EntityInstanceSpawn(CEntityInstance* pEnt, CEntityKeyValues* pKV); // src: client.dll:0xa69540
extern void ClientUIHud_ClientThinkThunk();                                         // src: client.dll:0x08fbfc

struct CClientUIHudPanelState {
    uint8_t m_Opaque00[0x130]; // +0x00..+0x130 // RULE-EXCEPTION: filler-member, opaque HUD panel state member destroyed by 0x077a80

    ~CClientUIHudPanelState(); // src: client.dll:0x077a80
};
static_assert(sizeof(CClientUIHudPanelState) == 0x130, "CClientUIHudPanelState size");

struct CClientUIHudLayoutState {
    uint8_t m_Opaque00[0x38]; // +0x00..+0x38 // RULE-EXCEPTION: filler-member, opaque HUD layout state member destroyed by 0x087910

    ~CClientUIHudLayoutState(); // src: client.dll:0x087910
};
static_assert(sizeof(CClientUIHudLayoutState) == 0x38, "CClientUIHudLayoutState size");

struct CClientUIHudCSSClassMem {
    void* m_pMemory;        // +0x00
    int32_t m_nAllocCount;  // +0x08
    int32_t m_nGrowSize;    // +0x0c

    void Purge() {
        if (m_nGrowSize >= 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }

    ~CClientUIHudCSSClassMem() {
        Purge();
    }
};
static_assert(sizeof(CClientUIHudCSSClassMem) == 0x10, "CClientUIHudCSSClassMem size");

struct CClientUIHudCSSClassVec {
    int32_t m_Size;                  // +0x00
    uint32_t m_nAlign04;             // +0x04
    CClientUIHudCSSClassMem m_Mem;   // +0x08

    ~CClientUIHudCSSClassVec() {
        m_Size = 0;
        m_Mem.Purge();
    }
};
static_assert(sizeof(CClientUIHudCSSClassVec) == 0x18, "CClientUIHudCSSClassVec size");

class IClientUIEntityGlowManager {
public:
    virtual void v00(); virtual void v01();
    virtual void UnregisterGlowObject(uint32_t hEntity); // slot 2 (+0x10)
};
extern IClientUIEntityGlowManager* g_pClientUIEntityGlowManager;       // src: client.dll:0x10ab850
extern void ClientUIEntity_BaseUpdateOnRemove(C_BaseEntity* pEnt);     // src: client.dll:0x7c56c0

class C_BaseClientUIEntity : public C_BaseModelEntity {
public:
    ~C_BaseClientUIEntity() override; // src: client.dll:0x0746d0

    uint8_t m_Opaque6E8[8];     // +0x06e8..+0x06f0 // RULE-EXCEPTION: filler-member, opaque C_BaseClientUIEntity prefix before m_bEnabled (+0x6f0)
    bool m_bEnabled;            // +0x06f0 (1776)
    uint8_t m_nAlign6F1[7];     // +0x06f1..+0x06f8
    uint64_t m_DialogXMLName;   // +0x06f8 (1784)
    uint64_t m_PanelClassName;  // +0x0700 (1792)
    CUtlSymbolLarge m_PanelID;  // +0x0708 (1800)
    panorama::CPanelPtr<panorama::CPanel2D> m_hPanel; // +0x0710 guess: name; the panel made by client.dll:0x750d0
    CEntityKeyValues* m_pSpawnKeyValues; // +0x0718 guess: name (copy of the key values the entity was spawned with)

    void UpdateOnRemove();               // vtable slot 10: client.dll:0x0747d0
    void CreatePanel(panorama::CPanel2D* pParent); // src: client.dll:0x0750d0 guess: name
    void OnSpawn(CEntityKeyValues* pKV); // vtable slot 7: client.dll:0x074880 (guess: name, as CViewAngleAnimation::OnSpawn)
};
static_assert(offsetof(C_BaseClientUIEntity, m_bEnabled) == 0x6f0, "C_BaseClientUIEntity::m_bEnabled");
static_assert(offsetof(C_BaseClientUIEntity, m_PanelID) == 0x708, "C_BaseClientUIEntity::m_PanelID");
static_assert(offsetof(C_BaseClientUIEntity, m_pSpawnKeyValues) == 0x718, "C_BaseClientUIEntity::m_pSpawnKeyValues");
static_assert(sizeof(C_BaseClientUIEntity) == 1824, "C_BaseClientUIEntity size");

// src: schema (client.dll C_PointClientUIDialog, sizeof 1832); str "CPointClientUIDialog", "OnDialogActivatorChanged"
class C_PointClientUIDialog : public C_BaseClientUIEntity {
public:
    CHandle<C_BaseEntity> m_hActivator; // +0x0720 (1824)
    bool m_bStartEnabled;               // +0x0724 (1828)

    // Shows the dialog to the player who activated it. Registered at client.dll:0x07c650.
    void OnDialogActivatorChanged();    // client.dll:0x07c430
};
static_assert(offsetof(C_PointClientUIDialog, m_hActivator) == 0x720, "C_PointClientUIDialog::m_hActivator");
static_assert(sizeof(C_PointClientUIDialog) == 1832, "C_PointClientUIDialog size");

class C_PointClientUIHUD : public C_BaseClientUIEntity {
public:
    C_PointClientUIHUD(); // src: client.dll:0x7cde0 (out of line; called by ops 2 and 4 of the schema class ops)
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    void* m_pHudSceneObject;                         // +0x0720
    bool m_bCheckCSSClasses;                         // +0x0728 (1832)
    uint8_t m_nAlign729[7];                          // +0x0729..+0x0730
    CClientUIHudPanelState m_HudPanelState;          // +0x0730..+0x0860
    CClientUIHudLayoutState m_HudLayoutState;        // +0x0860..+0x0898
    bool m_bIgnoreInput;                             // +0x0898 (2200)
    uint8_t m_nAlign899[3];                          // +0x0899..+0x089c
    float m_flWidth;                                 // +0x089c (2204)
    float m_flHeight;                                // +0x08a0 (2208)
    float m_flDPI;                                   // +0x08a4 (2212)
    float m_flInteractDistance;                      // +0x08a8 (2216)
    float m_flDepthOffset;                           // +0x08ac (2220)
    uint32_t m_unOwnerContext;                       // +0x08b0 (2224)
    uint32_t m_unHorizontalAlign;                    // +0x08b4 (2228)
    uint32_t m_unVerticalAlign;                      // +0x08b8 (2232)
    uint32_t m_unOrientation;                        // +0x08bc (2236)
    bool m_bAllowInteractionFromAllSceneWorlds;      // +0x08c0 (2240)
    uint8_t m_nAlign8C1[7];                          // +0x08c1..+0x08c8
    CClientUIHudCSSClassVec m_vecCSSClasses;         // +0x08c8 (2248)

    void OnPostDataChanged(int32_t nUpdateType);    // src: client.dll:0x07d150 (slot 9)
    void OnDataChanged(int32_t nUpdateType);         // src: client.dll:0x07d060
};
static_assert(offsetof(C_PointClientUIHUD, m_bCheckCSSClasses) == 0x728, "C_PointClientUIHUD::m_bCheckCSSClasses");
static_assert(offsetof(C_PointClientUIHUD, m_bIgnoreInput) == 0x898, "C_PointClientUIHUD::m_bIgnoreInput");
static_assert(offsetof(C_PointClientUIHUD, m_vecCSSClasses) == 0x8c8, "C_PointClientUIHUD::m_vecCSSClasses");
static_assert(sizeof(C_PointClientUIHUD) == 2272, "C_PointClientUIHUD size");
