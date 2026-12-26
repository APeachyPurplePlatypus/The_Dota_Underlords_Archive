// src: atexit destructor of the game system factory table of game/gamecore/igamesystem.cpp
//      (str "IGameSystem::InitAllSystems", host.dll:0x1e8630)
//   s_GameSystemFactories          host.dll:0x2cbf10 (135 B, object 0x39a680), constructor host.dll:0x0018b0 (81 B)
// Recipe: area tier1 (.text$yd atexit destructor).

#include "../../include/source2/tier1/utlvector.h"
#include "../../include/source2/tier1/utlsymbol.h"

// src: public SDK tier1/utlstringmap.h: the symbol of a string indexes the value vector. InitAllSystems uses it that way:
//      Find(name), AddString(name), grow the vector to the symbol, store the record. Constructor host.dll:0x0018b0: room for
//      32 records, then CUtlSymbolTable(0, 32, true).
template <class T>
class CUtlStringMap {
public:
    CUtlStringMap(bool caseInsensitive = true) : m_Vector(0, 32), m_SymbolTable(0, 32, caseInsensitive) {}

private:
    CUtlVector<T> m_Vector;
    CUtlSymbolTable m_SymbolTable;
};

// The factory list node is a name at +0x10 and a next pointer at +0x08 (InitAllSystems).
class CBaseGameSystemFactory;

struct GameSystemFactoryRecord_t { // guess: name
    CBaseGameSystemFactory* m_pFactory;
    bool m_bCreated; // set after the factory's CreateGameSystem call (host.dll:0x1e9cf0)
};

static CUtlStringMap<GameSystemFactoryRecord_t> s_GameSystemFactories; // guess: name
