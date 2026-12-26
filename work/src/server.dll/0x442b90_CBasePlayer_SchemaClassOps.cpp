// src: RTTI (.?AVCBasePlayer@@), str "CPlayerLocalData", "fogplayerparams_t", "CPostProcessController",
//      "CColorCorrection", "CPlayerState", "ParticleIndex_t", "IPhysicsPlayerController", "PlayerConnectedState",
//      "CBaseViewModel", "CPointHMDAnchor", "CPlayerInfo", "CBasePlayer", "CHandle", "CUtlVector",
//      schema CBasePlayer (sizeof 0x1510, base CBaseCombatCharacter); server.dll:0x442b90 (908 B, 3 chunks)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"
#include "source2/schemasystem/schema_class_binding.h"

class CPostProcessController;
class CColorCorrection;
class CBaseViewModel;
class CPointHMDAnchor;

static_assert(sizeof(CBasePlayer) == 0x1510, "CBasePlayer size");

// src: guess - generated schema class ops for CBasePlayer (ops 0, 2..6)
void* CBasePlayer_SchemaClassOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 0: {
        ISchemaSystemTypeScope* pScope = static_cast<SchemaAtomicBindCtx_t*>(pDst)->m_pTypeScope;

        SchemaClassFieldStorage<CBasePlayer>::s_Fields[1].m_pSchemaType =
            pScope->FindType_DeclaredClass("CPlayerLocalData");

        SchemaClassFieldStorage<CBasePlayer>::s_Fields[2].m_pSchemaType =
            pScope->FindType_DeclaredClass("fogplayerparams_t");

        CSchemaType* pPostProc = pScope->FindType_DeclaredClass("CPostProcessController");
        SchemaClassFieldStorage<CBasePlayer>::s_Fields[3].m_pSchemaType =
            pScope->FindType_AtomicT("CHandle", sizeof(CHandle<CPostProcessController>), alignof(CHandle<CPostProcessController>), pPostProc);

        CSchemaType* pColorCorr = pScope->FindType_DeclaredClass("CColorCorrection");
        SchemaClassFieldStorage<CBasePlayer>::s_Fields[4].m_pSchemaType =
            pScope->FindType_AtomicT("CHandle", sizeof(CHandle<CColorCorrection>), alignof(CHandle<CColorCorrection>), pColorCorr);

        SchemaClassFieldStorage<CBasePlayer>::s_Fields[6].m_pSchemaType =
            pScope->FindType_DeclaredClass("CPlayerState");

        SchemaClassFieldStorage<CBasePlayer>::s_Fields[56].m_pSchemaType =
            pScope->FindType_DeclaredClass("ParticleIndex_t");

        SchemaClassFieldStorage<CBasePlayer>::s_Fields[57].m_pSchemaType =
            pScope->FindType_DeclaredClass("ParticleIndex_t");

        CSchemaType* pU8 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_UINT8);
        SchemaClassFieldStorage<CBasePlayer>::s_Fields[58].m_pSchemaType =
            pScope->FindType_FixedArray(pU8, 8, sizeof(uint8_t), alignof(uint8_t));

        CSchemaType* pPhysCtrl = pScope->FindType_DeclaredClass("IPhysicsPlayerController");
        SchemaClassFieldStorage<CBasePlayer>::s_Fields[67].m_pSchemaType =
            pScope->FindType_Ptr(pPhysCtrl);

        SchemaClassFieldStorage<CBasePlayer>::s_Fields[87].m_pSchemaType =
            pScope->FindType_DeclaredEnum("PlayerConnectedState");

        CSchemaType* pViewModel = pScope->FindType_DeclaredClass("CBaseViewModel");
        CSchemaType* pViewModelHandle =
            pScope->FindType_AtomicT("CHandle", sizeof(CHandle<CBaseViewModel>), alignof(CHandle<CBaseViewModel>), pViewModel);
        SchemaClassFieldStorage<CBasePlayer>::s_Fields[95].m_pSchemaType =
            pScope->FindType_FixedArray(pViewModelHandle, 2, sizeof(CHandle<CBaseViewModel>), alignof(CHandle<CBaseViewModel>));

        CSchemaType* pHmdAnchor = pScope->FindType_DeclaredClass("CPointHMDAnchor");
        SchemaClassFieldStorage<CBasePlayer>::s_Fields[97].m_pSchemaType =
            pScope->FindType_AtomicT("CHandle", sizeof(CHandle<CPointHMDAnchor>), alignof(CHandle<CPointHMDAnchor>), pHmdAnchor);

        SchemaClassFieldStorage<CBasePlayer>::s_Fields[108].m_pSchemaType =
            pScope->FindType_Bitfield();

        CSchemaType* pBitfieldPtr = pScope->FindType_Bitfield();
        SchemaClassFieldStorage<CBasePlayer>::s_Fields[109].m_pSchemaType =
            pScope->FindType_Ptr(pBitfieldPtr);

        CSchemaType* pChar = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_CHAR);
        SchemaClassFieldStorage<CBasePlayer>::s_Fields[145].m_pSchemaType =
            pScope->FindType_FixedArray(pChar, 32, sizeof(char), alignof(char));

        SchemaClassFieldStorage<CBasePlayer>::s_Fields[157].m_pSchemaType =
            pScope->FindType_DeclaredClass("CPlayerInfo");

        CSchemaType* pPlayer = pScope->FindType_DeclaredClass("CBasePlayer");
        CSchemaType* pPlayerHandle =
            pScope->FindType_AtomicT("CHandle", sizeof(CHandle<CBasePlayer>), alignof(CHandle<CBasePlayer>), pPlayer);
        SchemaClassFieldStorage<CBasePlayer>::s_Fields[175].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<CHandle<CBasePlayer>>), alignof(CUtlVector<CHandle<CBasePlayer>>),
                sizeof(CHandle<CBasePlayer>), pPlayerHandle,
                &CSchemaUtlVectorManipulator<CUtlVector<CHandle<CBasePlayer>>, CHandle<CBasePlayer>>::s_Manipulator);

        SchemaClassFieldStorage<CBasePlayer>::s_Fields[176].m_pSchemaType =
            pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_UINT64);

        return pDst;
    }
    case 2:
        return SchemaClassNew<CBasePlayer>();
    case 3:
        delete static_cast<CBasePlayer*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstruct<CBasePlayer>(pDst);
    case 5:
        static_cast<CBasePlayer*>(pDst)->~CBasePlayer();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<CBasePlayer*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}
