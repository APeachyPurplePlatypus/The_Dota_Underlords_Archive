// src: str ("event_grant_item %u" / "event_revoke_item %u", client.dll:0x0cb550)
#include <stddef.h>
#include <stdint.h>
#include "source2/interpolated_var.h"

class IEngineClientCmd {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void ExecuteClientCmd(const char* pszCmd); // slot 36 (+0x120)
};

extern IEngineClientCmd* g_pEngineClientCmd; // src: client.dll:0x118e828

class CEventItemCmdDispatcher {
public:
    bool Dispatch(uint32_t nItemId, bool bGrant); // src: guess - send event_grant_item/event_revoke_item console command (client.dll:0x0cb550)
};

bool CEventItemCmdDispatcher::Dispatch(uint32_t nItemId, bool bGrant) {
    if (bGrant) {
        g_pEngineClientCmd->ExecuteClientCmd(CFmtStr256("event_grant_item %u", nItemId).Access());
    } else {
        g_pEngineClientCmd->ExecuteClientCmd(CFmtStr256("event_revoke_item %u", nItemId).Access());
    }
    return true;
}
