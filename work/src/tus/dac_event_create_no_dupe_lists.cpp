// src: disasm and strings; server.dll:0x195780 (CDACEventDefinition::CreateNoDupeLists, 939 B).
#include "source2/tier0_memalloc.h"
#include "source2/dac_event_challenges.h"
#include "source2/dac_item_event_definition.h"
#include "source2/tier1/fmtstr.h"
#include "source2/tier1/utlrbtree_insert.h"

// src: public Source SDK tier1/utldict.h CUtlDict::HasElement
template <class T>
static bool HasElement(const CUtlDict<T>& dict, const char* pszName) {
    return dict.IsValidIndex(dict.Find(pszName));
}

static void AppendErrorLine(CUtlString* pError, const char* pszMessage) {
    pError->Append(pszMessage);
    pError->Append('\n');
}

bool CDACEventDefinition::CreateNoDupeLists(KeyValues3* pKV, CUtlString* pError) {
    KeyValues3* pListKV;
    for (KeyValues3::ArrayIter it = pKV->GetArrayIter(); it.GetCurrent(pListKV); it.Advance()) {
        const char* pszName = pListKV->GetMemberStringRaw(CKV3MemberName(0x70e8f456, "name"), "");
        uint64_t unID = pListKV->GetMemberUInt64(CKV3MemberName(0x18be5e5f, "id"), 0);
        if (static_cast<uint32_t>(unID) > 0x7fffu) {
            AppendErrorLine(pError, CFmtStr1024("Encountered no dupe list with invalid list ID %u!", static_cast<uint32_t>(unID)));
            return false;
        }
        if (!pszName || !pszName[0] || HasElement(m_dictNoDupeLists, pszName)) {
            AppendErrorLine(pError, CFmtStr1024("Encountered no dupe list with invalid or duplicate name %s!", pszName));
            return false;
        }
        EventNoDupeListID_t nID(static_cast<uint16_t>(unID));
        if (m_mapNoDupeLists.FindKey(nID) != m_mapNoDupeLists.InvalidIndex()) {
            AppendErrorLine(pError, CFmtStr1024("Encountered multiple no dupe lists with the same ID of %u!", static_cast<uint32_t>(unID)));
            return false;
        }
        EventNoDupeList_t* pList = new EventNoDupeList_t;
        pList->m_sName = pszName;
        pList->m_nID = nID;
        m_dictNoDupeLists.InsertWithDupes(pszName, pList);
        m_mapNoDupeLists.InsertWithDupes(nID, pList);
    }
    return true;
}
