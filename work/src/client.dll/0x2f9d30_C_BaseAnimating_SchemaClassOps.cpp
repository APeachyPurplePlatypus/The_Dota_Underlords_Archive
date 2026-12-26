// src: RTTI .?AVC_BaseAnimating@@, .?AVC_BasePlayer@@; schema class bindings C_BaseAnimating (sizeof 0x898; field
//      table entries 12 m_Ropes and 16 m_Easings) and C_BasePlayer (sizeof 0x14a8); str "CBaseAnimatingEasings_t",
//      "C_PlayerLocalData", "C_PlayerState", "C_BaseViewModel", "CHandle", "C_PointHMDAnchor", "C_CommandContext",
//      "C_BasePlayer", "CUtlVector", "C_PostProcessController", "C_ColorCorrection", "C_fogplayerparams_t"
// client.dll:0x2f9d30 (260 B) schema class ops of C_BaseAnimating (ops 0, 2..6; constructor C_BaseAnimating() 0x5e5320
// out of line). Op 0: the rope list has a type the schema cannot describe (type-scope slot 16, no argument), the
// easings are a declared class.
// client.dll:0x2fecb0 (688 B) schema class ops of C_BasePlayer (constructor C_BasePlayer() 0x7d9d80 out of line);
// m_pCurrentCommand is a pointer to a type registered through the same slot 16.
#include "source2/client_entities.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void C_BaseAnimating::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<C_BaseAnimating> Fields_t;
    Fields_t::s_Fields[12].m_pSchemaType = pScope->FindType_Bitfield();
    Fields_t::s_Fields[16].m_pSchemaType = pScope->FindType_DeclaredClass("CBaseAnimatingEasings_t");
}

class C_BaseViewModel;
class C_PointHMDAnchor;
class C_PostProcessController;
class C_ColorCorrection;

// noinline: forceinline, expanded in op 0 of every class ops function (client.dll 0x2fda40, 0x2fecb0, 0x990450)
__forceinline void C_BasePlayer::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<C_BasePlayer> Fields_t;
    typedef CHandle<C_BaseViewModel> ViewModelHandle_t;
    typedef CHandle<C_PointHMDAnchor> AnchorHandle_t;
    typedef CHandle<C_BasePlayer> PlayerHandle_t;
    typedef CHandle<C_PostProcessController> PostProcessHandle_t;
    typedef CHandle<C_ColorCorrection> ColorCorrectionHandle_t;
    Fields_t::s_Fields[14].m_pSchemaType = pScope->FindType_DeclaredClass("C_PlayerLocalData");
    Fields_t::s_Fields[16].m_pSchemaType = pScope->FindType_DeclaredClass("C_PlayerState");
    CSchemaType* pViewModel = pScope->FindType_DeclaredClass("C_BaseViewModel");
    CSchemaType* pViewModelHandle =
        pScope->FindType_AtomicT("CHandle", sizeof(ViewModelHandle_t), alignof(ViewModelHandle_t), pViewModel);
    Fields_t::s_Fields[40].m_pSchemaType =
        pScope->FindType_FixedArray(pViewModelHandle, 2, sizeof(ViewModelHandle_t), alignof(ViewModelHandle_t));
    CSchemaType* pAnchor = pScope->FindType_DeclaredClass("C_PointHMDAnchor");
    Fields_t::s_Fields[42].m_pSchemaType =
        pScope->FindType_AtomicT("CHandle", sizeof(AnchorHandle_t), alignof(AnchorHandle_t), pAnchor);
    CSchemaType* pCommand = pScope->FindType_Bitfield();
    Fields_t::s_Fields[48].m_pSchemaType = pScope->FindType_Ptr(pCommand);
    Fields_t::s_Fields[81].m_pSchemaType = pScope->FindType_DeclaredClass("C_CommandContext");
    CSchemaType* pPlayer = pScope->FindType_DeclaredClass("C_BasePlayer");
    CSchemaType* pPlayerHandle = pScope->FindType_AtomicT("CHandle", sizeof(PlayerHandle_t), alignof(PlayerHandle_t), pPlayer);
    Fields_t::s_Fields[101].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<PlayerHandle_t>), alignof(CUtlVector<PlayerHandle_t>), sizeof(PlayerHandle_t),
        pPlayerHandle, &CSchemaUtlVectorManipulator<CUtlVector<PlayerHandle_t>, PlayerHandle_t>::s_Manipulator);
    CSchemaType* pPostProcess = pScope->FindType_DeclaredClass("C_PostProcessController");
    Fields_t::s_Fields[110].m_pSchemaType =
        pScope->FindType_AtomicT("CHandle", sizeof(PostProcessHandle_t), alignof(PostProcessHandle_t), pPostProcess);
    CSchemaType* pColorCorrection = pScope->FindType_DeclaredClass("C_ColorCorrection");
    Fields_t::s_Fields[111].m_pSchemaType = pScope->FindType_AtomicT(
        "CHandle", sizeof(ColorCorrectionHandle_t), alignof(ColorCorrectionHandle_t), pColorCorrection);
    Fields_t::s_Fields[112].m_pSchemaType = pScope->FindType_DeclaredClass("C_fogplayerparams_t");
}

template void* SchemaVirtualClassOpsWithFieldTypes<C_BasePlayer>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_BaseAnimating>(int, void*, const void*);
