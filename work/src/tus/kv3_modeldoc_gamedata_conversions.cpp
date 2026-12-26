// src: host.dll:0x28e8f0 (ConvertGameDataFieldTypes)
//      str "break_uniform_burst", "BreakCommand", "GenericGameData", "AnimEvent",
//          "game_class", "game_keys", "event_class", "event_keys" (3-DLL shared KV3 ModelDoc game-data conversion)
// Reconstructed Source 2 Translation Unit: kv3lib/kv3_modeldoc_gamedata_conversions.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/kv3.h"

enum EGameDataContainerType {
    GAMEDATA_BREAK_COMMAND = 0,
    GAMEDATA_GENERIC = 1,
    GAMEDATA_ANIM_EVENT = 2,
};

enum EGameDataFieldType {
    GDFIELD_BOOL = 0,
    GDFIELD_INT = 1,
    GDFIELD_DOUBLE = 2,
    GDFIELD_VECTOR = 3,
    GDFIELD_RESOURCE = 4,
};

struct GameDataFieldConversion_t {
    EGameDataContainerType m_nContainer;
    const char* m_pszClassName;
    CKV3MemberName m_FieldName;
    EGameDataFieldType m_nFieldType;
};

int ConvertGameDataFieldTypes(CKV3FormatConversionContext* pCtx) { // src: host.dll:0x28e8f0 (8373B x3)
    const GameDataFieldConversion_t aConversions[] = {
        { GAMEDATA_BREAK_COMMAND, "break_uniform_burst", "burst_scale", GDFIELD_DOUBLE },
        { GAMEDATA_BREAK_COMMAND, "break_uniform_burst", "burst_randomize", GDFIELD_DOUBLE },
        { GAMEDATA_BREAK_COMMAND, "break_create_joint_revolute", "anchor_position", GDFIELD_VECTOR },
        { GAMEDATA_BREAK_COMMAND, "break_create_joint_revolute", "anchor_angles", GDFIELD_VECTOR },
        { GAMEDATA_BREAK_COMMAND, "break_create_joint_revolute", "friction", GDFIELD_DOUBLE },
        { GAMEDATA_BREAK_COMMAND, "break_create_joint_revolute", "enable_limit", GDFIELD_BOOL },
        { GAMEDATA_BREAK_COMMAND, "break_create_joint_revolute", "min_angle", GDFIELD_DOUBLE },
        { GAMEDATA_BREAK_COMMAND, "break_create_joint_revolute", "max_angle", GDFIELD_DOUBLE },
        { GAMEDATA_BREAK_COMMAND, "create_particle", "name", GDFIELD_RESOURCE },
        { GAMEDATA_BREAK_COMMAND, "create_particle", "attachment_offset", GDFIELD_VECTOR },
        { GAMEDATA_GENERIC, "physgun_interactions", "preferred_carryangles", GDFIELD_VECTOR },
        { GAMEDATA_GENERIC, "prop_data", "blockLOS", GDFIELD_BOOL },
        { GAMEDATA_GENERIC, "prop_data", "AIWalkable", GDFIELD_BOOL },
        { GAMEDATA_GENERIC, "prop_data", "allowstatic", GDFIELD_BOOL },
        { GAMEDATA_GENERIC, "prop_data", "dmg.bullets", GDFIELD_DOUBLE },
        { GAMEDATA_GENERIC, "prop_data", "dmg.club", GDFIELD_DOUBLE },
        { GAMEDATA_GENERIC, "prop_data", "dmg.explosive", GDFIELD_DOUBLE },
        { GAMEDATA_GENERIC, "prop_data", "dmg.fire", GDFIELD_DOUBLE },
        { GAMEDATA_GENERIC, "prop_data", "health", GDFIELD_DOUBLE },
        { GAMEDATA_GENERIC, "prop_data", "explosive_damage", GDFIELD_DOUBLE },
        { GAMEDATA_GENERIC, "prop_data", "explosive_radius", GDFIELD_DOUBLE },
        { GAMEDATA_GENERIC, "prop_data", "explosion_delay", GDFIELD_DOUBLE },
        { GAMEDATA_GENERIC, "prop_data", "glow", GDFIELD_BOOL },
        { GAMEDATA_GENERIC, "prop_data", "breakable_count", GDFIELD_INT },
        { GAMEDATA_GENERIC, "prop_data", "spawn_motion_disabled", GDFIELD_BOOL },
        { GAMEDATA_GENERIC, "nav_data", "nav_attribute_avoid", GDFIELD_BOOL },
        { GAMEDATA_GENERIC, "eye", "radius", GDFIELD_DOUBLE },
        { GAMEDATA_GENERIC, "eye", "yaw", GDFIELD_DOUBLE },
        { GAMEDATA_GENERIC, "cable", "width", GDFIELD_DOUBLE },
        { GAMEDATA_GENERIC, "cable", "material", GDFIELD_RESOURCE },
        { GAMEDATA_GENERIC, "cable", "numsegments", GDFIELD_INT },
        { GAMEDATA_GENERIC, "cable", "gravity", GDFIELD_BOOL },
        { GAMEDATA_GENERIC, "cable", "length", GDFIELD_INT },
        { GAMEDATA_GENERIC, "cable", "texturescale", GDFIELD_DOUBLE },
        { GAMEDATA_GENERIC, "particle", "name", GDFIELD_RESOURCE },
        { GAMEDATA_GENERIC, "particle", "attachment_offset", GDFIELD_VECTOR },
        { GAMEDATA_GENERIC, "dynamic_interaction", "origin_relative", GDFIELD_VECTOR },
        { GAMEDATA_GENERIC, "dynamic_interaction", "origin_max_delta", GDFIELD_DOUBLE },
        { GAMEDATA_GENERIC, "dynamic_interaction", "test_angles_relative", GDFIELD_BOOL },
        { GAMEDATA_GENERIC, "dynamic_interaction", "angles_relative", GDFIELD_VECTOR },
        { GAMEDATA_GENERIC, "dynamic_interaction", "loop_in_action", GDFIELD_BOOL },
        { GAMEDATA_GENERIC, "dynamic_interaction", "loop_break_on_damage", GDFIELD_BOOL },
        { GAMEDATA_GENERIC, "dynamic_interaction", "loop_break_on_flashlight", GDFIELD_BOOL },
        { GAMEDATA_GENERIC, "dynamic_interaction", "delay", GDFIELD_DOUBLE },
        { GAMEDATA_ANIM_EVENT, "AE_CL_BODYGROUP_SET_VALUE", "value", GDFIELD_INT },
        { GAMEDATA_ANIM_EVENT, "AE_CL_CREATE_PARTICLE_EFFECT", "name", GDFIELD_RESOURCE },
        { GAMEDATA_ANIM_EVENT, "AE_CL_CREATE_PARTICLE_EFFECT", "stop_on_seq_change", GDFIELD_BOOL },
        { GAMEDATA_ANIM_EVENT, "AE_CL_CREATE_PARTICLE_EFFECT", "stop_immediately", GDFIELD_BOOL },
        { GAMEDATA_ANIM_EVENT, "AE_CL_STOP_PARTICLE_EFFECT", "name", GDFIELD_RESOURCE },
        { GAMEDATA_ANIM_EVENT, "AE_CL_STOP_PARTICLE_EFFECT", "stop_instantly", GDFIELD_BOOL },
        { GAMEDATA_ANIM_EVENT, "AE_CL_STOP_PARTICLE_EFFECT", "play_endcap", GDFIELD_BOOL },
        { GAMEDATA_ANIM_EVENT, "AE_CL_ADD_PARTICLE_EFFECT_CP", "name", GDFIELD_RESOURCE },
        { GAMEDATA_ANIM_EVENT, "AE_CL_ADD_PARTICLE_EFFECT_CP", "control_point", GDFIELD_INT },
        { GAMEDATA_ANIM_EVENT, "AE_CL_PLAYSOUND_LOOPING", "emitFromWorld", GDFIELD_BOOL },
        { GAMEDATA_ANIM_EVENT, "AE_IK_SET_LOCK_ROTATION_ALPHA", "lockRotationAlpha", GDFIELD_DOUBLE },
        { GAMEDATA_ANIM_EVENT, "AE_SCRIPT_EVENT_FIREEVENT", "eventindex", GDFIELD_INT },
        { GAMEDATA_ANIM_EVENT, "AE_CL_CREATE_PARTICLE_EFFECT_CFG", "name", GDFIELD_RESOURCE },
        { GAMEDATA_ANIM_EVENT, "AE_CL_CREATE_PARTICLE_EFFECT_CFG", "stop_on_seq_change", GDFIELD_BOOL },
        { GAMEDATA_ANIM_EVENT, "AE_CL_CREATE_PARTICLE_EFFECT_CFG", "stop_immediately", GDFIELD_BOOL },
        { GAMEDATA_ANIM_EVENT, "AE_NPC_BECOME_TEMPORARY_RAGDOLL", "auto_unragdoll_duration", GDFIELD_DOUBLE },
        { GAMEDATA_ANIM_EVENT, "AE_NPC_BECOME_TEMPORARY_RAGDOLL", "invert_orientation", GDFIELD_BOOL },
        { GAMEDATA_ANIM_EVENT, "AE_NPC_HURT_INTERACTION_PARTNER", "hurt_me", GDFIELD_BOOL },
        { GAMEDATA_ANIM_EVENT, "AE_NPC_HURT_INTERACTION_PARTNER", "hurt_them", GDFIELD_BOOL },
        { GAMEDATA_ANIM_EVENT, "AE_NPC_HURT_INTERACTION_PARTNER", "damage", GDFIELD_INT },
        { GAMEDATA_ANIM_EVENT, "AE_ZOMBIE_POPHEADCRAB", "speed", GDFIELD_INT },
        { GAMEDATA_ANIM_EVENT, "AE_BLIND_ZOMBIE_SNIFF", "last_sniff", GDFIELD_BOOL },
        { GAMEDATA_ANIM_EVENT, "AE_HIDE_WEAPON", "duration", GDFIELD_DOUBLE },
        { GAMEDATA_ANIM_EVENT, "AE_SV_DUSTTRAIL", "duration", GDFIELD_DOUBLE },
        { GAMEDATA_ANIM_EVENT, "AE_SV_DUSTTRAIL", "size", GDFIELD_DOUBLE },
        { GAMEDATA_ANIM_EVENT, "AE_DOTA_SUPPRESS_CONSTANT_LAYER", "suppress", GDFIELD_BOOL },
        { GAMEDATA_ANIM_EVENT, "AE_NPC_WEAPON_FIRE", "secondary", GDFIELD_BOOL },
        { GAMEDATA_ANIM_EVENT, "AE_NPC_WEAPON_SET_SEQUENCE_NUMBER", "sequence_number", GDFIELD_INT },
        { GAMEDATA_ANIM_EVENT, "AE_NPC_SET_INTERACTION_CANTDIE", "cantdie", GDFIELD_BOOL },
        { GAMEDATA_ANIM_EVENT, "AE_ZOMBIE_TOGGLE_HEAD", "headtype", GDFIELD_INT },
        { GAMEDATA_ANIM_EVENT, "AE_VORTIGAUNT_START_HEAL_GLOW", "handindex", GDFIELD_INT },
        { GAMEDATA_ANIM_EVENT, "AE_VORTIGAUNT_START_HURT_GLOW", "handindex", GDFIELD_INT },
        { GAMEDATA_ANIM_EVENT, "AE_VORTIGAUNT_ZAP_POWERUP", "handindex", GDFIELD_INT },
        { GAMEDATA_ANIM_EVENT, "AE_VORTIGAUNT_ZAP_SHOOT", "handindex", GDFIELD_INT },
        { GAMEDATA_ANIM_EVENT, "AE_PASSENGER_PHYSICS_PUSH", "force", GDFIELD_DOUBLE },
        { GAMEDATA_ANIM_EVENT, "AE_MELEE_DAMAGE", "yaw_start", GDFIELD_DOUBLE },
        { GAMEDATA_ANIM_EVENT, "AE_MELEE_DAMAGE", "yaw_end", GDFIELD_DOUBLE },
        { GAMEDATA_ANIM_EVENT, "AE_CL_CREATE_PARTICLE_BRASS", "name", GDFIELD_RESOURCE },
        { GAMEDATA_ANIM_EVENT, "AE_IK_ALLOW_PLANE_TILT_NORMAL_UPDATES", "bUpdate", GDFIELD_BOOL },
        { GAMEDATA_ANIM_EVENT, "AE_IK_SET_MASTER_BLEND_AMOUNT", "blendamount", GDFIELD_DOUBLE },
        { GAMEDATA_ANIM_EVENT, "AE_IK_SET_CHAIN_BLEND_AMOUNT", "blendamount", GDFIELD_DOUBLE },
        { GAMEDATA_ANIM_EVENT, "AE_ACTION_SET_TURN_RATE_SCALE", "turn_rate", GDFIELD_DOUBLE },
    };

    for (CKV3TreeIterator it(pCtx->m_pRoot); it.IsValid(); it.Advance()) {
        KeyValues3* pKV = it.Current();
        for (const GameDataFieldConversion_t& conv : aConversions) {
            KeyValues3* pField = nullptr;
            if (conv.m_nContainer == GAMEDATA_BREAK_COMMAND || conv.m_nContainer == GAMEDATA_GENERIC) {
                if (conv.m_nContainer == GAMEDATA_BREAK_COMMAND) {
                    if (!IsKV3ObjectOfClass(pKV, "BreakCommand")) {
                        continue;
                    }
                } else {
                    if (!IsKV3ObjectOfClass(pKV, "GenericGameData")) {
                        continue;
                    }
                }
                const char* pszGameClass = pKV->GetMemberStringRaw(CKV3MemberName(0x7c2698d5u, "game_class"), "");
                if (strcmp(pszGameClass, conv.m_pszClassName) != 0) {
                    continue;
                }
                KeyValues3* pKeys = pKV->FindMemberStatic(0xbfad98c0u, "game_keys");
                if (!pKeys) {
                    continue;
                }
                pField = pKeys->FindMemberVal(conv.m_FieldName);
            } else {
                if (!IsKV3ObjectOfClass(pKV, "AnimEvent")) {
                    continue;
                }
                const char* pszEventClass = pKV->GetMemberStringRaw(CKV3MemberName(0x6587a674u, "event_class"), "");
                if (strcmp(pszEventClass, conv.m_pszClassName) != 0) {
                    continue;
                }
                KeyValues3* pKeys = pKV->FindMemberStatic(0x6f6bde18u, "event_keys");
                if (!pKeys) {
                    continue;
                }
                pField = pKeys->FindMemberVal(conv.m_FieldName);
            }

            if (!pField) {
                continue;
            }
            CUtlStringKV3 sVal;
            pField->GetString(&sVal);
            pField->SetToNull();
            switch (conv.m_nFieldType) {
            case GDFIELD_BOOL:
                pField->SetBoolFromString(sVal.Get());
                break;
            case GDFIELD_INT:
                pField->SetIntFromString(sVal.Get());
                break;
            case GDFIELD_DOUBLE:
                pField->SetDoubleFromString(sVal.Get());
                break;
            case GDFIELD_VECTOR:
                pField->SetFloatArrayFromString(3, sVal.Get());
                break;
            case GDFIELD_RESOURCE:
                pField->SetStringResource(sVal.Get());
                break;
            default:
                pField->SetString(sVal.Get());
                break;
            }
        }
    }

    return 1;
}
