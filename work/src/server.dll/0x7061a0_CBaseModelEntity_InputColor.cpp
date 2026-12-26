// src: schema (CBaseModelEntity::InputColor / m_clrRender at +0x44b, server.dll:0x7061a0)
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>
#include "source2/networkvar.h"

struct color32 {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
};

struct inputdata_t {
    void* pActivator;
    void* pCaller;
    uint32_t m_nColor;
};

template <class Changer>
class CNetworkColor32 {
public:
    void SetColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
        if (m_Value.r != r) {
            Changer::NetworkStateChanged(this);
            m_Value.r = r;
        }
        if (m_Value.g != g) {
            Changer::NetworkStateChanged(this);
            m_Value.g = g;
        }
        if (m_Value.b != b) {
            Changer::NetworkStateChanged(this);
            m_Value.b = b;
        }
        if (m_Value.a != a) {
            Changer::NetworkStateChanged(this);
            m_Value.a = a;
        }
    }

    color32 m_Value;
};

class CBaseModelEntityColor {
public:
    typedef CBaseModelEntityColor ThisClass;

    void** m_pVTable;
    uint8_t m_aModelEntityFields[0x443];

    void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t path) {
        typedef void (*FnNotify)(ThisClass*, uint32_t, int32_t, ChangeAccessorFieldPathIndex_t);
        reinterpret_cast<FnNotify>(m_pVTable[0xa0 / 8])(this, nOffset, nArrayIndex, path);
    }

    class NetworkVar_m_clrRender {
    public:
        static void NetworkStateChanged(void* pVar) {
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, m_clrRender), ChangeAccessorFieldPathIndex_t());
        }
    };
    CNetworkColor32<NetworkVar_m_clrRender> m_clrRender; // +0x44b

    void InputColor(inputdata_t& inputdata);
};

void CBaseModelEntityColor::InputColor(inputdata_t& inputdata) {
    uint32_t col = inputdata.m_nColor;
    uint8_t curA = m_clrRender.m_Value.a;
    m_clrRender.SetColor(
        static_cast<uint8_t>(col),
        static_cast<uint8_t>(col >> 8),
        static_cast<uint8_t>(col >> 16),
        curA);
}
