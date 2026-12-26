// src: RTTI CEconItem
#include <cstdint>

#include "../../include/source2/legacy/econ_item_schema.h"

class CEconItemView
{
public:
    void RefreshAttributes(int iMode, char *pszProviderA, char *pszProviderB, int iFlags);
};

extern CEconItemSchema *GetItemSchema();

extern char g_pszProviderGeneric[];  // .data:0x10ce9e0
extern char g_pszProviderWeapon[];   // .data:0x10cea10

class CEconItem
{
public:
    virtual ~CEconItem();               // vptr @ 0x00
    uint32_t m_unAccountID;             // 0x08
    uint32_t m_unQuantity;              // 0x0C
    uint64_t m_ulID;                    // 0x10
    uint32_t m_unOrigin;                // 0x18
    uint32_t m_unQuality;               // 0x1C
    uint32_t m_unPosition;              // 0x20

    void RefreshItemView();
};

void CEconItem::RefreshItemView()
{
    const uint32_t unPosition = m_unPosition;

    CEconItemSchema *pSchema = GetItemSchema();
    CEconItemView *pItemView = pSchema->m_ItemPool.GetItemByID(unPosition, 0);
    pItemView->RefreshAttributes(0, g_pszProviderGeneric, g_pszProviderWeapon, 0);
}
