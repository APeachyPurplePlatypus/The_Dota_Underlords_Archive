// src: str ("EntityNames" @ server.dll:0xc6afb0, client.dll:0xe7e348);
//      disasm server.dll:0xb156d0 / client.dll:0xa6a860 (540 B x2);
//      layout matches source2/precache_network_tables_g12.h CNetworkStringTableDesc (0x40 B).

#include <stdint.h>
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utldelegate.h"

class INetworkStringTable;

namespace entity2_stringtables {

template <typename Signature>
class CTableDelegate;

template <typename R, typename... Params>
class CTableDelegate<R(Params...)> {
    typedef R (utldelegate::GenericClass::*GenericMemFn)(Params...);
    typedef R (*StaticFuncPtr)(Params...);

    class CClosure : public utldelegate::ClosurePtr<GenericMemFn> {
    public:
        void bindstaticfunc(StaticFuncPtr function_to_bind) {
            this->bindmemfunc(this, &CClosure::InvokeStaticFunction);
            this->m_pthis = reinterpret_cast<utldelegate::GenericClass*>(function_to_bind);
        }

    private:
        R InvokeStaticFunction(Params... params) const {
            return (*reinterpret_cast<StaticFuncPtr>(const_cast<CClosure*>(this)))(params...);
        }
    };

    CClosure m_Closure;

public:
    CTableDelegate() {}
    CTableDelegate(const CTableDelegate& x) { m_Closure.SetMementoFrom(x.m_Closure); }
    CTableDelegate(StaticFuncPtr function_to_bind) { m_Closure.bindstaticfunc(function_to_bind); }
};

typedef CTableDelegate<void(const char*, INetworkStringTable*)> TableInstalledCallback_t;
typedef CTableDelegate<void(INetworkStringTable*, int, const char*, const void*)> TableChangedCallback_t;

struct CEntityNamesTableState {
    INetworkStringTable* m_pTable; // +0x00 (server.dll:0x1253780)
    bool m_bIsServer;              // +0x08 (server.dll:0x1253788)
};

extern CEntityNamesTableState g_EntityNamesTable;

void OnEntityNamesTableInstalled(const char* pszTableName, INetworkStringTable* pTable);

struct CNetworkStringTableDesc {
    CUtlString m_sName;                                  // +0x00
    INetworkStringTable** m_ppTableOut;                  // +0x08
    TableInstalledCallback_t m_InstalledCallback;        // +0x10
    TableChangedCallback_t m_ChangedCallback;            // +0x20
    uint32_t m_nFlags;                                   // +0x30
    int32_t m_nUserDataFixedSize;                        // +0x34
    int32_t m_nUserDataSizeBits;                         // +0x38
};
static_assert(sizeof(CNetworkStringTableDesc) == 0x40, "CNetworkStringTableDesc size");

inline int AddToTailDesc(CUtlVector<CNetworkStringTableDesc>& vec, const CNetworkStringTableDesc& src) {
    int elem = vec.m_Size;
    if (elem == vec.m_Memory.NumAllocated()) {
        vec.m_Memory.Grow(1);
    }
    ++vec.m_Size;
    CopyConstruct(&vec.m_Memory[elem], src);
    return elem;
}

void GetEntity2StringTableDescriptions(bool bIsServer, CUtlVector<CNetworkStringTableDesc>& outTables) {
    g_EntityNamesTable.m_bIsServer = bIsServer;

    static CNetworkStringTableDesc s_Tables[] = {
        {
            "EntityNames",
            &g_EntityNamesTable.m_pTable,
            TableInstalledCallback_t(&OnEntityNamesTableInstalled)
        }
    };

    for (int i = 0; i < sizeof(s_Tables) / sizeof(s_Tables[0]); ++i) {
        AddToTailDesc(outTables, s_Tables[i]);
    }
}

} // namespace entity2_stringtables
