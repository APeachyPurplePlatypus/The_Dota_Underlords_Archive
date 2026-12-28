#pragma once
// Networked Vector / QAngle members of server classes (public Source SDK networkvar.h CNetworkVector / CNetworkQAngle).
// src: constructors server.dll:0xa6f590 (CDevtestHierarchy), 0x3c83f0 (CEnvVolumetricFogController),
//      0x3a3400 (CEffectData), and CGameMovement::DecayPunchAngle (0x852820).
// The client's form without the notification is in client_networkvar.h; no source can use both.
#include <stddef.h>

#include "mathlib/vector.h"
#include "networkvar.h"

bool operator!=(const QAngle& a, const QAngle& b); // src: server.dll:0xb4970, the same body as Vector::operator!=

// guess: a networked vector with an initial value is zeroed and then assigned (server.dll:0xa6f590); public Source SDK networkvar.h
template <class Changer>
class CNetworkVectorBase {
public:
    CNetworkVectorBase() { m_Value.x = m_Value.y = m_Value.z = 0.0f; }
    CNetworkVectorBase(float ix, float iy, float iz) : CNetworkVectorBase() { Init(ix, iy, iz); }

    void Init(float ix = 0.0f, float iy = 0.0f, float iz = 0.0f) {
        if (m_Value != Vector(ix, iy, iz)) {
            Changer::NetworkStateChanged(this);
            m_Value = Vector(ix, iy, iz);
        }
    }

    // By value, as public Source SDK CNetworkVarBase::Set: server.dll:0x91fe80 copies the new value before the comparison.
    const Vector& Set(const Vector val) {
        if (m_Value != val) {
            Changer::NetworkStateChanged(this);
            m_Value = val;
        }
        return m_Value;
    }
    const Vector& operator=(const Vector& val) { return Set(val); }
    const Vector& operator=(const CNetworkVectorBase<Changer>& val) { return Set(val.m_Value); }
    operator const Vector&() const { return m_Value; }
    const Vector& Get() const { return m_Value; }
    Vector& GetForModify() {
        Changer::NetworkStateChanged(this);
        return m_Value;
    }

    Vector m_Value;
};

template <class Changer>
class CNetworkQAngleBase {
public:
    CNetworkQAngleBase() { m_Value.Init(); }
    CNetworkQAngleBase(float ix, float iy, float iz) : CNetworkQAngleBase() { Init(ix, iy, iz); }

    void Init(float ix = 0.0f, float iy = 0.0f, float iz = 0.0f) {
        if (m_Value != QAngle(ix, iy, iz)) {
            Changer::NetworkStateChanged(this);
            m_Value.Init(ix, iy, iz);
        }
    }

    const QAngle& Set(const QAngle val) {
        if (m_Value != val) {
            Changer::NetworkStateChanged(this);
            m_Value = val;
        }
        return m_Value;
    }
    const QAngle& operator=(const QAngle& val) { return Set(val); }
    const QAngle& operator=(const CNetworkQAngleBase<Changer>& val) { return Set(val.m_Value); }
    operator const QAngle&() const { return m_Value; }
    const QAngle& Get() const { return m_Value; }
    QAngle& GetForModify() {
        Changer::NetworkStateChanged(this);
        return m_Value;
    }

    QAngle m_Value;
};

#define CNetworkVector(name)                                                                                      \
    class NetworkVar_##name {                                                                                     \
    public:                                                                                                       \
        static void NetworkStateChanged(void* pVar) {                                                             \
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, name), ChangeAccessorFieldPathIndex_t()); \
        }                                                                                                         \
    };                                                                                                            \
    CNetworkVectorBase<NetworkVar_##name> name

#define CNetworkQAngle(name)                                                                                      \
    class NetworkVar_##name {                                                                                     \
    public:                                                                                                       \
        static void NetworkStateChanged(void* pVar) {                                                             \
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, name), ChangeAccessorFieldPathIndex_t()); \
        }                                                                                                         \
    };                                                                                                            \
    CNetworkQAngleBase<NetworkVar_##name> name
