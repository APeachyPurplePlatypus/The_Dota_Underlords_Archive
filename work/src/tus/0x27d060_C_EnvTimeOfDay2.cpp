#include "source2/client_env_time_of_day2.h"
#include "source2/client_props.h"

#include "source2/client_base_entity_ops.h"
#include "source2/interfaces/irenderservice.h"
#include "source2/interfaces/iscenesystem.h"
#include "source2/tier1/convar.h"

extern ConVar timeofday_thinkinterval; // src: str - client.dll:0x0231a0 registers this at 0x114e470

// src: guess - client.dll:0x27b560 interpolates valid scalar and vector channels.
void CTimeOfDayDynamicValues::Interpolate(const CTimeOfDayDynamicValues& target, float fraction) {
    if (!target.m_bUsed) {
        m_bUsed = false;
        return;
    }
    if (!m_bUsed) {
        fraction = 1.0f;
        m_bUsed = true;
    }
    for (int i = 0; i < 16; ++i)
        m_Floats[i] += (target.m_Floats[i] - m_Floats[i]) * fraction;
    for (int i = 0; i < 16; ++i) {
        Vector& value = m_Vectors[i];
        const Vector& end = target.m_Vectors[i];
        value = Vector(value.x + (end.x - value.x) * fraction,
                       value.y + (end.y - value.y) * fraction,
                       value.z + (end.z - value.z) * fraction);
    }
}

// src: guess - slot 9 registers the active entity and initializes its interpolation cache.
void C_EnvTimeOfDay2::v009() {
    C_BaseEntity::v009();
    sm_pTimeOfDay = this;
    for (int i = 0; i < _countof(m_CachedValues); ++i)
        m_CachedValues[i].Interpolate(m_DynamicValues[i], 1.0f);
    m_flCachedTime = m_flTimeLastUpdate;
}

static C_BasePlayer* GetViewPlayer() {
    C_BasePlayer* player = g_pLocalPlayer;
    if (player && (player->GetObserverMode() == 4 || player->GetObserverMode() == 5)) {
        C_BaseEntity* target = player->GetObserverTarget();
        if (target && target->IsPlayer())
            return target->IsPlayer() ? static_cast<C_BasePlayer*>(target) : nullptr;
    }
    return player;
}

static CTimeOfDayDynamicValues& GetSkyValues(C_EnvTimeOfDay2& env) {
    if (auto* player = GetViewPlayer()) {
        int index = player->GetTimeOfDayIndex();
        if (index <= 8 && env.m_CachedValues[index].m_bUsed)
            return env.m_CachedValues[index];
    }
    return env.m_CachedValues[0];
}

// src: guess - client.dll:0x27d280 interpolates the active channels then schedules sky updates.
bool C_EnvTimeOfDay2::v116(int slot) {
    float now = ReadClientFrameTime();
    now -= timeofday_thinkinterval.GetFloat();
    now = now > m_flCachedTime ? now : m_flCachedTime;
    float fraction = 1.0f;
    if (m_flTimeLastUpdate > m_flCachedTime) {
        float t = (now - m_flCachedTime) / (m_flTimeLastUpdate - m_flCachedTime);
        fraction = t < 0.0f ? 0.0f : (t < 1.0f ? t : 1.0f);
    }
    for (int i = 0; i < _countof(m_CachedValues); ++i)
        if (m_DynamicValues[i].m_bUsed)
            m_CachedValues[i].Interpolate(m_DynamicValues[i], fraction);
    m_flCachedTime = now;

    void* world = g_pRenderService->GetDefaultSceneWorld();
    auto& values = GetSkyValues(*this);
    g_pSceneSystem->QueueUpdate([this, slot, &values, world]() {
        UpdateSkyObjects(m_pSkySceneObjects[slot], m_pSkySceneObjects[slot + 1], m_DynamicKeys, values, world);
        auto setMask = [slot](CSceneObject* object) {
            if (object && (((1 << slot) & 15) != 15 || object->m_pExtraData))
                g_pSceneSystem->SetViewMask(object, 1 << slot);
        };
        setMask(m_pSkySceneObjects[slot]);
        setMask(m_pSkySceneObjects[slot + 1]);
    });
    return true;
}
