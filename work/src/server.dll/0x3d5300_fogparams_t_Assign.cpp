// src: RTTI (.?AUfogparams_t@@), schema fogparams_t (sizeof 0x60), public Source SDK playernet_vars.h
// server.dll:0x3d5300 (875 B) - fogparams_t::operator=
// server.dll:0x3d5670 (910 B) - fogparams_t::fogparams_t
// Note: local CNetworkFogVectorBase / CNetworkFogColor32Base are kept because server_networkvector.h passes
// Vector by value in Set() (breaking 0x3d5300) and network_color32.h pulls in client_entities.h's fogparams_t.

#include <stddef.h>
#include <stdint.h>
#define GAME_DLL
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/mathlib/vector.h"
#include "source2/networkvar.h"

struct FogColor32_t {
    union {
        struct {
            uint8_t r, g, b, a;
        };
        uint32_t raw;
    };
    FogColor32_t() { raw = 0; }
    bool operator!=(const FogColor32_t& other) const { return raw != other.raw; }
};
static_assert(sizeof(FogColor32_t) == 4, "FogColor32_t size");

template <class Changer = CNetworkVarNoChange>
class CNetworkFogVectorBase {
public:
    CNetworkFogVectorBase() { m_Value.Zero(); }
    explicit CNetworkFogVectorBase(float ix, float iy, float iz) {
        m_Value.Zero();
        Init(ix, iy, iz);
    }

    void Init(float ix = 0.0f, float iy = 0.0f, float iz = 0.0f) {
        Vector tmp;
        tmp.x = ix;
        tmp.y = iy;
        tmp.z = iz;
        if (m_Value != tmp) {
            Changer::NetworkStateChanged(this);
            m_Value.x = ix;
            m_Value.y = iy;
            m_Value.z = iz;
        }
    }
    const Vector& Set(const Vector& val) {
        if (m_Value != val) {
            Changer::NetworkStateChanged(this);
            m_Value = val;
        }
        return m_Value;
    }
    const Vector& operator=(const CNetworkFogVectorBase& val) { return Set(val.m_Value); }

    Vector m_Value;
};

template <class Changer = CNetworkVarNoChange>
class CNetworkFogColor32Base {
public:
    CNetworkFogColor32Base() { SetColor(0, 0, 0, 0); }

    void SetR(uint8_t val) { SetVal(m_Value.r, val); }
    void SetG(uint8_t val) { SetVal(m_Value.g, val); }
    void SetB(uint8_t val) { SetVal(m_Value.b, val); }
    void SetA(uint8_t val) { SetVal(m_Value.a, val); }
    void SetColor(uint8_t rVal, uint8_t gVal, uint8_t bVal, uint8_t aVal) {
        SetR(rVal);
        SetG(gVal);
        SetB(bVal);
        SetA(aVal);
    }
    const FogColor32_t& operator=(const CNetworkFogColor32Base& val) {
        if (m_Value != val.m_Value) {
            Changer::NetworkStateChanged(this);
            m_Value = val.m_Value;
        }
        return m_Value;
    }

    FogColor32_t m_Value;

private:
    void SetVal(uint8_t& out, const uint8_t& in) {
        if (out != in) {
            Changer::NetworkStateChanged(this);
            out = in;
        }
    }
};

#ifdef GAME_DLL
#define CNetworkFogVector(name)                                                                              \
    class NetworkVar_##name {                                                                                \
    public:                                                                                                  \
        static void NetworkStateChanged(void* pVar) {                                                        \
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, name), ChangeAccessorFieldPathIndex_t()); \
        }                                                                                                    \
    };                                                                                                       \
    CNetworkFogVectorBase<NetworkVar_##name> name
#define CNetworkFogColor32(name)                                                                             \
    class NetworkVar_##name {                                                                                \
    public:                                                                                                  \
        static void NetworkStateChanged(void* pVar) {                                                        \
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, name), ChangeAccessorFieldPathIndex_t()); \
        }                                                                                                    \
    };                                                                                                       \
    CNetworkFogColor32Base<NetworkVar_##name> name
#else
#define CNetworkFogVector(name) CNetworkFogVectorBase<> name
#define CNetworkFogColor32(name) CNetworkFogColor32Base<> name
#endif

struct fogparams_t {
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx);
    virtual void OnNetworkStateChangedUnused1();
    virtual void OnNetworkStateChangedUnused2();

    typedef fogparams_t ThisClass;
    CNetworkFogVector(dirPrimary);
    CNetworkFogColor32(colorPrimary);
    CNetworkFogColor32(colorSecondary);
    CNetworkFogColor32(colorPrimaryLerpTo);
    CNetworkFogColor32(colorSecondaryLerpTo);
    CNetworkVar(float, start);
    CNetworkVar(float, end);
    CNetworkVar(float, farz);
    CNetworkVar(float, maxdensity);
    CNetworkVar(float, exponent);
    CNetworkVar(float, HDRColorScale);
    CNetworkVar(float, skyboxFogFactor);
    CNetworkVar(float, skyboxFogFactorLerpTo);
    CNetworkVar(float, startLerpTo);
    CNetworkVar(float, endLerpTo);
    CNetworkVar(float, maxdensityLerpTo);
    CNetworkVar(float, lerptime);
    CNetworkVar(float, duration);
    CNetworkVar(bool, enable);
    CNetworkVar(bool, blend);
    CNetworkVar(bool, m_bNoReflectionFog);
    bool m_bPadding;

    fogparams_t();
    fogparams_t& operator=(const fogparams_t& src);
};
static_assert(sizeof(fogparams_t) == 0x60, "fogparams_t size");

fogparams_t::fogparams_t()
    : dirPrimary(1.0f, 0.0f, 0.0f),
      start(0.0f),
      end(0.0f),
      farz(0.0f),
      maxdensity(0.0f),
      exponent(0.0f),
      HDRColorScale(0.0f),
      skyboxFogFactor(0.0f),
      skyboxFogFactorLerpTo(0.0f),
      startLerpTo(0.0f),
      endLerpTo(0.0f),
      maxdensityLerpTo(0.0f),
      lerptime(0.0f),
      duration(0.0f),
      enable(false),
      blend(false),
      m_bNoReflectionFog(false) {}

fogparams_t& fogparams_t::operator=(const fogparams_t& src) = default;
