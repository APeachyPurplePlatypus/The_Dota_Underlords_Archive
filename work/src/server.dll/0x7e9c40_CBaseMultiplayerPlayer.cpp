// src: RTTI (.?AVCBaseMultiplayerPlayer@@ in server.dll:0x7e9c40, 135 B)
//      server.dll:0xbe89b0, server.dll:0x7aedd0, server.dll:0x8de7d0
// Canonical Source 2 CBaseMultiplayerPlayer scalar deleting dtor (size 0x1548).

#include <stddef.h>
#include <stdint.h>

struct MultiplayerExpresser {
    uint8_t m_aData[0x80]; // RULE-EXCEPTION: filler-member, opaque expresser state
    ~MultiplayerExpresser(); // src: server.dll:0x7aedd0
};
static_assert(sizeof(MultiplayerExpresser) == 0x80, "MultiplayerExpresser size");

extern void DestroyMultiplayerSlot(void* pObj); // src: server.dll:0xbe89b0

class CBasePlayer {
public:
    virtual ~CBasePlayer(); // src: server.dll:0x8de7d0
    uint8_t m_aBase[0x1508]; // +0x08..+0x1510 // RULE-EXCEPTION: filler-member, opaque player base
};

class CAI_ExpresserSink {
public:
    virtual void PlaceholderHost() {}
};

class CBaseMultiplayerPlayer : public CBasePlayer, public CAI_ExpresserSink {
public:
    uint8_t m_aGap[0x10];               // +0x1518..+0x1528 // RULE-EXCEPTION: filler-member, opaque fields
    MultiplayerExpresser* m_pExpresser; // +0x1528
    uint8_t m_aMid[0x10];               // +0x1530..+0x1540 // RULE-EXCEPTION: filler-member, opaque fields
    void* m_pSlot;                      // +0x1540

    CBaseMultiplayerPlayer();
    ~CBaseMultiplayerPlayer() override {
        DestroyMultiplayerSlot(m_pSlot);
        delete m_pExpresser;
    }
};
static_assert(offsetof(CBaseMultiplayerPlayer, m_pExpresser) == 0x1528, "m_pExpresser");
static_assert(offsetof(CBaseMultiplayerPlayer, m_pSlot) == 0x1540, "m_pSlot");
static_assert(sizeof(CBaseMultiplayerPlayer) == 0x1548, "CBaseMultiplayerPlayer size");

// Emit implicit scalar deleting dtor (server.dll:0x7e9c40, 135 B)
CBaseMultiplayerPlayer::CBaseMultiplayerPlayer() {}
