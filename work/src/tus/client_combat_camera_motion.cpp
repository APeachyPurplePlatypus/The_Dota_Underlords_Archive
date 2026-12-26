// src: disasm; client.dll:0x671d50 (600 B) + client.dll:0x671fb0 (892 B), /GL --protobuf-obj dac_gamemessages
#define SOURCE2_NO_GLOBAL_DELETE
#define PANORAMA_GAME_INLINE_NEW
#include <float.h>
#include <stdint.h>
#include "source2/tier0_memalloc.h"
#include "source2/tier1/convar.h"
#include "source2/mathlib/vector.h"
#include "dac_gamemessages.pb.h"

extern ConVar dac_gameplay_camera_min_solitary_alive_for_motion; // src: str "dac_gameplay_camera_min_solitary_alive_for_motion" (client.dll:0x11558d0)

// src: guess - searches combat events backwards within 1s of flDeathTime for last attack on target (client.dll:0x671d50, 600 B)
bool FindLastAttackEvent(
    const CMsgRoundCombat& msgCombat,
    const uint32_t& unTargetEntIndex,
    const float& flDeathTime,
    uint32_t& unOutAttackerEntIndex,
    float& flOutAttackTime)
{
    unOutAttackerEntIndex = 0;
    for (int i = msgCombat.events_size() - 1; i > 0; --i) {
        CMsgCombatEvent event = msgCombat.events(i);
        if (event.event_time() < flDeathTime - 1.0f) {
            return false;
        }
        if (event.details_case() == CMsgCombatEvent::kDetailsDeath) {
            if (event.source_entindex() == unOutAttackerEntIndex) {
                return false;
            }
        } else if (event.details_case() == CMsgCombatEvent::kDetailsAttack) {
            if (unTargetEntIndex == 0 || event.target_entindex() == unTargetEntIndex) {
                unOutAttackerEntIndex = event.source_entindex();
                flOutAttackTime = event.event_time();
                return true;
            }
        }
    }
    return false;
}

// src: guess - finds solitary final combat death, attacker, timestamps, and positions for combat camera motion (client.dll:0x671fb0, 892 B)
bool FindFinalKillForCameraMotion(
    const CMsgRoundCombat& msgCombat,
    uint32_t& unOutVictimEntIndex,
    float& flOutDeathTime,
    uint32_t& unOutAttackerEntIndex,
    float& flOutAttackTime,
    Vector& outVictimPos,
    Vector& outAttackerPos)
{
    auto FindUnitPositionAtTime = [&msgCombat](uint32_t unEntIndex, float flTime, Vector& outPos) -> bool {
        for (int i = msgCombat.snapshots_size() - 1; i > 0; --i) {
            const CMsgCombatSnapshot& snapshot = msgCombat.snapshots(i);
            if (snapshot.has_snapshot_time() && snapshot.snapshot_time() < flTime) {
                for (int j = 0; j < snapshot.units_size(); ++j) {
                    const CMsgUnitSnapshot& unit = snapshot.units(j);
                    if (unit.has_entindex() && unit.entindex() == unEntIndex && unit.has_position()) {
                        const CMsgUnitPositionAndFacing& pos = unit.position();
                        outPos.x = pos.x();
                        outPos.y = pos.y();
                        outPos.z = pos.z();
                        return true;
                    }
                }
            }
        }
        return false;
    };

    bool bFound = false;
    for (int i = msgCombat.events_size() - 1; i > 0; --i) {
        CMsgCombatEvent event = msgCombat.events(i);
        if (event.details_case() == CMsgCombatEvent::kDetailsDeath) {
            if (bFound) {
                return event.event_time() < flOutDeathTime - dac_gameplay_camera_min_solitary_alive_for_motion.GetFloat();
            }
            unOutVictimEntIndex = event.source_entindex();
            unOutAttackerEntIndex = 0;
            flOutDeathTime = event.event_time();
            flOutAttackTime = FLT_MAX;
            if (FindLastAttackEvent(msgCombat, unOutVictimEntIndex, flOutDeathTime, unOutAttackerEntIndex, flOutAttackTime)) {
                if (FindUnitPositionAtTime(unOutVictimEntIndex, flOutDeathTime, outVictimPos)) {
                    bFound = FindUnitPositionAtTime(unOutAttackerEntIndex, flOutAttackTime, outAttackerPos);
                }
            }
        }
    }
    return bFound;
}
