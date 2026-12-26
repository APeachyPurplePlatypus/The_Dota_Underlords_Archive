// Atexit destructors (`.text$yd`, 135 B each) of the static CUtlStringMap<T> objects of client.dll: ~CUtlSymbolTable is
// called on m_SymbolTable, then ~CUtlVector is expanded for m_Vector (source2/tier1/utlstringmap.h).
// The objects belong to different translation units; they are gathered here until those units are reconstructed. Object
// names are guesses from the code that reads each object.
// Recipe of the `.text$yd` container rows: 14.29.30148, --profile valve, /Ob3 /fp:fast.
#include "../../include/source2/tier1/utlstringmap.h"

// src: IGameSystem::InitAllSystems (client.dll:0x2944d0, str "Game System %s is defined twice!\n") and IGameSystem::Add (0x294210, str "Tried to
//      add unknown game system %s!\n"). Object client.dll:0x10aaaf0,
//      destructor 0xc73020.
class IGameSystem;
static CUtlStringMap<IGameSystem*> s_GameSystemsByName;

// src: client.dll:0x71d730 inserts by name; reader client.dll:0x6e69f6 (str "%s_v%s", "%s: data for '%s' v%s cannot be
//      provided.\n"). Object client.dll:0x10b2d30, destructor 0xc78760.
// guess: element type.
static CUtlStringMap<void*> s_VersionedDataProvidersByName;

// src: public SDK game/client/c_te_effect_dispatch.cpp CClientEffectRegistration { name, function }; client.dll:0x8c2050
//      (str "DispatchEffect: effect \"%s\" not found on client\n") jumps through element +0x08 and fills the function-local
//      static (str "Encountered multiple different effects with the same name \"%s\"!\n"). Object client.dll:0x119f0d0,
//      destructor 0xc83160.
class CClientEffectRegistration;
CUtlStringMap<CClientEffectRegistration*>& GetClientEffectsByName()
{
    static CUtlStringMap<CClientEffectRegistration*> s_ClientEffectsByName;
    return s_ClientEffectsByName;
}

// src: client.dll:0x920cd0 inserts an 8-byte value under a name; the item schema parsers (0x90eff0, 0x9154a1, both with str "type")
//      look the "type" value of an asset modifier up in it. Object client.dll:0x10c96e0, destructor 0xc853c0.
// guess: element type.
static CUtlStringMap<void*> s_AssetModifierTypesByName;
