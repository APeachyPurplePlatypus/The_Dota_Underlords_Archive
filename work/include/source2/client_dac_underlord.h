#pragma once
// src: RTTI (.?AVC_DAC_Underlord@@, .?AVC_BaseFlex@@ in client.dll)
//      schema (work/schemas/client.dll.json C_DAC_Underlord, sizeof 2776, 11 fields)
// Canonical Source 2 C_DAC_Underlord header (reads client_entities.h, client_dac_worldparticles.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class ISchemaSystemTypeScope;
#include "client_dac_worldparticles.h"
#include "dac_shareddefs.h" // UnderlordID_t
#include "tier1/utlstring.h"

extern bool EntityKeyValueToUInt(const CEntityKeyValues::KeyValueInfo_t*, uint32_t*); // 0x884b0

class IUnderlordSceneEntity {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094();
    virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();
    virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149();
    virtual void v150(); virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154();
    virtual void v155(); virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163(); virtual void v164();
    virtual void v165(); virtual void v166(); virtual void v167(); virtual void v168(); virtual void v169();
    virtual void v170(); virtual void v171(); virtual void v172(); virtual void v173(); virtual void v174();
    virtual void v175(); virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179();
    virtual void v180(); virtual void v181(); virtual void v182(); virtual void v183(); virtual void v184();
    virtual void v185(); virtual void v186(); virtual void v187(); virtual void v188(); virtual void v189();
    virtual void v190(); virtual void v191(); virtual void v192(); virtual void v193(); virtual void v194();
    virtual void v195(); virtual void v196(); virtual void v197(); virtual void v198(); virtual void v199();
    virtual void v200(); virtual void v201(); virtual void v202(); virtual void v203(); virtual void v204();
    virtual void StopScene(); // slot 205 (+0x668)
};

struct CUnderlordEntityList {
    void* m_pReserved00;            // +0x00
    CEntityIdentity* m_pChunks[64]; // +0x08

    CEntityIdentity* GetIdentity(uint32_t nIdx) const {
        CEntityIdentity* pChunk = m_pChunks[nIdx >> 9];
        if (!pChunk) {
            return nullptr;
        }
        return &pChunk[nIdx & 0x1FFu];
    }
};

struct CUnderlordModelRef {
    void* m_pModel; // +0x00
};

struct CUnderlordSkeletonModelView {
    uint8_t m_Opaque00[0x210];     // +0x000..+0x210 // RULE-EXCEPTION: filler-member, opaque CSkeletonInstance prefix before m_hModel (+0x210)
    CUnderlordModelRef* m_pModelRef; // +0x210
};
static_assert(offsetof(CUnderlordSkeletonModelView, m_pModelRef) == 0x210, "CUnderlordSkeletonModelView::m_pModelRef");

struct CUnderlordAnimModHandle {
    int32_t m_nValue;
    CUnderlordAnimModHandle() : m_nValue(0) {}
    CUnderlordAnimModHandle(const CUnderlordAnimModHandle& other) : m_nValue(other.m_nValue) {}
};
static_assert(sizeof(CUnderlordAnimModHandle) == 4, "CUnderlordAnimModHandle size");

class IUnderlordAnimController {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual void SetPlaybackRate(float flRate); // src: guess - client.dll:0x22d1ab, slot 22 (+0xb0)
    virtual void ResetSequence(int32_t hSeq, int32_t nFlags); // slot 23 (+0xb8)
    virtual CUnderlordAnimModHandle GetModifiers();           // slot 24 (+0xc0)

    CUnderlordSkeletonModelView* m_pSkeleton; // +0x008
    uint8_t m_Opaque10[0x115];                // +0x010..+0x125 // RULE-EXCEPTION: filler-member, opaque CBaseAnimController state before dirty flag (+0x125)
    bool m_bDirty;                            // +0x125
};
static_assert(offsetof(IUnderlordAnimController, m_pSkeleton) == 0x08, "IUnderlordAnimController::m_pSkeleton");
static_assert(offsetof(IUnderlordAnimController, m_bDirty) == 0x125, "IUnderlordAnimController::m_bDirty");

struct CUnderlordSkeletonInstance {
    uint8_t m_Opaque00[0x3c0];                    // +0x000..+0x3c0 // RULE-EXCEPTION: filler-member, opaque CSkeletonInstance before anim controller (+0x3c0)
    IUnderlordAnimController* m_pAnimController;  // +0x3c0
};
static_assert(offsetof(CUnderlordSkeletonInstance, m_pAnimController) == 0x3c0, "CUnderlordSkeletonInstance::m_pAnimController");

class IUnderlordSceneNode {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual CUnderlordSkeletonInstance* GetSkeletonConst(); // slot 8 (+0x40)
    virtual CUnderlordSkeletonInstance* GetSkeleton();      // slot 9 (+0x48)
};

extern CUnderlordEntityList* g_pUnderlordEntityList;     // src: client.dll:0x1131258

struct CUnderlordHSeq {
    int32_t m_iValue;
    explicit CUnderlordHSeq(int32_t v = -1) : m_iValue(v) {}
    CUnderlordHSeq(const CUnderlordHSeq& other) : m_iValue(other.m_iValue) {}
};
static_assert(sizeof(CUnderlordHSeq) == 4, "CUnderlordHSeq size");

extern CUnderlordHSeq Underlord_SelectWeightedSequence(void* pModel, int32_t nActivity, int32_t nMods); // src: client.dll:0xaf13b0

// src: guess - looks up the model's expression file at client.dll:0x263af0.
extern void* FindUnderlordExpressionFile(C_BaseFlex* pFlex, const char* pszName);

class C_DAC_Underlord : public C_BaseFlex {
public:
    C_DAC_Underlord(); // src: client.dll:0x62f360 (out of line; called by ops 2 and 4 of the schema class ops)
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    uint32_t m_unTeamID;                    // +0x0a58 (2648)
    int32_t m_nLastForcedUnderlordSlotNum;  // +0x0a5c (2652)
    UnderlordID_t m_unForcedUnderlord;      // +0x0a60 one-byte id (0x62fa12, 0x62f74d)
    uint8_t m_nUnkA61;                      // +0x0a61 not in the schema; one byte (0x62f6c8, 0x62f9c8)
    UnderlordID_t m_unUnderlord;            // +0x0a62
    int32_t m_nIdleActivity;                // +0x0a64 (2660)
    int32_t m_hIdleSequence;                // +0x0a68 (2664)
    CBaseHandle m_hScene;                   // +0x0a6c (2668)
    CUtlString m_sQueuedScene;              // +0x0a70 (2672), assigned with CUtlString::operator= (client.dll:0x67ca24)
    CDacWpParticleLink m_pAmbientEffect;    // +0x0a78 (2680)
    uint8_t m_pCosmeticParticleEffect[0x38];// +0x0a98..+0x0ad0 (2712, schema span)
    bool m_bOutfitUpdateQueued;             // +0x0ad0 (2768)
    uint8_t m_nAlignAD1[7];                 // +0x0ad1..+0x0ad8

    void SpawnFromKeyValues(CEntityKeyValues* pKV) override; // slot 7, client.dll:0x62f5c0
    void UpdateUnderlordVisuals(); // src: client.dll:0x62f9b0
    void CleanupParticles();       // src: client.dll:0x6307e0
    void ProcessQueuedScene();     // src: client.dll:0x631130
    void StopScene();              // src: client.dll:0x631070; guess: name

    void UpdateOnRemove();         // src: client.dll:0x62f890
    void ClientThink();            // src: client.dll:0x62f990
    void InitPhonemeStrings() override; // src: client.dll:0x630db0
    void ResetIdleSequence();      // src: client.dll:0x630ee0
};
static_assert(offsetof(C_DAC_Underlord, m_unTeamID) == 0xa58, "C_DAC_Underlord::m_unTeamID");
static_assert(offsetof(C_DAC_Underlord, m_unUnderlord) == 0xa62, "C_DAC_Underlord::m_unUnderlord");
static_assert(offsetof(C_DAC_Underlord, m_nIdleActivity) == 0xa64, "C_DAC_Underlord::m_nIdleActivity");
static_assert(offsetof(C_DAC_Underlord, m_hScene) == 0xa6c, "C_DAC_Underlord::m_hScene");
static_assert(offsetof(C_DAC_Underlord, m_pAmbientEffect) == 0xa78, "C_DAC_Underlord::m_pAmbientEffect");
static_assert(offsetof(C_DAC_Underlord, m_bOutfitUpdateQueued) == 0xad0, "C_DAC_Underlord::m_bOutfitUpdateQueued");
static_assert(sizeof(C_DAC_Underlord) == 2776, "C_DAC_Underlord size");

struct UnderlordPortraitDefinition;
struct PortraitActivity {
    uint64_t m_ulField00; // +0x00..+0x10 unknown prefix
    uint64_t m_ulField08;
    const char* m_pszActivity; // +0x10, client.dll:0x22d094
};

// src: guess - client.dll:0x630ad0, portrait definition for the selected underlord
extern UnderlordPortraitDefinition* FindUnderlordPortrait(UnderlordID_t id, uint8_t nVariant, int nSlot);
// src: guess - client.dll:0x1ff6b0, animation override for this portrait
extern PortraitActivity* FindPortraitActivity(UnderlordPortraitDefinition* pDefinition);
