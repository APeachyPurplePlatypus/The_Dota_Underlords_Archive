#pragma once
// src: RTTI & datamap (CLogicCollisionPair, CSceneEntity, CTargetChangeGravity in server.dll);
//      schema (work/schemas/server.dll.json: CTargetChangeGravity 0x448 [2 fields], base CPointEntity 0x440);
//      str ("No parameter provided to Input DisableCollisionsWith in logic_collision_pair %s. Ignoring.\n",
//           "%s : canceled via player death\n",
//           "%s : canceled via input\n",
//           "%s : canceled via input at interrupt point\n");
//      imp (tier0.dll!?DevWarning@@YAXPEBDZZ);
//      reads frozen work/include/source2/ headers read-only.
// Standalone Source 2 server collision-pair, scene-entity & target-gravity input handlers header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entity_input_ops.h"
#include "source2/server_entity_world_leaves.h"

__declspec(dllimport) void DevWarning(const char* pMsg, ...);

namespace ServerEntityIOHeavyDetail {

const char* CollisionPairIdentityDebugName(CEntityIdentity* pId);       // src: server.dll:0xb155d0
void SceneEntityDeathLog(const char* pszFmt, const char* pszSceneFile); // src: server.dll:0x936ed0

} // namespace ServerEntityIOHeavyDetail

// ---- 1. CSceneEntityDeathOps (inherits frozen CSceneEntity, ZERO new fields) ----
class CSceneEntityDeathOps : public CSceneEntity {
public:
    void InputCancel();                 // server.dll:0x93e350 (60 B)
    void InputScriptPlayerDeath();      // server.dll:0x93e390 (75 B)
    void InputCancelAtNextInterrupt();  // server.dll:0x93e3e0 (82 B)
};
static_assert(sizeof(CSceneEntityDeathOps) == sizeof(CSceneEntity), "CSceneEntityDeathOps size");

// ---- 2. CLogicCollisionPairDisableOps (inherits frozen CLogicCollisionPairOps, ZERO new fields) ----
class CLogicCollisionPairDisableOps : public CLogicCollisionPairOps {
public:
    void InputDisableCollisionsWith(inputdata_t& inputdata); // server.dll:0x8882e0 (190 B)
};
static_assert(sizeof(CLogicCollisionPairDisableOps) == sizeof(CLogicCollisionPairOps), "CLogicCollisionPairDisableOps size");

// ---- 3. CTargetChangeGravityChangeOps (schema server.dll.json CTargetChangeGravity: sizeof 0x448, 2 fields, base CPointEntity 0x440) ----
class CTargetChangeGravityChangeOps : public CPointEntity {
public:
    void InputChangeGrav(inputdata_t& inputdata); // server.dll:0x811310 (90 B, exact-refs)

    int32_t m_iGravity; // +0x440 (schema)
    int32_t m_iOldGrav; // +0x444 (schema)
};
static_assert(offsetof(CTargetChangeGravityChangeOps, m_iGravity) == 0x440, "CTargetChangeGravityChangeOps::m_iGravity");
static_assert(offsetof(CTargetChangeGravityChangeOps, m_iOldGrav) == 0x444, "CTargetChangeGravityChangeOps::m_iOldGrav");
static_assert(sizeof(CTargetChangeGravityChangeOps) == 0x448, "CTargetChangeGravityChangeOps size");
