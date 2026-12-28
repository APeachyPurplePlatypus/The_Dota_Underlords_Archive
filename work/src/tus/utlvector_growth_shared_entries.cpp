// src: disasm & schema callers for shared game-area CUtlVector<T>::InsertMultipleBefore instantiations:
//   1. AnimGraphActiveSequence_t: server.dll:0x720e30 / client.dll:0x615f20 (323 B x2 = 646 B;
//      called by CBaseAnimatingController::UpdateAnimGraph server.dll:0x6fc056 / client.dll:0x5f619b
//      on the 0x10-byte vector returned by IAnimGraph slot +0xc8)
//   2. PostDataUpdateEntry_t (PostDataUpdateInfo_t): server.dll:0x3df0f0 / client.dll:0xa56870 (321 B x2 = 642 B;
//      called by CDamageComponent schema copy server.dll:0x3dc398 and CEntitySystem::QueuePostDataUpdates client.dll:0xa59679)
//   3. CQuantizedFloat: server.dll:0x772430 / client.dll:0x72a6c0 (487 B x2 = 974 B;
//      called by CRestore quantized-float array restore server.dll:0x73eb40 @ 0x73ede4)
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/tier1/utlvector.h"

// guess: type name; 0x10-byte active-sequence record returned by IAnimGraph slot +0xc8 (server.dll:0x6fc02f, 0x6fc7c6,
// 0x6fe142, 0x700267 -> StudioModelGetSequenceBounds 0xb9ef40; client.dll:0x5f6174, 0x5f8eda, 0x5fba43).
// Every caller in server.dll and client.dll reads only HSequence (+0x00, init -1 in 0x720f58) and strides by 0x10;
// +0x04..+0x0f is populated externally inside animationsystem.dll and never dereferenced in server.dll/client.dll.
struct AnimGraphActiveSequence_t {
    int32_t m_hSequence;      // +0x00 (HSequence; passed to StudioModelGetSequenceBounds server.dll:0xb9ef40)
    uint8_t m_Opaque04[0x0c]; // +0x04 // RULE-EXCEPTION: filler-member, populated in animationsystem.dll; unreferenced in server/client.dll

    AnimGraphActiveSequence_t() : m_hSequence(-1) {}
};
static_assert(sizeof(AnimGraphActiveSequence_t) == 0x10, "AnimGraphActiveSequence_t size");

// Reuses canonical PostDataUpdateInfo_t (entity_common.h:228-232) with default initialization of m_pIdentity (+0x00)
// matching server.dll:0x3df219 / client.dll:0xa56999 (zero edit to entity_common.h's 3,022 consumers).
struct PostDataUpdateEntry_t : public PostDataUpdateInfo_t {
    PostDataUpdateEntry_t() { m_pIdentity = nullptr; }
};
static_assert(sizeof(PostDataUpdateEntry_t) == 0x10, "PostDataUpdateEntry_t size");

// guess: name; 8-byte unnamed quantized float restored in CRestore (server.dll:0x73eb40 @ 0x73ede4, 0x772578..0x772583)
struct CQuantizedFloat {
    float m_flValue;     // +0x00
    uint16_t m_nEncoder; // +0x04
    bool m_bRegistered;  // +0x06

    CQuantizedFloat() : m_flValue(0.0f), m_nEncoder(0xffff), m_bRegistered(false) {}
};
static_assert(offsetof(CQuantizedFloat, m_nEncoder) == 0x04, "CQuantizedFloat::m_nEncoder");
static_assert(offsetof(CQuantizedFloat, m_bRegistered) == 0x06, "CQuantizedFloat::m_bRegistered");
static_assert(sizeof(CQuantizedFloat) == 0x08, "CQuantizedFloat size");

template int CUtlVector<AnimGraphActiveSequence_t>::InsertMultipleBefore(int, int);
template int CUtlVector<PostDataUpdateEntry_t>::InsertMultipleBefore(int, int);
template int CUtlVector<CQuantizedFloat>::InsertMultipleBefore(int, int);
