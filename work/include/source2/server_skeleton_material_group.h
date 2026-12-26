#pragma once
// The material group of a skeleton, a networked member that CSkeletonInstance (client_entities.h) declares as a plain value.
#include "source2/server_entities.h"

const uint32_t MATERIAL_GROUP_DEFAULT = 0x3ee2a214; // string token; guess: name

// The scene node's own network state hook. guess: class name; client_entities.h declares slots 0 to 9 only
class ISceneNodeNetworkState {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5();
    virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
    virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 24 (+0xc0)
};

struct CSkeletonInstance_NetworkVar_m_materialGroup {
    static void NetworkStateChanged(void* pVar) {
        ISceneNodeNetworkState* pOuter = reinterpret_cast<ISceneNodeNetworkState*>(static_cast<char*>(pVar) - offsetof(CSkeletonInstance, m_materialGroup));
        pOuter->NetworkStateChanged(offsetof(CSkeletonInstance, m_materialGroup), -1, ChangeAccessorFieldPathIndex_t());
    }
};
