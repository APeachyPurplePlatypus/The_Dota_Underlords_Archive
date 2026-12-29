// src: RTTI .?AVCDAC_DB_Page_Heropedia_Heroes@@, client.dll:0x0b6f50
// The default view uses the same tier handler as the Panorama event, inlined here.
#include "0x0b7170_CDAC_DB_Page_Heropedia_Heroes_Handlers.cpp"

// src: guess - initialize the view classes once and select the tier page.
void CDAC_DB_Page_Heropedia_Heroes::EnsurePopulated() {
    if (m_bPopulated)
        return;

    m_bPopulated = true;
    m_vecViewClasses.Purge();
    m_vecViewClasses.AddToTail("TierPageSwitch");
    m_vecViewClasses.AddToTail("NamePageSwitch");
    OnHeropediaShowHeroesByTierPage();
}
