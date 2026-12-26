// src: RTTI CSource2ServerSerializers (vtable server.dll:0xef2b90) : CGameAppSystem<ISource2ServerSerializers, 0>
//   atexit destructor of the global object   server.dll:0xc3fb90 (233 B, .text$yd, object 0x11f6b10)

#include "../../include/source2/appframework/tier_app_systems.h"

struct ServerSerializerEntry_t;

// The interface has no destructor of its own: the shipped atexit destructor stores no interface vtable.
class ISource2ServerSerializers : public IAppSystem {};

class CSource2ServerSerializers : public CGameAppSystem<ISource2ServerSerializers> {
private:
    CUtlVector<ServerSerializerEntry_t*> m_vecSerializers; // +0x28 (element pointers at +0x30, server.dll:0x748e00), guess: name
};
static_assert(sizeof(CSource2ServerSerializers) == 0x40, "CSource2ServerSerializers vectors");

static CSource2ServerSerializers g_Source2ServerSerializers; // guess: name
