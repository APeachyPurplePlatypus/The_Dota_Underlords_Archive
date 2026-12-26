// src: public CS:GO econ_item_schema.cpp; the command is registered at server.dll:0x089e50 ("load_master_item_schema")
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/econ_item_system.h"
#include "source2/steamclientpublic.h"
#include "source2/tier1/utlstring.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // tier0.dll

struct CCommandContext;
struct CCommand;

// guess: name; only the slot that tells the Steam universe is known
class ISteamUniverseSource {
public:
    virtual void SuSlot0(); virtual void SuSlot1(); virtual void SuSlot2(); virtual void SuSlot3();
    virtual void SuSlot4(); virtual void SuSlot5(); virtual void SuSlot6(); virtual void SuSlot7();
    virtual void SuSlot8(); virtual void SuSlot9(); virtual void SuSlot10(); virtual void SuSlot11();
    virtual void SuSlot12(); virtual void SuSlot13(); virtual void SuSlot14(); virtual void SuSlot15();
    virtual void SuSlot16();
    virtual EUniverse GetSteamUniverse(); // slot 17 (+0x88)
};
extern ISteamUniverseSource* g_pSteamUniverseSource; // server.dll:0x1254578

// server.dll:0x9bdf50 (301 B)
void load_master_item_schema(const CCommandContext& context, const CCommand& args) {
    if (g_pSteamUniverseSource->GetSteamUniverse() == k_EUniversePublic) {
        return;
    }

    CUtlVector<CUtlString> vecErrors;
    bool bSuccess = ItemSystem()->GetItemSchema()->BInit("scripts/items/unencrypted/items_master.txt", "MOD", &vecErrors);
    if (!bSuccess) {
        for (int i = 0; i < vecErrors.Count(); i++) {
            Msg("%s", vecErrors[i].Get());
        }
    }
}
