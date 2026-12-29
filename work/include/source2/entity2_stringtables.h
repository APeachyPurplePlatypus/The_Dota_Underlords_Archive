#pragma once
// src: str ("EntityNames" @ server.dll:0xc6afb0, client.dll:0xe7e348;
//      "EffectDispatch", "VguiScreen", "InfoPanel", "Scenes" @ client.dll:0xe5e218, server.dll:0xef5698);
//      disasm server.dll:0xb156d0 / client.dll:0xa6a860 (540 B x2),
//             client.dll:0x777930 / server.dll:0x790440 (521 B x2);
//      matches CNetworkStringTableDesc layout in source2/precache_network_tables_g12.h (0x40 B).

#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utldelegate.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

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
        void clear() {
            this->m_pFunction = 0;
            this->m_pthis = 0;
        }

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
    CTableDelegate() { m_Closure.clear(); }
    CTableDelegate(const CTableDelegate& x) { m_Closure.SetMementoFrom(x.m_Closure); }
    CTableDelegate(StaticFuncPtr function_to_bind) { m_Closure.bindstaticfunc(function_to_bind); }
};

typedef CTableDelegate<void(const char*, INetworkStringTable*)> TableInstalledCallback_t;
typedef CTableDelegate<void(INetworkStringTable*, int, const char*, const void*)> TableChangedCallback_t;

struct CNetworkStringTableDesc {
    CUtlString m_sName;                           // +0x00
    INetworkStringTable** m_ppTableOut;           // +0x08
    TableInstalledCallback_t m_InstalledCallback; // +0x10
    TableChangedCallback_t m_ChangedCallback;     // +0x20
    int32_t m_nFlags;                             // +0x30
    int32_t m_nUserDataFixedSize;                 // +0x34
    int32_t m_nUserDataSizeBits;                  // +0x38
};
static_assert(offsetof(CNetworkStringTableDesc, m_nFlags) == 0x30, "CNetworkStringTableDesc::m_nFlags offset");
static_assert(sizeof(CNetworkStringTableDesc) == 0x40, "CNetworkStringTableDesc size");

// src: server.dll:0xb156d0, client.dll:0xa6a860
void GetEntity2StringTableDescriptions(bool bIsServer, CUtlVector<CNetworkStringTableDesc>& outTables);

} // namespace entity2_stringtables

extern INetworkStringTable* g_pStringTableEffectDispatch; // src: client.dll:0x118da40, server.dll:0x12b3cb0
extern INetworkStringTable* g_pStringTableVguiScreen;     // src: client.dll:0x118da50, server.dll:0x12b3cb8
extern INetworkStringTable* g_pStringTableInfoPanel;      // src: client.dll:0x118da48, server.dll:0x12b3cc0
extern INetworkStringTable* g_pStringTableScenes;         // src: client.dll:0x118dad8, server.dll:0x12b3888

// src: guess - empty string table change callbacks at client.dll:0x074100, server.dll:0x095180
void OnEffectDispatchStringTableChanged(INetworkStringTable* pTable, int nStringNumber, const char* pszString, const void* pUserData);
void OnVguiScreenStringTableChanged(INetworkStringTable* pTable, int nStringNumber, const char* pszString, const void* pUserData);
