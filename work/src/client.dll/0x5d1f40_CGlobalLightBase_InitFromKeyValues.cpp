#include "source2/client_global_light.h"
#include "source2/client_info_visibility_box.h"
#include "source2/mathlib/vector_inlines.h"

static Vector ReadLightOrigin(CEntityKeyValues* keys, uint32_t originKey) {
    const auto& entry = GetEntityKeyValue(keys, originKey);
    Vector origin;
    if (entry.m_nType != 0 && EntityKeyValueToVector(&entry, &origin))
        return origin;
    return vec3_origin;
}

static QAngle ReadLightAngles(CEntityKeyValues* keys, uint32_t anglesKey) {
    const QAngle angles = keys->GetQAngle(anglesKey, vec3_angle);
    return angles;
}

static Vector LightDirection(const QAngle& angles) {
    Vector direction;
    AngleVectors(angles, &direction, nullptr, nullptr);
    return direction;
}

static Vector ShadowDirection(const QAngle& angles) {
    constexpr float minimumComponent = 0.001f;
    Vector direction = LightDirection(angles);
    if (fabsf(direction.x) < minimumComponent)
        direction.x = minimumComponent;
    if (fabsf(direction.y) < minimumComponent)
        direction.y = minimumComponent;
    if (fabsf(direction.z) < minimumComponent)
        direction.z = minimumComponent;
    Vector normalized = direction;
    normalized.NormalizeInPlace();
    return normalized;
}

// src: guess - client.dll:0x5d1f40, called from C_GlobalLight::SpawnFromKeyValues. Key names follow the schema fields.
void CGlobalLightBase::InitFromKeyValues(CEntityKeyValues* keys) {
    constexpr uint32_t originKey = 0xe4200216;
    constexpr uint32_t anglesKey = 0xba98dacf;
    constexpr uint32_t ambientKey = 0x162a0557;
    constexpr uint32_t specularKey = 0x3ee6bc12;
    constexpr uint32_t cloud1Key = 0x10101060;
    constexpr uint32_t cloud2Key = 0x94646650;
    constexpr uint32_t ambientColor3Key = 0xae7dc1b1;
    constexpr float radiansPerDegree = 0.01745329238474369f;

    if (keys->HasKey(originKey))
        m_SpotLightOrigin = ReadLightOrigin(keys, originKey);
    if (keys->HasKey(anglesKey)) {
        m_SpotLightAngles = ReadLightAngles(keys, anglesKey);
        m_ShadowDirection = ShadowDirection(m_SpotLightAngles);
    }
    if (keys->HasKey(ambientKey)) {
        const QAngle angles = ReadLightAngles(keys, ambientKey);
        m_AmbientDirection = LightDirection(angles);
    }
    if (keys->HasKey(specularKey)) {
        const QAngle angles = ReadLightAngles(keys, specularKey);
        m_SpecularDirection = LightDirection(angles);
    }
    if (keys->HasKey(cloud1Key)) {
        const QAngle angles = ReadLightAngles(keys, cloud1Key);
        m_flCloud1Direction = angles.y * radiansPerDegree;
    }
    if (keys->HasKey(cloud2Key)) {
        const QAngle angles = ReadLightAngles(keys, cloud2Key);
        m_flCloud2Direction = angles.y * radiansPerDegree;
    }
    if (!keys->HasKey(ambientColor3Key))
        m_AmbientColor3 = m_AmbientColor2;
}
