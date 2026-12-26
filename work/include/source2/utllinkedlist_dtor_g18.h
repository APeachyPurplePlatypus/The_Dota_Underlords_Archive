#pragma once
// src: disasm server.dll:0x412970 / client.dll:0x2d39c0 (212 B x2, ch=7, 14 rows);
//      reuses frozen tier1/utllinkedlist.h & merged utlbuffer_char_ops_g17.h read-only.
// Canonical Source 2 tier1 CUtlLinkedList<T, uint16_t> destructor header.

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utllinkedlist.h"
#include "source2/utlbuffer_char_ops_g17.h"

struct LinkedStringRecord24_t {
    UtlStringOwnedSlot m_Name;
    uint64_t m_nHandle;
    uint64_t m_nContext;
};
static_assert(sizeof(LinkedStringRecord24_t) == 0x18, "LinkedStringRecord24_t size");
static_assert(sizeof(UtlLinkedListElem_t<LinkedStringRecord24_t, uint16_t>) == 0x20, "UtlLinkedListElem_t size");

class CUtlLinkedStringRecordList
    : public CUtlLinkedList<
          LinkedStringRecord24_t,
          uint16_t,
          false,
          uint16_t,
          CUtlMemoryOwned<UtlLinkedListElem_t<LinkedStringRecord24_t, uint16_t>, uint16_t> > {
public:
    ~CUtlLinkedStringRecordList();
};
static_assert(offsetof(CUtlLinkedStringRecordList, m_Head) == 0x10, "CUtlLinkedStringRecordList::m_Head");
static_assert(offsetof(CUtlLinkedStringRecordList, m_FirstFree) == 0x14, "CUtlLinkedStringRecordList::m_FirstFree");
static_assert(offsetof(CUtlLinkedStringRecordList, m_ElementCount) == 0x16, "CUtlLinkedStringRecordList::m_ElementCount");
static_assert(offsetof(CUtlLinkedStringRecordList, m_LastAlloc) == 0x1a, "CUtlLinkedStringRecordList::m_LastAlloc");
