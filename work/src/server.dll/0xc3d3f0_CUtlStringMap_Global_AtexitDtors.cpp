// Atexit destructors (`.text$yd`, 135 B each) of the static CUtlStringMap<T> objects of server.dll: ~CUtlSymbolTable is
// called on m_SymbolTable, then ~CUtlVector is expanded for m_Vector (source2/tier1/utlstringmap.h).
// The objects belong to different translation units; they are gathered here until those units are reconstructed. Object
// names are guesses from the code that reads each object.
// Recipe of the `.text$yd` container rows: 14.29.30148, --profile valve, /Ob3 /fp:fast.
#include "../../include/source2/tier1/utlstringmap.h"

// src: IGameSystem::InitAllSystems (server.dll:0x3d8200, str "Game System %s is defined twice!\n") and IGameSystem::Add (0x3d7f40, str "Tried to
//      add unknown game system %s!\n"). Object server.dll:0x11f2fa0,
//      destructor 0xc3d3f0.
class IGameSystem;
static CUtlStringMap<IGameSystem*> s_GameSystemsByName;

// src: server.dll:0x9ca780 inserts an 8-byte value under a name; the item schema parsers (0x9b67d0, 0x9bcdc1, both with str "type")
//      look the "type" value of an asset modifier up in it. Object server.dll:0x11faa70, destructor 0xc45ec0.
// guess: element type.
static CUtlStringMap<void*> s_AssetModifierTypesByName;
