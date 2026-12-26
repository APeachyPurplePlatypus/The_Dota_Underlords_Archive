// src: RTTI (.?AVCBaseAnimatingEasingFloat_t@@), schema CBaseAnimatingEasingFloat_t (sizeof 0x30,
//      fields m_GraphParameterName +0x08, m_flGoal +0x28); server.dll:0x424220 (644 B, 3 chunks)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <utility>
#include "source2/networkvar.h"
#include "source2/tier1/utlstring.h"
#include "source2/schemasystem/schema_class_binding.h"

// Source 2 CNetworkVarBase<CUtlString> default-constructs by assigning a null-initialized CUtlString
// (move-assignment from CUtlString(nullptr), since tier1/utlstring.h declares operator=(const char*)).
template <class Changer>
class CNetworkStringVarBase {
public:
    CNetworkStringVarBase() { m_Value = CUtlString(static_cast<const char*>(nullptr)); }

    const CUtlString& Set(const CUtlString& val) {
        if (m_Value != val) {
            Changer::NetworkStateChanged(this);
            m_Value = val;
        }
        return m_Value;
    }
    const CUtlString& operator=(const CUtlString& val) { return Set(val); }
    const CUtlString& operator=(const CNetworkStringVarBase<Changer>& val) { return Set(val.m_Value); }
    operator const CUtlString&() const { return m_Value; }
    const CUtlString& Get() const { return m_Value; }

    CUtlString m_Value;
};

#define CNetworkStringVar(name)                                                                              \
    class NetworkVar_##name {                                                                                \
    public:                                                                                                  \
        static void NetworkStateChanged(void* pVar) {                                                        \
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, name), ChangeAccessorFieldPathIndex_t()); \
        }                                                                                                    \
    };                                                                                                       \
    CNetworkStringVarBase<NetworkVar_##name> name

// src: guess - 24-byte float easing spring embedded at CBaseAnimatingEasingFloat_t+0x10 (ctor server.dll:0xb95130)
struct CFloatSpring {
    CFloatSpring(float flSpringConstant); // src: server.dll:0xb95130

    float m_flValue;          // +0x00
    float m_flVelocity;       // +0x04
    float m_flTarget;         // +0x08
    float m_flPrevTarget;     // +0x0c
    bool m_bActive;           // +0x10
    float m_flSpringConstant; // +0x14
};
static_assert(sizeof(CFloatSpring) == 0x18, "CFloatSpring size");

class CBaseAnimatingEasingFloat_t {
public:
    typedef CBaseAnimatingEasingFloat_t ThisClass;

    CBaseAnimatingEasingFloat_t()
        : m_Spring(5.0f)
        , m_flGoal(1.0f) {}

    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0 (+0x00)
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nPathIdx); // slot 1 (+0x08)

    CNetworkStringVar(m_GraphParameterName); // +0x08
    CFloatSpring m_Spring;                   // +0x10
    CNetworkVar(float, m_flGoal);            // +0x28
};
static_assert(offsetof(CBaseAnimatingEasingFloat_t, m_GraphParameterName) == 0x08, "m_GraphParameterName");
static_assert(offsetof(CBaseAnimatingEasingFloat_t, m_Spring) == 0x10, "m_Spring");
static_assert(offsetof(CBaseAnimatingEasingFloat_t, m_flGoal) == 0x28, "m_flGoal");
static_assert(sizeof(CBaseAnimatingEasingFloat_t) == 0x30, "CBaseAnimatingEasingFloat_t size");

template void* SchemaVirtualValueClassDeleteOps<CBaseAnimatingEasingFloat_t>(int, void*, const void*);
