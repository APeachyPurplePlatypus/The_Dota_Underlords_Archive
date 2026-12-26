// src: RTTI CSource2GameEntities (vtable server.dll:0xf2bad8) : CGameAppSystem<ISource2GameEntities, 0>
//   atexit destructor of the global object   server.dll:0xc431c0 (137 B, .text$yd, object 0x11f89f0)

#include "../../include/source2/appframework/tier_app_systems.h"

// The interface has its own destructor: the atexit destructor ends by storing the interface vtable 0xf2bb68.
class ISource2GameEntities : public IAppSystem {
public:
    virtual ~ISource2GameEntities() {}
};

class CSource2GameEntities : public CGameAppSystem<ISource2GameEntities> {};
static_assert(sizeof(CSource2GameEntities) == 0x28, "CSource2GameEntities size");

static CSource2GameEntities g_Source2GameEntities; // guess: name
