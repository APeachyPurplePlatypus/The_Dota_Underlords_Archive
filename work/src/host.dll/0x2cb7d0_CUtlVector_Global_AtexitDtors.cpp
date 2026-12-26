// src: host.dll 0x2cb7d0..0x2cc18b: atexit destructors (`.text$yd`, 123 B each) of file-scope
//      CUtlVector<T> objects: ~CUtlVector (RemoveAll, CUtlMemory::Purge) followed by ~CUtlMemory (Purge again),
//      public tier1/utlvector.h + utlmemory.h. One definition per shipped global; the compiler emits one
//      `??__F<name>@@YAXXZ` per object.
// The objects belong to many different translation units; they are gathered here per module until those units
// are reconstructed. Names marked `guess:` are descriptive guesses from the code that reads the object; names
// marked `src:` are the ones recorded sources already use for the same address. Element types are known only
// where a class is named; the destructor code is the same for every trivially destructible element type, so
// the others are declared with `void*` elements (guess).
// Canonical recipe: area=game (14.29, --profile valve, /Ob3 /fp:fast); also identical on 14.29.30037.

#include "../../include/source2/tier1/utlvector.h"

class IGameSystemHost;
// guess: 16-byte game-system slot, declared as in work/include/source2/host_systems.h (that header cannot be
//        included next to tier1/utlmemory.h: its tier0 logging declarations clash)
struct GameSystemSlot_t {
    IGameSystemHost* m_pSystem; // +0x00
    uint64_t m_nFlags;          // +0x08
};

class IGameSystem;

// src: host.dll:0x2cb7d0 (123 B), object at host.dll:0x3b7678
// guess: only reader FUN_1b5590 parses the keys "modifier" / "target_unit_name" / "target_team"
static CUtlVector<void*> s_ModifierTargetQueries;

// src: host.dll:0x2cbb40 (123 B), object at host.dll:0x39a4c8
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector1;

// src: host.dll:0x2cbcd0 (123 B), object at host.dll:0x39a730
// src: name from work/src/host.dll/0x1c5040_HostEngineOps.cpp; 16-byte elements (dynamic initializer host.dll:0x001800 allocates count << 4); public SDK igamesystem.cpp has `static CUtlVector<IGameSystem*> s_GameSystems(0, 4);`
CUtlVector<GameSystemSlot_t> g_vecHostSystems(0, 4);

// src: host.dll:0x2cbd50 (123 B), object at host.dll:0x39a718
// src: name from work/src/host.dll/0x1c5040_HostEngineOps.cpp; 8-byte elements (dynamic initializer host.dll:0x001840)
CUtlVector<void*> g_vecActiveHostSystems(0, 4);

// src: host.dll:0x2cbe90 (123 B), object at host.dll:0x3b5c10
// guess: next global after s_GameSystems (+0x18), same translation unit; no reader in host.dll
static CUtlVector<void*> s_GameSystemsSecondary;

// src: host.dll:0x2cbfa0 (123 B), object at host.dll:0x3b5bf8
// guess: walked by FUN_1e8630, str "IGameSystem::InitAllSystems" / "IGameSystem::Init( %-80s ) %8.3f msec" (game/gamecore/igamesystem.cpp); public SDK name
static CUtlVector<IGameSystem*> s_GameSystems;

// src: host.dll:0x2cc110 (123 B), object at host.dll:0x39a948
// guess: no code reference besides this destructor
static CUtlVector<void*> s_UnreferencedVector2;
