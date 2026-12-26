// Link-time (/GL) group: two commands that run when a prop breaks, and the attribute read that both use, linked with
// CRenderCallbackManager::MarkChanged (client.dll:0x2d3040), whose object argument the link drops.
// NOT MATCHING YET, no row: BreakCreateJointRevolute (client.dll:0x5dca10). It is the real second caller of
// EntityGetAttributeIntValue (0x5de0a0); without it the link expands that function in BreakChangeMaterialGroup.
// src: str "material_group_name", "limit_to_piece", "parent_piece", "child_piece"; called at client.dll:0x5dd4f8 and 0x5dd4d4
//      after the tests for "break_change_material_group" and "break_create_joint_revolute"
#include "source2/client_entity_model.h"
#include "source2/client_material_group.h"
#include "source2/interfaces/istringtokensystem.h"
#include "source2/mathlib/transform_simd.h"
#include "source2/mathlib_vecmat.h"
#include "source2/model_state_physics.h"
#include "source2/phys_revolute_joint.h"
#include "source2/saverestore_ops_p20.h"

struct CKV3MemberName {
    uint32_t m_nHash;
    const char* m_pszName;

    CKV3MemberName(uint32_t nHash, const char* pszName) : m_nHash(nHash), m_pszName(pszName) {}
    CKV3MemberName(const CKV3MemberName& other) : m_nHash(other.m_nHash), m_pszName(other.m_pszName) {}
};

class KeyValues3 {
public:
    const char* GetMemberStringPtr(CKV3MemberName name, const char* pszDefault) const; // src: client.dll:0xaab300
    bool GetMemberBool(const CKV3MemberName& name, bool bDefault) const;                          // src: client.dll:0xaaa9f0
    float GetMemberFloat(const CKV3MemberName& name, float flDefault) const;                      // src: client.dll:0xaaad80
    bool GetMemberFloatArray(const CKV3MemberName& name, int nCount, float* pOut) const;          // src: client.dll:0xaaae10
};

void CRenderCallbackManager::MarkChanged(RenderCallbackEntry_t* pEntry) {
    int nFrame = m_nFrame[pEntry->m_nLayer];
    if (pEntry->m_nFrame == nFrame)
        return;
    pEntry->m_nActiveIndex = m_Active[pEntry->m_nLayer][nFrame & 1].AddToTail(pEntry);
    pEntry->m_nFrame = nFrame;
}

// guess: names. A key is the low 27 bits of the token and the type of the value above them.
enum : uint32_t {
    ATTRIBUTE_KEY_TOKEN_MASK = 0x07ffffff,
    ATTRIBUTE_KEY_TYPE_MASK = 0x78000000,
    ATTRIBUTE_KEY_TYPE_INT = 0u << 27,
    ATTRIBUTE_KEY_TYPE_FLOAT = 1u << 27,
    ATTRIBUTE_KEY_TYPE_BOOL = 2u << 27,
    ATTRIBUTE_KEY_IN_TABLE = 1u << 31, // the value is the offset of the real one in the table of the dictionary
};

static inline CAttributeDict* AttributesOf(CEntityInstance* pEntity) {
    CAttrDictEntityOwner* pOwner = reinterpret_cast<CAttrDictEntityOwner*>(pEntity->m_pEntity);
    if (!pOwner->m_pAttrDict)
        pOwner->m_pAttrDict = new CAttributeDict();
    return pOwner->m_pAttrDict;
}

// The entry with the token of the key, whatever the type of its value. guess: name
static inline AttrDictEntry_t* FindAttribute(CAttributeDictList& list, uint32_t nKey) {
    int nMask = list.m_nBlockCapacity - 1;
    int nFirst = nMask & nKey & ATTRIBUTE_KEY_TOKEN_MASK;
    for (AttrDictBlock_t* pBlock = list.m_pHead; pBlock; pBlock = pBlock->m_pNext) {
        int i = nFirst;
        do {
            AttrDictEntry_t& entry = pBlock->m_aItems[i];
            if (((entry.m_nKey ^ nKey) & ATTRIBUTE_KEY_TOKEN_MASK) == 0)
                return &entry;
            if (entry.m_nKey == list.m_nEmptyKey) {
                if (!pBlock->m_pNext)
                    return nullptr;
                break;
            }
            i = (i + 1) & nMask;
        } while (i != nFirst);
    }
    return nullptr;
}

template <class T>
union AttributeValue_t { // guess: name. The value of an attribute, stored as its bits.
    T m_value;
    int m_nValue;
    float m_flValue;
    uint32_t m_nBits;
};

// guess: names. The dictionaries of the chain are searched in turn (the first member of a dictionary is the next one).
// An entry with an unknown type of value is looked up again without end, as in the shipped code.
template <class T>
static inline T GetAttributeValue(CAttributeDict* pAttributes, uint32_t nKey, T defaultValue, bool* pbMissing) {
    CAttributeDict* pDict = pAttributes;
    while (pDict) {
        const AttrDictEntry_t* pEntry = FindAttribute(pDict->m_List, nKey);
        if (!pEntry) {
            pDict = pDict->m_pNext;
            if (pbMissing)
                *pbMissing = true;
            continue;
        }
        if (pbMissing)
            *pbMissing = false;
        uint32_t nEntryKey = pEntry->m_nKey;
        AttributeValue_t<T> value;
        value.m_nBits = pEntry->m_nValue;
        if (nEntryKey & ATTRIBUTE_KEY_IN_TABLE)
            return *reinterpret_cast<const T*>(pAttributes->m_nTailState + value.m_nBits);
        if (nEntryKey == nKey)
            return value.m_value;
        switch (nEntryKey & ~ATTRIBUTE_KEY_TOKEN_MASK) {
        case ATTRIBUTE_KEY_TYPE_INT:
        case ATTRIBUTE_KEY_TYPE_BOOL:
            return static_cast<T>(value.m_nValue);
        case ATTRIBUTE_KEY_TYPE_FLOAT:
            return static_cast<T>(value.m_flValue);
        }
        if (pbMissing)
            *pbMissing = true;
    }
    return defaultValue;
}

static inline uint32_t AttributeKey(CUtlStringToken name, uint32_t nType) {
    return (name.m_nHashCode & ATTRIBUTE_KEY_TOKEN_MASK) | nType;
}

static const uint32_t ATTRIBUTE_PIECE = 0x07721557; // guess: name; the token of the piece name of a broken off part

// src: public Source 2 SDK tier1/utlstringtoken.h MakeStringToken, with the token at 0 from the start (server.dll:0x435ea0)
static inline CUtlStringToken PieceToken(const char* pszName) {
    enum { STRINGTOKEN_MURMURHASH_SEED = 0x31415926 };
    CUtlStringToken token;
    token.m_nHashCode = 0;
    if (pszName && *pszName) {
        token.m_nHashCode = SoftbodyMurmurHash2LowerCase(pszName, STRINGTOKEN_MURMURHASH_SEED);
        if (g_bSoftbodyRegisterStringTokens)
            RegisterStringToken(token.m_nHashCode, pszName, 0, true);
    }
    return token;
}

// client.dll:0x5de0a0 (322 B), server twin 0x436060. The default is 0 in all calls of the client.
int EntityGetAttributeIntValue(CEntityInstance* pEntity, CUtlStringToken name, int nDefault) {
    return GetAttributeValue<int>(AttributesOf(pEntity), AttributeKey(name, ATTRIBUTE_KEY_TYPE_INT), nDefault, nullptr);
}

// src: public Source SDK props_shared.h; the first two members, the rest is not read here (client.dll:0x5dcd14)
struct breakablepropparams_t {
    matrix3x4_t m_matTransform; // +0x00 guess: name
    QAngle angles;              // +0x30
};

struct PhysicsWorldEntry_t { // guess: name
    void* m_pUnknown00;          // +0x00 not read here
    IPhysicsJointWorld* m_pWorld; // +0x08
};
class CPhysicsGameSystem {
public:
    PhysicsWorldEntry_t* GetWorld(uint32_t nWorldGroupId, uint32_t hSpawnGroup); // src: client.dll:0x2b8450
};
extern CPhysicsGameSystem* g_pPhysicsGameSystem; // src: client.dll:0x1131fc8

extern QAngle vec3_angle; // src: client.dll:0x111d0c0
void ConcatTransforms(const CTransform& in1, const CTransform& in2, CTransform& out);                  // src: client.dll:0xadf5e0
void TransformVectors(const CTransform& in, Vector* pForward, Vector* pRight, Vector* pUp);            // src: client.dll:0xadfbe0 guess: name

// guess: names. As in client_material_group.h, but with both flags of the entry tested at once.
static inline void MarkIfActive(RenderCallbackEntry_t* pEntry) {
    if (pEntry->m_bEnabled && pEntry->m_bRegistered)
        g_RenderCallbackManager.MarkChanged(pEntry);
}

static inline void SetEntryGroup(RenderCallbackEntry_t* pEntry, uint32_t nMaterialGroup) {
    switch (pEntry->m_nLayer) {
    case 0:
        if (pEntry->m_nLayer0MaterialGroup != nMaterialGroup) {
            pEntry->m_nLayer0MaterialGroup = nMaterialGroup;
            MarkIfActive(pEntry);
        }
        break;
    case 1:
    case 2:
        if (pEntry->m_nMaterialGroup != nMaterialGroup) {
            pEntry->m_nMaterialGroup = nMaterialGroup;
            MarkIfActive(pEntry);
        }
        break;
    }
}

static inline void SetPieceMaterialGroup(C_BaseEntity* pPiece, uint32_t nMaterialGroup) {
    if (!pPiece->m_CBodyComponent)
        return;
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pPiece->m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim());
    if (!pSkeleton)
        return;
    auto& nCurrent = pSkeleton->m_materialGroup;
    if (nCurrent == nMaterialGroup)
        return;
    nCurrent = nMaterialGroup;
    RenderCallbackEntry_t* pEntry = static_cast<RenderCallbackEntry_t*>(pSkeleton->m_modelState.m_hRenderCallback);
    if (pEntry)
        SetEntryGroup(pEntry, nMaterialGroup);
}

// client.dll:0x5dbcb0 (419 B) guess: name
void BreakChangeMaterialGroup(const KeyValues3* pParams, const breakablepropparams_t& params, const CUtlVector<C_BaseEntity*>& vecPieces) {
    CUtlStringToken materialGroup = PieceToken(pParams->GetMemberStringPtr(CKV3MemberName(0x53d39184, "material_group_name"), ""));
    CUtlStringToken limitToPiece = PieceToken(pParams->GetMemberStringPtr(CKV3MemberName(0x99b51306, "limit_to_piece"), ""));
    for (C_BaseEntity* pPiece : vecPieces) {
        uint32_t nPiece = EntityGetAttributeIntValue(pPiece, CUtlStringToken{ ATTRIBUTE_PIECE }, 0);
        if (limitToPiece.m_nHashCode == 0 || nPiece == limitToPiece.m_nHashCode)
            SetPieceMaterialGroup(pPiece, materialGroup.m_nHashCode);
    }
}

// The first body of the entity's physics. guess: name
static inline IPhysicsJointBody* GetFirstBody(C_BaseEntity* pEntity) {
    if (!pEntity->m_CBodyComponent)
        return nullptr;
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEntity->m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim());
    if (!pSkeleton)
        return nullptr;
    IPhysAggregateInstance* pAggregate = pSkeleton->m_modelState.m_pVPhysicsAggregate;
    if (!pAggregate || pAggregate->GetPartCount() <= 0)
        return nullptr;
    return reinterpret_cast<IPhysicsJointBody*>(pAggregate->GetPart(0));
}

static inline IPhysicsJointWorld* GetPhysicsWorld(C_BaseEntity* pEntity) { // guess: name
    uint32_t hSpawnGroup = pEntity->m_pEntity ? pEntity->m_pEntity->m_nFlagsHigh : 0; // +0x34, read as the spawn group here
    return g_pPhysicsGameSystem->GetWorld(pEntity->m_worldGroupId, hSpawnGroup)->m_pWorld;
}

static inline void SetTransform(CTransform& transform, __m128 vPosition, const QAngle& angles) { // guess: name
    transform.m_vPosition.m_Value = vPosition;
    Quaternion orientation;
    AngleQuaternion(RadianEuler(angles), orientation);
    transform.m_orientation.m_Value = _mm_loadu_ps(&orientation.x);
}

static inline __m128 LoadVector(const Vector& v) { // guess: name
    return _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(&v.x))), _mm_load_ss(&v.z));
}

static inline __m128 LoadMatrixOrigin(const matrix3x4_t& m) { // guess: name
    return _mm_movelh_ps(_mm_unpacklo_ps(_mm_load_ss(&m[0][3]), _mm_load_ss(&m[1][3])), _mm_load_ss(&m[2][3]));
}

// client.dll:0x5dca10 (1499 B) guess: name. Not matching yet: registers and the stack frame differ.
void BreakCreateJointRevolute(const KeyValues3* pParams, const breakablepropparams_t& params, const CUtlVector<C_BaseEntity*>& vecPieces) {
    CUtlStringToken parentPiece = PieceToken(pParams->GetMemberStringPtr(CKV3MemberName(0x81b38f7f, "parent_piece"), ""));
    C_BaseEntity* pParent = nullptr;
    if (parentPiece.m_nHashCode != 0) {
        for (C_BaseEntity* pPiece : vecPieces) {
            if (static_cast<uint32_t>(EntityGetAttributeIntValue(pPiece, CUtlStringToken{ ATTRIBUTE_PIECE }, 0)) == parentPiece.m_nHashCode) {
                pParent = pPiece;
                break;
            }
        }
    }
    CUtlStringToken childPiece = PieceToken(pParams->GetMemberStringPtr(CKV3MemberName(0x89c6a560, "child_piece"), ""));
    C_BaseEntity* pChild = nullptr;
    if (childPiece.m_nHashCode != 0) {
        for (C_BaseEntity* pPiece : vecPieces) {
            if (static_cast<uint32_t>(EntityGetAttributeIntValue(pPiece, CUtlStringToken{ ATTRIBUTE_PIECE }, 0)) == childPiece.m_nHashCode) {
                pChild = pPiece;
                break;
            }
        }
    }
    if (!pParent || !pChild)
        return;
    IPhysicsJointBody* pParentBody = GetFirstBody(pParent);
    IPhysicsJointBody* pChildBody = GetFirstBody(pChild);
    if (!pParentBody || !pChildBody)
        return;
    IPhysicsJointWorld* pWorld = GetPhysicsWorld(pParent);
    if (!pWorld)
        return;

    Vector vecAnchor;
    vecAnchor = vec3_origin;
    QAngle angAnchor = vec3_angle;
    pParams->GetMemberFloatArray(CKV3MemberName(0xb6a92ecd, "anchor_position"), 3, &vecAnchor.x);
    pParams->GetMemberFloatArray(CKV3MemberName(0xc4a0fd4d, "anchor_angles"), 3, &angAnchor.x);

    CTransform propToWorld;
    SetTransform(propToWorld, LoadMatrixOrigin(params.m_matTransform), params.angles);
    CTransform anchorToProp;
    SetTransform(anchorToProp, LoadVector(vecAnchor), angAnchor);
    CTransform anchorToWorld;
    ConcatTransforms(propToWorld, anchorToProp, anchorToWorld);
    Vector vecForward, vecRight, vecUp = vec3_origin;
    TransformVectors(anchorToWorld, &vecForward, &vecRight, &vecUp);

    Vector vecPosition(anchorToWorld.m_vPosition.GetX(), anchorToWorld.m_vPosition.GetY(), anchorToWorld.m_vPosition.GetZ());
    PhysRevoluteJointDesc_t desc(pParentBody, pChildBody, vecPosition);
    desc.SetAxis(vecUp);
    desc.m_bEnableLimit = pParams->GetMemberBool(CKV3MemberName(0x315b1faa, "enable_limit"), false);
    desc.m_flMinAngle = pParams->GetMemberFloat(CKV3MemberName(0x022d31ec, "min_angle"), 0.0f);
    desc.m_flMaxAngle = pParams->GetMemberFloat(CKV3MemberName(0x727dc87e, "max_angle"), 0.0f);
    desc.m_flFriction = pParams->GetMemberFloat(CKV3MemberName(0x6d8b910c, "friction"), 0.0f);
    pWorld->AddRevoluteJoint(desc);
}
