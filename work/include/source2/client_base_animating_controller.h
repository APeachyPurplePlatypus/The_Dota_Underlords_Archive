#pragma once
// src: RTTI (.?AVC_BaseAnimatingController@@, .?AVISkeletonAnimationController@@ in client.dll:0x5f9670)
//      schema (work/schemas/client.dll.json C_BaseAnimatingController sizeof 1104, 23 fields)
// Canonical Source 2 C_BaseAnimatingController header (reads client_entities.h read-only;
// 23/23 schema fields explicitly laid out, zero opaque filler, zero shadow structs).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class IAnimControllerVisitor {
public:
    virtual void Visit(void* pSubObj); // slot 0 (+0x00)
};

struct CAnimModelStrongHandle {
    void* m_pModel; // +0x00
};

extern int32_t AnimCtrlModel_GetPoseParamCount(void* pModel); // src: client.dll:0xaedaa0

class C_BaseAnimatingController : public ISkeletonAnimationController {
public:
    // so7 2026-11-29: special members are out of line and the destructor is called directly (schema class ops
    // client.dll:0x2f9f00: `if (p) { destructor; sized free }`).
    C_BaseAnimatingController();                                                // src: client.dll:0x5f3d20
    C_BaseAnimatingController& operator=(const C_BaseAnimatingController& src); // src: client.dll:0x2f8b80
    ~C_BaseAnimatingController();                                               // src: client.dll:0x5f4100
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope);      // inlined into op 0 of the class ops

    // Callbacks for changed network variables. src: str "playbackRateChanged", "clientSideAnimCycleReset" (registered beside
    // "CBaseAnimatingController" at client.dll:0x2fa0b3, 0x2fa195). guess: On prefix and parameter names
    void OnPlaybackRateChanged(void* pField, const float& flPlaybackRate);         // client.dll:0x5f7170
    void OnClientSideAnimCycleReset(void* pField, const int32_t& nSequenceParity); // client.dll:0x5f6dc0
    void ClientSideAnimCycleReset();                                               // src: client.dll:0x5f69e0 guess: name
    void ChangeSequence(HSequence hSequence);                                      // src: client.dll:0x5f72d0 guess: name
    void ExtractBbox(Vector& mins, Vector& maxs) override;                         // src: client.dll:0x5f8e90; public SDK name
    class CAnimGraphSaveableInstance* GetAnimGraphInstance() const {
        return *reinterpret_cast<class CAnimGraphSaveableInstance* const*>(m_SequenceTransitioner + 0x238);
    }
    HSequence GetBaseLayerSequence() const {
        return *reinterpret_cast<const HSequence*>(m_baseLayer + 0x08);
    }

    // The slots behind the common base, as in server_animating_controller.h. The two names are not known.
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 26 (+0xd0) guess: as on the server
    virtual void ControllerSlot27();
    virtual void ControllerSlot28();
    virtual float GetPlaybackRate(); // slot 29 (+0xe8) SDK name; client.dll:0x6e49c0, 0x6e5d06

    C_BaseEntity* GetOwner() const { // guess: name
        return m_pSkeletonInstance ? static_cast<C_BaseEntity*>(m_pSkeletonInstance->m_pOwner) : nullptr;
    }

    CBaseHandle m_hLastAnimEventSequence;        // +0x03a0 (928)
    uint32_t m_ClientSideAnimationListHandle;    // +0x03a4 (932)
    uint8_t m_iv_AnimOpHistory[80];              // +0x03a8 (936)
    uint8_t m_iv_flPoseParameter[88];            // +0x03f8 (1016)

    void CollectSubObjects(IAnimControllerVisitor* pVisitor); // src: client.dll:0x5f9670
};
static_assert(offsetof(C_BaseAnimatingController, m_hLastAnimEventSequence) == 0x3a0, "m_hLastAnimEventSequence");
static_assert(offsetof(C_BaseAnimatingController, m_iv_AnimOpHistory) == 0x3a8, "m_iv_AnimOpHistory");
static_assert(offsetof(C_BaseAnimatingController, m_iv_flPoseParameter) == 0x3f8, "m_iv_flPoseParameter");
static_assert(sizeof(C_BaseAnimatingController) == 1104, "C_BaseAnimatingController size");
