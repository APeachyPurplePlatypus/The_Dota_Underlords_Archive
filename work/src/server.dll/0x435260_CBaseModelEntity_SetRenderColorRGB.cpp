// src: schema (CBaseModelEntity::SetRenderColor / m_clrRender at +0x44b, server.dll:0x435260)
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

class CBaseModelEntityRenderColor {
public:
    typedef CBaseModelEntityRenderColor ThisClass;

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

    void SetRenderColorRGB(uint8_t r, uint8_t g, uint8_t b);
};

void CBaseModelEntityRenderColor::SetRenderColorRGB(uint8_t r, uint8_t g, uint8_t b) {
    uint8_t curA = m_clrRender.m_Value.a;
    m_clrRender.SetColor(r, g, b, curA);
}
