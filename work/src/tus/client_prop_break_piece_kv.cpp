// src: guess - client prop breakable piece spawn key-value population (client.dll:0x5d9ca0, 486 B)
//      linked under /GL with CEntityKeyValues::SetAttributeUInt32 (client.dll:0x5dd9e0), whose sole
//      caller is 0x5d9ca0 passing constant "breakpiece_name_token" (LTCG dead-arg elimination on rdx).
// Canonical recipe: game (14.29.30148 --profile valve -- /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/entity_spawner.h"
#include "source2/fieldtype.h"
#include "source2/mathlib/transform_simd.h"
#include "source2/tier1/fmtstr.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/tier1/kv3.h"

extern "C" __declspec(dllimport) void Warning(const char* format, ...);
extern uint32_t MurmurHash2LowerCase(const char* pszString, uint32_t nSeed); // src: client.dll:0xbf8b40
extern bool g_bRegisterStringTokens;                                         // src: client.dll:0x112d9a8

class CEntityKeyValuesScratchPool {
public:
    static void* AllocScratch(int nSize); // src: client.dll:0xa62050
};

// src: public Source SDK props_shared.h breakmodel_t; layout verified in server.dll:0x710e60 and client.dll:0x5e0560
struct BreakPieceModel_t {
    CTransform m_Offset;               // +0x00 ("offset"; natural 16-byte alignment)
    const char* m_pszPieceName;        // +0x20 ("piece_name")
    const char* m_pszModelName;        // +0x28 ("model" / "ragdoll")
    const char* m_pszPlacementName;    // +0x30 ("placementbone" / "placementattachment")
    float m_flFadeTime;                // +0x38 ("fadetime")
    float m_flFadeMinDist;             // +0x3c ("fademindist")
    float m_flFadeMaxDist;             // +0x40
    int32_t m_nCollisionGroupOverride; // +0x44 ("collision_group_override")
    int32_t m_nHealth;                 // +0x48
    bool m_bRagdoll;                   // +0x4c
    bool m_bUseBone;                   // +0x4d
    float m_flRandomSpawnChance;       // +0x50 ("random_spawn_chance")
    bool m_bIsEssentialPiece;          // +0x54 ("is_essential_piece")
    int32_t m_nNameMode;               // +0x58 ("name_mode")
};
static_assert(offsetof(BreakPieceModel_t, m_pszPieceName) == 0x20, "BreakPieceModel_t::m_pszPieceName");
static_assert(offsetof(BreakPieceModel_t, m_pszModelName) == 0x28, "BreakPieceModel_t::m_pszModelName");
static_assert(offsetof(BreakPieceModel_t, m_nNameMode) == 0x58, "BreakPieceModel_t::m_nNameMode");
static_assert(sizeof(BreakPieceModel_t) == 0x60, "BreakPieceModel_t size");

// src: guess - 0x40-byte breakable piece queue entry (client.dll:0x5e0560)
struct BreakPieceCommand_t {
    Vector m_vecOrigin;        // +0x00
    Vector m_vecAngles;        // +0x0c
    void* m_pOwner;            // +0x18
    void* m_pBreakModel;       // +0x20
    void* m_pParams;           // +0x28
    void* m_pContext;          // +0x30
    int32_t m_nPieceIndex;     // +0x38
    int32_t m_nGroupIndex;     // +0x3c
};
static_assert(sizeof(BreakPieceCommand_t) == 0x40, "BreakPieceCommand_t size");

// src: guess - 0x560-byte breakable prop spawn batch (client.dll:0x5e0560)
struct PropBreakBatch_t {
    CUtlVectorKV3<BreakPieceModel_t, CUtlMemoryFixedGrowableKV3<BreakPieceModel_t, 8>> m_BreakModels; // +0x000..+0x320
    CUtlVectorKV3<BreakPieceCommand_t, CUtlMemoryFixedGrowableKV3<BreakPieceCommand_t, 8>> m_Pieces;  // +0x320..+0x538
    C_BaseEntity* m_pOwner;        // +0x538
    C_BaseEntity* m_pModelEntity;  // +0x540
    CUtlString m_sOwnerName;       // +0x548
    int32_t m_nSkin;               // +0x550
};
static_assert(offsetof(PropBreakBatch_t, m_pOwner) == 0x538, "PropBreakBatch_t::m_pOwner");
static_assert(offsetof(PropBreakBatch_t, m_sOwnerName) == 0x548, "PropBreakBatch_t::m_sOwnerName");
static_assert(sizeof(PropBreakBatch_t) == 0x560, "PropBreakBatch_t size");

static inline CUtlStringToken MakeBreakPieceToken(const char* pszName) {
    enum { STRINGTOKEN_MURMURHASH_SEED = 0x31415926 };
    CUtlStringToken token;
    token.m_nHashCode = 0;
    if (pszName && *pszName) {
        token.m_nHashCode = MurmurHash2LowerCase(pszName, STRINGTOKEN_MURMURHASH_SEED);
        if (g_bRegisterStringTokens) {
            RegisterStringToken(token.m_nHashCode, pszName, false, true);
        }
    }
    return token;
}

// src: guess - client.dll:0x5dd9e0; neighbour defining the sole callee for LTCG constant-prop/dead-arg on pszKeyName
void CEntityKeyValues::SetAttributeUInt32(const char* pszKeyName, const uint32_t& value) {
    if (m_nLockCount > 0)
        return;

    CUtlStringToken key = MakeBreakPieceToken(pszKeyName);
    int nIdx = -1;
    for (int i = 0; i < m_Keys.Count(); ++i) {
        if (m_Keys[i] == key.m_nHashCode) {
            nIdx = i;
            break;
        }
    }
    if (nIdx >= 0) {
        if (m_Values[nIdx].m_pszKeyName == nullptr) {
            Warning("Attempted to set non-attribute value %s as if it was an attribute!\n", pszKeyName);
            return;
        }
        KeyValueInfo_t& kv = m_Values[nIdx];
        kv.Clear();
        kv.m_nType = FIELD_UINT32;
        kv.m_nValue = static_cast<int32_t>(value);
    } else {
        int nLen = static_cast<int>(strlen(pszKeyName)) + 1;
        char* pszCopy = static_cast<char*>(CEntityKeyValuesScratchPool::AllocScratch(nLen));
        memcpy(pszCopy, pszKeyName, nLen);
        int nNew = m_Keys.BaseClass::AddToTail();
        m_Keys[nNew] = key.m_nHashCode;
        m_Values.AddToTail();
        KeyValueInfo_t& kv = m_Values[nNew];
        kv.Clear();
        kv.m_nType = FIELD_UINT32;
        kv.m_nValue = static_cast<int32_t>(value);
        kv.m_pszKeyName = pszCopy;
    }
}

// src: guess - populate spawn key-values for a broken prop piece (client.dll:0x5d9ca0, 486 B)
void PopulateBreakPieceKeyValues(CEntitySpawnerBase<C_BaseEntity>* pSpawner, const PropBreakBatch_t* pBatch,
                                 const BreakPieceModel_t* pModel, const Vector& vecOrigin, const QAngle& angAngles) {
    C_BaseEntity* pOwner = pBatch->m_pOwner;
    pSpawner->m_pEntityKeyValues->SetVector(CUtlStringToken{ 0xe4200216u }, vecOrigin);
    pSpawner->m_pEntityKeyValues->SetQAngle(CUtlStringToken{ 0xba98dacfu }, angAngles);

    if (pOwner) {
        pSpawner->m_pEntityKeyValues->SetEHandle(CUtlStringToken{ 0xbe26849fu }, GetEntityRefEHandle(pOwner));
    } else {
        pSpawner->m_pEntityKeyValues->SetEHandle(CUtlStringToken{ 0xbe26849fu }, CEntityHandle());
    }
    pSpawner->m_pEntityKeyValues->SetString(0xc8bfbc06u, pModel->m_pszModelName);

    {
        CUtlStringToken pieceToken = MakeBreakPieceToken(pModel->m_pszPieceName);
        pSpawner->m_pEntityKeyValues->SetAttributeUInt32("breakpiece_name_token", pieceToken.m_nHashCode);
    }

    if (pBatch->m_pOwner) {
        float flScale = pBatch->m_pOwner->m_pGameSceneNode->GetAbsScale();
        pSpawner->m_pEntityKeyValues->SetFloat(CUtlStringToken{ 0x89af0fd4u }, flScale);
    }

    if (pModel->m_nNameMode == 1) {
        pSpawner->m_pEntityKeyValues->SetString(0x4137af6bu, pBatch->m_sOwnerName.Get());
    } else if (pModel->m_nNameMode == 2) {
        CFmtStr fmt("%s%s", pBatch->m_sOwnerName.Get(), pModel->m_pszPieceName);
        pSpawner->m_pEntityKeyValues->SetString(0x4137af6bu, fmt.Get());
    }
}
