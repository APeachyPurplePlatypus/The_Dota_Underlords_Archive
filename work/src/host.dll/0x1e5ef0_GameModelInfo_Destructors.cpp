// src: RTTI CGameModelInfoServer (vtable host.dll:0x33d830), CGameModelInfoClient (0x33d730), IGameModelInfo (0x33d930)
// The two app system objects and their compiler-generated destructors:
//   CGameModelInfoClient scalar deleting destructor  host.dll:0x1e5ef0 (157 B, slot 11)
//   atexit destructor of the server object           host.dll:0x2cba20 (137 B, object 0x39a450)
//   atexit destructor of the client object           host.dll:0x2cbab0 (137 B, object 0x39a480)
// Recipe: area engine.

#include "../../include/source2/appframework/tier_app_systems.h"

// Slots 12..23 of the interface are described in host_modelinfo.h; only the destructor (slot 11) matters here.
class IGameModelInfo : public IAppSystem {
public:
    virtual ~IGameModelInfo() {} // slot 11, host.dll:0x1e5a30
};

class CGameModelInfo : public CTier3AppSystem<IGameModelInfo> {};

class CGameModelInfoServer : public CGameModelInfo {};
static_assert(sizeof(CGameModelInfoServer) == 0x28, "CGameModelInfoServer size (scalar deleting destructor 0x1e5db0)");

class CGameModelInfoClient : public CGameModelInfo {
    // Not recovered: 24 bytes without a destructor. Known only from the size the scalar deleting destructor frees (0x40);
    // no vtable method of host.dll reads them and the shipped object holds zeros there.
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};
static_assert(sizeof(CGameModelInfoClient) == 0x40, "CGameModelInfoClient size (scalar deleting destructor 0x1e5ef0)");

static CGameModelInfoServer g_GameModelInfoServer; // guess: name; GetDependencies string "GameModelInfoServer001"
static CGameModelInfoClient g_GameModelInfoClient; // guess: name; "GameModelInfoClient001"
