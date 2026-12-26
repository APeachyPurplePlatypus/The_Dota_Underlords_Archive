// src: RTTI (.?AVCEnvFade@@ in server.dll), schema CEnvFade (m_fadeColor +0x440, m_Duration +0x444,
//      m_HoldDuration +0x448, m_OnBeginFade +0x450); public Source SDK env_fade.cpp CEnvFade::CEnvFade.
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/entity_io_output.h"

template <class Changer>
class CNetworkColor32Base {
public:
    CNetworkColor32Base() { SetColor(0, 0, 0, 0); }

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

    Color m_Value;

private:
    void SetVal(uint8_t& out, const uint8_t& in) {
        if (out != in) {
            Changer::NetworkStateChanged(this);
            out = in;
        }
    }
};
static_assert(sizeof(CNetworkColor32Base<CNetworkVarNoChange>) == 4, "CNetworkColor32Base size");

#define CNetworkColor32(name)                                                                                \
    class NetworkVar_##name {                                                                                \
    public:                                                                                                  \
        static void NetworkStateChanged(void* pVar) {                                                        \
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, name), ChangeAccessorFieldPathIndex_t()); \
        }                                                                                                    \
    };                                                                                                       \
    CNetworkColor32Base<NetworkVar_##name> name

class CEnvFade : public CLogicalEntity {
public:
    typedef CEnvFade ThisClass;

    CEnvFade();

    CNetworkColor32(m_fadeColor);   // +0x440
    float m_Duration;               // +0x444
    float m_HoldDuration;           // +0x448
    CEntityIOOutput m_OnBeginFade;  // +0x450
};
static_assert(offsetof(CEnvFade, m_fadeColor) == 0x440, "CEnvFade::m_fadeColor");
static_assert(offsetof(CEnvFade, m_Duration) == 0x444, "CEnvFade::m_Duration");
static_assert(offsetof(CEnvFade, m_HoldDuration) == 0x448, "CEnvFade::m_HoldDuration");
static_assert(offsetof(CEnvFade, m_OnBeginFade) == 0x450, "CEnvFade::m_OnBeginFade");
static_assert(sizeof(CEnvFade) == 0x478, "CEnvFade size");

// server.dll:0x82e590 (216 B)
CEnvFade::CEnvFade() {}
