// src: server.dll:0x826300 (239 B), CNetworkColor RGBA networked field setter at offset 0x650.
//      Uses frozen source2/networkvar.h read-only.
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/networkvar.h"

class CServerColorOwnerEntity : public CEntityInstance {
public:
    void NetworkStateChanged(uint32_t nFieldOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex) {
        typedef void (*Fn)(CServerColorOwnerEntity*, uint32_t, int32_t, ChangeAccessorFieldPathIndex_t);
        (*reinterpret_cast<Fn* const*>(this))[0xa0 / 8](this, nFieldOffset, nArrayIndex, nPathIndex);
    }
};

struct CServerNetworkColor650 {
    uint8_t m_r;
    uint8_t m_g;
    uint8_t m_b;
    uint8_t m_a;

    void NotifyColorChanged() {
        NetworkVarStateChanged<CServerColorOwnerEntity>(this, 0x650u, ChangeAccessorFieldPathIndex_t());
    }

    void SetColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a); // server.dll:0x826300 (239 B)
};

void CServerNetworkColor650::SetColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    if (m_r != r) {
        NotifyColorChanged();
        m_r = r;
    }
    if (m_g != g) {
        NotifyColorChanged();
        m_g = g;
    }
    if (m_b != b) {
        NotifyColorChanged();
        m_b = b;
    }
    if (m_a != a) {
        NotifyColorChanged();
        m_a = a;
    }
}
