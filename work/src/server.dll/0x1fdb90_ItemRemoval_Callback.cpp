// src: the vtable server.dll:0xc9ecc8 is that of a std::function target (copy / move 0x1fdc20, call 0x1fdb90, target type
//      0x1fdb80): a callable that captured two references and is called with an item slot and a KeyValues3 value.
//      guess: names; the creating function is not reconstructed.
#include <functional>

#include "dac_gamemessages.pb.h"
#include "source2/server_gamemodes.h"

class KeyValues3 {
public:
    bool GetBool() const; // src: server.dll:0xb5f010
};

typedef std::function<void(int, KeyValues3*)> ItemSlotVisitor_t;

// server.dll:0x1fdb90 is the call operator of the callable
ItemSlotVisitor_t MakeFirstConfirmedItemRemover(bool& bRemoved, CDACPlayerState*& pPlayer) {
    return [&bRemoved, &pPlayer](int nSlotIndex, KeyValues3* pValue) {
        if (!pValue->GetBool() || bRemoved)
            return;

        pPlayer->m_nItemChangedOwnerNotifications = 0;
        bRemoved = true;
        for (CMsgItemChangedOwner& msg : pPlayer->m_vecItemChangedOwner)
            msg.set_notification_id(0);
        pPlayer->m_pItemSlots->RemoveItem(nSlotIndex);
    };
}
