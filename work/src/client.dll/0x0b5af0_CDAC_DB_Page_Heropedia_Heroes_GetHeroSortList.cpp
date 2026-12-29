#include "source2/tier0_memalloc.h"
#include "source2/client_db_page_heropedia_heroes.h"

extern HeropediaHeroLists_t* g_pHeroSortList; // src: client.dll:0x11318b8
void PopulateHeroSortList(); // src: guess - client.dll:0x0b5d50 fills the cached lists

// src: guess - lazily builds the Heropedia hero lists shared by the page views
HeropediaHeroLists_t* CDAC_DB_Page_Heropedia_Heroes::GetHeroSortList()
{
    if (!g_pHeroSortList) {
        g_pHeroSortList = new HeropediaHeroLists_t();
        PopulateHeroSortList();
    }
    return g_pHeroSortList;
}
