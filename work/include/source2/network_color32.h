#pragma once
// src: public Source SDK public/networkvar.h CNetworkColor32Base, CNetworkColor32; expanded in server.dll:0x82e590.
#include <stddef.h>
#include <stdint.h>
#include "server_entities.h"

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
