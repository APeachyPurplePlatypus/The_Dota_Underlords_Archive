// src: RTTI .?AVCEconTool_WrappedGift@@; str "gifter account id", "#DeliverGift", "#UnwrapGift";
//      public TF2 econ_item_tools.cpp CEconTool_WrappedGift::GetUseCommandLocalizationToken.
#define CLIENT_DLL
#include "source2/econ_item_def_attributes.h"
#include "source2/econ_item_tools.h"
#include "source2/client_steam_context.h"

// client.dll:0x8df3f0 (345 B, 3 chunks)
const char* CEconTool_WrappedGift::GetUseCommandLocalizationToken(const IEconItemInterface* pItem, int) const {
    static CSchemaAttributeDefHandle pAttrib_GifterAccountID("gifter account id");
    uint32_t unGifterAccountID;
    bool bIsGifter;
    if (FindAttribute(pItem, pAttrib_GifterAccountID, &unGifterAccountID)) {
        bIsGifter = (unGifterAccountID == g_ClientSteamContext.m_LoggedOnID.m_unAccountID);
    } else {
        bIsGifter = false;
    }
    return bIsGifter ? "#DeliverGift" : "#UnwrapGift";
}
