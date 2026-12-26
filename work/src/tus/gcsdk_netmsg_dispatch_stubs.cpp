// src: RTTI (CGCUpdateItemSchema in server.dll:0x1a1f80/0x1a1fb0,
//            CGCNameBaseItemResponse in client.dll:0x092d90/0x092dc0);
//      disasm server.dll:0x1a1f80 (37 B), server.dll:0x1a1fb0 (37 B),
//             client.dll:0x092d90 (37 B), client.dll:0x092dc0 (37 B).
// src: guess - CGCProtoPacket/CGCMsg wrapper forwarding vtable slots 10 (+0x50) and 11 (+0x58)
//      when the message pointer at +0x130 is non-null, otherwise reporting via helper (0xbe9c20 / 0xbfb820).

#include <stddef.h>
#include <stdint.h>

class CGCProtoMsgWrapper {
public:
    virtual ~CGCProtoMsgWrapper();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual bool Slot10(); // +0x50
    virtual bool Slot11(); // +0x58

    bool DispatchSlot10();
    bool DispatchSlot11();

    void ReportMissingMessage();

    uint8_t m_OpaqueHeader[0x128]; // +0x08..+0x130 // RULE-EXCEPTION: filler-member, opaque message wrapper base
    void* m_pMessage;              // +0x130
};
static_assert(offsetof(CGCProtoMsgWrapper, m_pMessage) == 0x130, "m_pMessage offset");

bool CGCProtoMsgWrapper::DispatchSlot10() {
    if (!m_pMessage) {
        ReportMissingMessage();
        return false;
    }
    return Slot10();
}

bool CGCProtoMsgWrapper::DispatchSlot11() {
    if (!m_pMessage) {
        ReportMissingMessage();
        return false;
    }
    return Slot11();
}
