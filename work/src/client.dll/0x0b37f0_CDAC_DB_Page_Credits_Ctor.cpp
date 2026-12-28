// src: RTTI .?AVCDAC_DB_Page_Credits@@ (vtable client.dll:0xd0d190); str "file://{resources}/layout/dac_db_page_credits.xml"
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_db_page_credits.h"

// client.dll:0x0b37f0 (429 B)
CDAC_DB_Page_Credits::CDAC_DB_Page_Credits(panorama::CPanel2D* pParent, const char* pchPanelID)
    : CDAC_DB_Page(pParent, pchPanelID)
    , m_pCreditsData(nullptr)
    , m_pDevNamesContainer(nullptr)
    , m_pContractorNamesContainer(nullptr)
    , m_pActorNamesContainer(nullptr)
    , m_pThanksNamesContainer(nullptr)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_db_page_credits.xml", false, false);
    m_pDevNamesContainer = FindChildInLayoutFileRequired("DevNamesContainer");
    m_pActorNamesContainer = FindChildInLayoutFileRequired("ActorNamesContainer");
    m_pThanksNamesContainer = FindChildInLayoutFileRequired("ThanksNamesContainer");
    m_pContractorNamesContainer = FindChildInLayoutFileRequired("ContractorNamesContainer");
}
