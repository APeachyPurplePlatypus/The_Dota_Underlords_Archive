// server.dll:0x1a34a0: CDACGameConstantsGameSystem, vtable slot 4 (RTTI .?AVCDACGameConstantsGameSystem@@)
// guess: CDACGameConstants (0x98 bytes, destructor server.dll:0xb59b0) and the name of its pointer
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/entity_common.h"

class CDACGameConstants {
public:
    ~CDACGameConstants(); // src: server.dll:0xb59b0

    uint64_t m_aFields[0x98 / 8]; // not read here
};

extern CDACGameConstants* g_pDACGameConstants; // src: server.dll:0x11ef298

class CDACGameConstantsGameSystem : public CBaseGameSystem {
public:
    void GameShutdown(const EventGameShutdown_t& msg) override;
};

void CDACGameConstantsGameSystem::GameShutdown(const EventGameShutdown_t& msg) {
    delete g_pDACGameConstants;
    g_pDACGameConstants = nullptr;
}
