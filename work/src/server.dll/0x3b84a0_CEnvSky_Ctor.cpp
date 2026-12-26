// src: RTTI (.?AVCEnvSky@@ vtable server.dll:0xe179b8, base .?AVCBaseModelEntity@@ ctor server.dll:0x703570)
//      schema (server.dll.json): CEnvSky sizeof 0x680: m_hSkyMaterial +0x638, m_bStartDisabled +0x640,
//      m_vTintColor +0x641, m_nFogType +0x648, m_flFog{Min,Max}{Start,End} +0x64c..+0x658, m_bEnabled +0x65c
//      client twin C_EnvSky (work/include/source2/client_env_sky.h, inline ctor client.dll:0x277a90)
// server.dll:0x3b84a0 (278 B) CEnvSky::CEnvSky
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entities.h"

struct ResourceBinding_t; // src: Source 2 resource system (opaque)
template <class T>
class CStrongHandle { // src: Source 2 strong resource handle (one binding pointer)
public:
    CStrongHandle() : m_pBinding(nullptr) {}
    const ResourceBinding_t* m_pBinding;
};
struct InfoForResourceTypeIMaterial2;

// src: Source SDK networkvar.h CNetworkColor32Base: the Color member constructor zeroes all four bytes with one
//      32-bit store, then every component is set through the write-on-change setter, which reports the member to
//      its holder before the store (bytes 1..3 are compared, byte 0 is known to be zero).
template <class Changer>
class CNetworkColor32Base {
public:
    CNetworkColor32Base() { Init(0, 0, 0, 0); }

    void Init(uint8_t rVal, uint8_t gVal, uint8_t bVal, uint8_t aVal) {
        SetR(rVal);
        SetG(gVal);
        SetB(bVal);
        SetA(aVal);
    }
    void SetR(uint8_t val) { SetVal(m_Value.r, val); }
    void SetG(uint8_t val) { SetVal(m_Value.g, val); }
    void SetB(uint8_t val) { SetVal(m_Value.b, val); }
    void SetA(uint8_t val) { SetVal(m_Value.a, val); }

    Color m_Value;

private:
    void SetVal(uint8_t& out, const uint8_t& in) {
        if (out != in) {
            Changer::NetworkStateChanged(this);
            out = in;
        }
    }
};

#define CNetworkColor32(name)                                                                                \
    class NetworkVar_##name {                                                                                \
    public:                                                                                                  \
        static void NetworkStateChanged(void* pVar) {                                                        \
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, name), ChangeAccessorFieldPathIndex_t()); \
        }                                                                                                    \
    };                                                                                                       \
    CNetworkColor32Base<NetworkVar_##name> name

class CEnvSky : public CBaseModelEntity {
public:
    typedef CEnvSky ThisClass;
    CEnvSky();

    CStrongHandle<InfoForResourceTypeIMaterial2> m_hSkyMaterial; // src: schema +0x638
    CNetworkVar(bool, m_bStartDisabled);                         // src: schema +0x640
    CNetworkColor32(m_vTintColor);                               // src: schema +0x641
    CNetworkVar(int32_t, m_nFogType);                            // src: schema +0x648
    CNetworkVar(float, m_flFogMinStart);                         // src: schema +0x64c
    CNetworkVar(float, m_flFogMinEnd);                           // src: schema +0x650
    CNetworkVar(float, m_flFogMaxStart);                         // src: schema +0x654
    CNetworkVar(float, m_flFogMaxEnd);                           // src: schema +0x658
    CNetworkVar(bool, m_bEnabled);                               // src: schema +0x65c
    bool m_bSkyObjectCreated;             // +0x65d guess: name; non-schema flag (client twin C_EnvSky +0x70d)
    QAngle m_angSky;                      // +0x660 guess: name; not set by the constructor (client twin +0x710)
    void* m_hRenderCallback = nullptr;    // +0x670 guess: name (client twin +0x720)
    void* m_pSkySceneObject = nullptr;    // +0x678 guess: name (client twin +0x728)
};
static_assert(offsetof(CEnvSky, m_bStartDisabled) == 0x640, "CEnvSky::m_bStartDisabled");
static_assert(offsetof(CEnvSky, m_nFogType) == 0x648, "CEnvSky::m_nFogType");
static_assert(offsetof(CEnvSky, m_bEnabled) == 0x65c, "CEnvSky::m_bEnabled");
static_assert(offsetof(CEnvSky, m_hRenderCallback) == 0x670, "CEnvSky::m_hRenderCallback");
static_assert(sizeof(CEnvSky) == 0x680, "CEnvSky size");

// src: client twin C_EnvSky() { m_bEnabled = true; }; on the server the initial value is reported unconditionally
CEnvSky::CEnvSky() : m_bEnabled(true) {
    m_bSkyObjectCreated = false;
}
