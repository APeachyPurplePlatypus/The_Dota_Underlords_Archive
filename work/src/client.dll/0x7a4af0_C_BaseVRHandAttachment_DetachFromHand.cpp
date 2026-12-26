// src: RTTI .?AVC_BaseVRHandAttachment@@ vtable client.dll:0xe67608;
//      schema C_PropVRHand::m_LiteralHandType; counterpart to AttachToHand (client.dll:0x7a4920).
#include <intrin.h>
#include "source2/tier0_memalloc.h"
#include "source2/client_collision_attribute_change.h"
#include "source2/client_vr_hand_model_override.h"
#include "source2/saverestore_ops_p20.h"

// guess: names, from the hand that sets/clears them
enum : uint64_t {
    INTERACTION_LAYER_RIGHT_HAND = 0x800000,
    INTERACTION_LAYER_LEFT_HAND = 0x1000000,
    INTERACTION_LAYER_HAND_ATTACHMENT = 0x2000000,
    INTERACTION_LAYER_HELD_BY_HAND = 0x400000,
};
enum { LITERAL_HAND_LEFT = 0, LITERAL_HAND_RIGHT = 1 };

// guess: name; the token of the attribute that holds the HMD avatar of the hand
enum : uint32_t { ATTRIBUTE_HMD_AVATAR = 0x1859d24 };

// src: client.dll:0x71ae70 hangs the node below another one, or takes it out of the hierarchy; guess: name.
void SceneNode_SetParent(CGameSceneNode* pNode, CGameSceneNode* pParent, CUtlStringToken nAttachName, const matrix3x4_t* pOffset);

static inline uint64_t HandLayer(int nHand) {
    switch (nHand) {
    case LITERAL_HAND_LEFT: return INTERACTION_LAYER_LEFT_HAND;
    case LITERAL_HAND_RIGHT: return INTERACTION_LAYER_RIGHT_HAND;
    }
    return 0;
}

static inline CAttributeDict* AttributesOf(CEntityInstance* pEntity) {
    CAttrDictEntityOwner* pOwner = reinterpret_cast<CAttrDictEntityOwner*>(pEntity->m_pEntity);
    if (!pOwner->m_pAttrDict)
        pOwner->m_pAttrDict = new CAttributeDict();
    return pOwner->m_pAttrDict;
}

static inline void AttributeDict_RemoveAttribute(CAttributeDictList* pList, uint32_t nKey) {
    int nMask = pList->m_nBlockCapacity - 1;
    uint32_t nStart = nKey & nMask;
    for (AttrDictBlock_t* pBlock = pList->m_pHead; pBlock != nullptr; pBlock = pBlock->m_pNext) {
        int i = static_cast<int>(nStart);
        do {
            uint32_t nEntryKey = pBlock->m_aItems[i].m_nKey;
            if (((nEntryKey ^ nKey) & 0x07ffffffu) == 0) {
                // volatile: required by MSVC _InterlockedCompareExchange intrinsic
                _InterlockedCompareExchange(reinterpret_cast<volatile long*>(&pBlock->m_aItems[i].m_nKey),
                                            static_cast<long>(pList->m_nDeletedKey),
                                            static_cast<long>(nEntryKey));
                return;
            }
            if (nEntryKey == pList->m_nEmptyKey) {
                if (pBlock->m_pNext == nullptr)
                    return;
                break;
            }
            i = (i + 1) & nMask;
        } while (i != static_cast<int>(nStart));
    }
}

// client.dll:0x7a4af0 (374 B)
// src: guess - C_BaseVRHandAttachment::DetachFromHand (counterpart to AttachToHand 0x7a4920)
void C_BaseVRHandAttachment_DetachFromHand(C_BaseVRHandAttachment* pThis, C_PropVRHand* pHand) {
    SceneNode_SetParent(pThis->m_CBodyComponent->m_pSceneNode, nullptr, CUtlStringToken(), nullptr);
    int32_t nHand = pHand->m_LiteralHandType;
    uint64_t nHandLayer = HandLayer(nHand);
    CollisionProp_RemoveInteractsAs(&pThis->m_Collision, nHandLayer | INTERACTION_LAYER_HAND_ATTACHMENT);
    CollisionProp_RemoveInteractsExclude(&pThis->m_Collision, nHandLayer | INTERACTION_LAYER_HELD_BY_HAND);
    AttributeDict_RemoveAttribute(&AttributesOf(pThis)->m_List, ATTRIBUTE_HMD_AVATAR);
}
