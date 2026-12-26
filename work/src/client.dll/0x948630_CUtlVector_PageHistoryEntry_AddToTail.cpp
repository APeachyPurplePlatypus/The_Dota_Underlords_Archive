// src: RTTI (.?AVIUIEvent@panorama@@ in client.dll), neighbor 0x948380 (PageManagerDeletingHistoryEvent);
//      client.dll:0x948630 (267 B, 3ch): CUtlVector<PageHistoryEntry_t>::AddToTail(const PageHistoryEntry_t&).
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_event.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

namespace panorama {

// src: guess - 16 B page history entry holding a cloned IUIEvent and a CUtlString (client.dll:0x93dc98 & 0x948630)
struct PageHistoryEntry_t {
    IUIEvent* m_pEvent;
    CUtlString m_strContext;

    PageHistoryEntry_t(const PageHistoryEntry_t& other) {
        m_pEvent = other.m_pEvent ? other.m_pEvent->Clone() : nullptr;
        m_strContext = other.m_strContext;
    }
};
static_assert(sizeof(PageHistoryEntry_t) == 0x10, "PageHistoryEntry_t size");

} // namespace panorama

template int CUtlVector<panorama::PageHistoryEntry_t>::AddToTail(const panorama::PageHistoryEntry_t& src);
