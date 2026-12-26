// src: str "content_enable_group" (host.dll:0x1c1c30, 289 B); called by all 13 CDACBalanceCollection<T>::ParseEntry
//      methods to skip entries whose content_enable_group is not enabled.
// guess: function name IsEntryDisabledByContentGroup.
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier0_memalloc.h"
#include "source2/tier1/kv3_context.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

// src: Source SDK 2013 tier1/utlstring.h CUtlStringList (CUtlVector<char*> owning strdup'd strings);
//      atexit destructor emitted at host.dll:0x2cb860 (199 B).
class CUtlStringList : public CUtlVector<char*> {
public:
    ~CUtlStringList() {
        for (int i = 0; i < m_Size; ++i) {
            g_pMemAlloc->Free(m_Memory.m_pMemory[i]);
        }
    }

    int Find(const char* psz) const {
        for (int i = 0; i < m_Size; ++i) {
            const char* p = m_Memory.m_pMemory[i];
            if (V_stricmp_fast(p, psz) == 0)
                return i;
        }
        return -1;
    }
};

// src: host.dll:0x1c1c30 (289 B)
bool IsEntryDisabledByContentGroup(const void* pCollection, const char* pszName, KeyValues3* pSubKV) {
    (void)pCollection;
    (void)pszName;
    const char* pszGroup = pSubKV->GetMemberStringRaw(CKV3MemberName(0x15e46538u, "content_enable_group"), nullptr);
    if (!pszGroup || !pszGroup[0])
        return false;

    static CUtlStringList s_vecEnabledGroups;
    if (s_vecEnabledGroups.Find(pszGroup) != -1)
        return false;

    return true;
}
