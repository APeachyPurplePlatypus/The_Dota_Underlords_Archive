#include "source2/client_animating_spawn.h"

// src: guess - C_BaseAnimating slot 7, loads model hand_pose_list after spawning.
void C_BaseAnimating::SpawnFromKeyValues(CEntityKeyValues* keys)
{
    // guess: the model flag requests the SDK EF_NOSHADOW effect.
    constexpr uint32_t modelNoShadow = 1u << 17;
    constexpr uint32_t effectNoShadow = 1u << 4;
    CEntityInstance_Spawn(this, keys);
    Spawn(keys);
    if (GetModelPtr() && (GetModelFlags(GetModelPtr()) & modelNoShadow))
        AddEffects(effectNoShadow);

    CStudioHdr* model = GetModelPtr();
    if (!model)
        return;
    KeyValues3* poses = FindModelKeyValues(model, "hand_pose_list");
    if (!poses)
        return;

    const CKV3MemberName originLeft("origin_left"), originRight("origin_right");
    const CKV3MemberName extentLeft("extent_origin_left"), extentRight("extent_origin_right");
    const CKV3MemberName minLeft("extent_origin_min_left"), minRight("extent_origin_min_right");
    // The model registers the pivot keys even though it never reads their values here.
    const CKV3MemberName pivotLeft("pivot_origin_left"), pivotRight("pivot_origin_right");
    const CKV3MemberName anglesLeft("angles_left"), anglesRight("angles_right");
    const CKV3MemberName pivotMin("pivot_min"), pivotMax("pivot_max");
    // Each literal carries its precomputed KV3 member hash.
    const CKV3MemberName fingers[] = {
        {0x9485aa68, "finger_thumb"}, {0xdcee3985, "finger_index"},
        {0xb1c3641a, "finger_middle"}, {0x4d82d854, "finger_ring"}, {0xf89bffd3, "finger_pinky"}
    };

    const int count = poses->GetArrayElementCount();
    for (int i = 0; i < count; ++i) {
        handposepair_t& pose = m_HandPoses[m_HandPoses.AddToTail()];
        KeyValues3* entry = poses->GetArrayElementChecked(i);
        pose.m_bHasExtent = entry->GetMemberBool({0x19c57af5, "has_extent"}, false);
        pose.m_bHasRotation = entry->GetMemberBool({0x08cd1881, "has_rotation"}, false);
        pose.m_bAllowFlip = entry->GetMemberBool({0x6f965681, "allow_flip"}, false);
        pose.m_bConformFingers = entry->GetMemberBool({0xd806b72f, "conform_fingers"}, false);
        pose.m_flPivotMin = entry->GetMemberFloat({0xd3aa19f3, "pivot_min"}, 0.0f);
        pose.m_flPivotMax = entry->GetMemberFloat({0x9cbf7f0c, "pivot_max"}, 0.0f);
        pose.m_flRotateMin = entry->GetMemberFloat({0xc2d7f30b, "rotation_min"}, 0.0f);
        pose.m_flRotateMax = entry->GetMemberFloat({0xe12c5cf1, "rotation_max"}, 0.0f);

        enum SpecialPose { Legacy = -1, Squeezable = 1, SqueezeTarget, EntityData };
        int type = entry->GetMemberInt({0x0d496039, "pose_special_type"}, Legacy);
        if (type >= 0) {
            pose.m_bSqueezable = false;
            pose.m_bSqueezeTarget = false;
            pose.m_bHandPoseEntityData = false;
            switch (type) {
            case Squeezable: pose.m_bSqueezable = true; break;
            case SqueezeTarget: pose.m_bSqueezeTarget = true; break;
            case EntityData: pose.m_bHandPoseEntityData = true; break;
            }
        } else {
            pose.m_bSqueezable = entry->GetMemberBool({0x8899db90, "squeezable"}, false);
            pose.m_bSqueezeTarget = entry->GetMemberBool({0x772f5ac7, "squeeze_target"}, false);
            pose.m_bHandPoseEntityData = false;
        }

        pose.m_vRotationAxisEndpoints[0] = entry->GetMemberVector({0xaf4bce13, "rotation_axis0"}, g_defaultHandOrigin);
        pose.m_vRotationAxisEndpoints[1] = entry->GetMemberVector({0x06675eb4, "rotation_axis1"}, g_defaultHandOrigin);
        for (int finger = 0; finger < static_cast<int>(_countof(fingers)); ++finger)
            pose.m_flHandPoseParams[finger] = entry->GetMemberFloat(CKV3MemberName(fingers[finger]), 0.0f);

        enum Hand { Right, Left, HandCount };
        for (int hand = Right; hand < HandCount; ++hand) {
            Vector origin = entry->GetMemberVector(CKV3MemberName(hand == Left ? originLeft : originRight), g_defaultHandOrigin);
            QAngle angles = entry->GetMemberQAngle(CKV3MemberName(hand == Left ? anglesLeft : anglesRight), g_defaultHandAngles);
            AngleMatrix(angles, origin, pose.m_matHandOffset[hand]);
            pose.m_vMaxExtentOrigin[hand] = entry->GetMemberVector(CKV3MemberName(hand == Left ? extentLeft : extentRight), g_defaultHandOrigin);
            pose.m_vMinExtentOrigin[hand] = entry->GetMemberVector(CKV3MemberName(hand == Left ? minLeft : minRight), origin);
        }

        pose.m_poseSequenceName = AllocPooledString(entry->GetMemberStringRaw({0xe2ff0dc6, "sequence"}, ""));
        pose.m_nUseRange = static_cast<int>(entry->GetMemberFloat({0x89ed47a6, "max_distance"}, 0.0f));
        pose.m_bGlobal = false;
        constexpr float defaultUseAnglesRange = 0.9f;
        pose.m_flUseAnglesRange = defaultUseAnglesRange;
    }
}
