// src: RTTI + str (all 22 unbound 2-level concrete entity GetEntityClassInfo() getters across
//                  client.dll [4] + server.dll [18], 314 B each; skips already-bound server.dll:0x0b4ea0);
//      disasm server.dll:0x0b4ea0 (314 B, 53 insns), client.dll:0x0742e0 (314 B).
// Canonical recipe: area=game (14.29.30037, --profile valve, /d2OptimizeMagicStatics-).

#include <stddef.h>
#include <stdint.h>

struct datamap_t;
struct CEntityClass;

namespace EntityClassInfoNested {

struct EntClassInfo_t {
    const char* m_pszDesignerName;    // +0x00
    const char* m_pszClassName;       // +0x08
    const char* m_pszDescription;     // +0x10
    CEntityClass* m_pEntityClass;     // +0x18
    EntClassInfo_t* m_pBaseClassInfo; // +0x20
    datamap_t* m_pDataDescMap;        // +0x28
    datamap_t* m_pPredDescMap;        // +0x30
};
static_assert(offsetof(EntClassInfo_t, m_pEntityClass) == 0x18, "m_pEntityClass offset");
static_assert(offsetof(EntClassInfo_t, m_pBaseClassInfo) == 0x20, "m_pBaseClassInfo offset");
static_assert(sizeof(EntClassInfo_t) == 0x38, "EntClassInfo_t size");

template <EntClassInfo_t* (*pfnParent)()>
struct CEntClassInfoNestedT : EntClassInfo_t {
    CEntClassInfoNestedT(
        const char* pszDesignerName,
        const char* pszClassName,
        datamap_t* pDataMap,
        datamap_t* pPredMap) {
        m_pszDesignerName = pszDesignerName;
        m_pszClassName = pszClassName;
        m_pszDescription = pszClassName;
        m_pEntityClass = nullptr;
        m_pBaseClassInfo = pfnParent();
        m_pDataDescMap = pDataMap;
        m_pPredDescMap = pPredMap;
    }
};

extern EntClassInfo_t* GetRootEntityClassInfo();
extern datamap_t g_DataMapDerived;
extern datamap_t g_PredMapDerived;
extern datamap_t g_DataMapBase;
extern datamap_t g_PredMapBase;

#define DEFINE_NESTED_ENTITY_CLASSINFO(Ident, MapName, ClassName, BaseMap, BaseClass) \
    EntClassInfo_t* GetBaseClassInfo_##Ident() { \
        static CEntClassInfoNestedT<GetRootEntityClassInfo> s_BaseInfo( \
            BaseMap, BaseClass, &g_DataMapBase, &g_PredMapBase); \
        return &s_BaseInfo; \
    } \
    EntClassInfo_t* GetEntityClassInfo_##Ident() { \
        static CEntClassInfoNestedT<GetBaseClassInfo_##Ident> s_ClassInfo( \
            MapName, ClassName, &g_DataMapDerived, &g_PredMapDerived); \
        return &s_ClassInfo; \
    }

// client.dll (4 authentic entity ClassInfo getters)
DEFINE_NESTED_ENTITY_CLASSINFO(C_BaseAnimating, "baseanimating", "C_BaseAnimating", "basemodelentity", "C_BaseModelEntity")                               // client:0x0742e0
DEFINE_NESTED_ENTITY_CLASSINFO(C_Sprite, "env_sprite", "C_Sprite", "basemodelentity", "C_BaseModelEntity")                                                // client:0x29e3a0
DEFINE_NESTED_ENTITY_CLASSINFO(C_BaseFlex, "baseflex", "C_BaseFlex", "baseanimating_overlay", "C_BaseAnimatingOverlay")                                   // client:0x2fbfa0
DEFINE_NESTED_ENTITY_CLASSINFO(C_SoundOpvarSetAABBEntity, "snd_opvar_set_aabb", "C_SoundOpvarSetAABBEntity", "snd_opvar_set_point", "C_SoundOpvarSetPointEntity") // client:0x896fa0

// server.dll (18 authentic entity ClassInfo getters)
DEFINE_NESTED_ENTITY_CLASSINFO(CDAC_Item, "dac_item", "CDAC_Item", "dac_ability", "CDAC_Ability")                                                         // server:0x0b66c0
DEFINE_NESTED_ENTITY_CLASSINFO(CBaseAnimating, "baseanimating", "CBaseAnimating", "basemodelentity", "CBaseModelEntity")                                  // server:0x0c6c40
DEFINE_NESTED_ENTITY_CLASSINFO(CDAC_Ability_NaturesProphet_WrathOfNature, "natures_prophet_wrath_of_nature", "CDAC_Ability_NaturesProphet_WrathOfNature", "dac_ability", "CDAC_Ability") // server:0x0fd4c0
DEFINE_NESTED_ENTITY_CLASSINFO(CDAC_Ability_Lich_ChainFrost, "lich_chain_frost", "CDAC_Ability_Lich_ChainFrost", "dac_ability", "CDAC_Ability")           // server:0x0feac0
DEFINE_NESTED_ENTITY_CLASSINFO(CBeam, "beam", "CBeam", "basemodelentity", "CBaseModelEntity")                                                             // server:0x3dbec0
DEFINE_NESTED_ENTITY_CLASSINFO(CSprite, "env_sprite", "CSprite", "basemodelentity", "CBaseModelEntity")                                                   // server:0x3e0f90
DEFINE_NESTED_ENTITY_CLASSINFO(CBreakable, "func_breakable", "CBreakable", "basemodelentity", "CBaseModelEntity")                                         // server:0x43c100
DEFINE_NESTED_ENTITY_CLASSINFO(CMarkupVolume, "markup_volume", "CMarkupVolume", "basemodelentity", "CBaseModelEntity")                                    // server:0x43fd90
DEFINE_NESTED_ENTITY_CLASSINFO(CMarkupVolumeWithRef, "markup_volume_with_ref", "CMarkupVolumeWithRef", "markup_volume_tagged", "CMarkupVolumeTagged")     // server:0x43fee0
DEFINE_NESTED_ENTITY_CLASSINFO(CFuncBrush, "func_brush", "CFuncBrush", "basemodelentity", "CBaseModelEntity")                                             // server:0x4407a0
DEFINE_NESTED_ENTITY_CLASSINFO(CRopeKeyframe, "keyframe_rope", "CRopeKeyframe", "basemodelentity", "CBaseModelEntity")                                    // server:0x4462e0
DEFINE_NESTED_ENTITY_CLASSINFO(CTriggerMultiple, "trigger_multiple", "CTriggerMultiple", "trigger", "CBaseTrigger")                                       // server:0x448100
DEFINE_NESTED_ENTITY_CLASSINFO(CTriggerHurt, "trigger_hurt", "CTriggerHurt", "trigger", "CBaseTrigger")                                                   // server:0x4485d0
DEFINE_NESTED_ENTITY_CLASSINFO(CFuncNavBlocker, "func_nav_blocker", "CFuncNavBlocker", "basemodelentity", "CBaseModelEntity")                             // server:0x44ce50
DEFINE_NESTED_ENTITY_CLASSINFO(CFuncWall, "func_wall", "CFuncWall", "basemodelentity", "CBaseModelEntity")                                                // server:0x7f5c20
DEFINE_NESTED_ENTITY_CLASSINFO(CLogicNPCCounterAABB, "logic_npc_counter_aabb", "CLogicNPCCounterAABB", "logic_npc_counter_radius", "CLogicNPCCounter")    // server:0x87c140
DEFINE_NESTED_ENTITY_CLASSINFO(CSoundOpvarSetAABBEntity, "snd_opvar_set_aabb", "CSoundOpvarSetAABBEntity", "snd_opvar_set_point", "CSoundOpvarSetPointEntity") // server:0x950450
DEFINE_NESTED_ENTITY_CLASSINFO(CTriggerPush, "trigger_push", "CTriggerPush", "trigger", "CBaseTrigger")                                                   // server:0x9795e0

} // namespace EntityClassInfoNested
