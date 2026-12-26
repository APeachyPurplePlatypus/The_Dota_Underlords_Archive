// src: guess - copy handle at +0xd0 and notify global interface slot 96 (+0x300)
//      client.dll:0xaeb680 (49 B), server.dll:0xb9cd60 (49 B)
#include <stddef.h>
#include <stdint.h>

class IHandleNotifyService {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0;
    virtual void Slot68() = 0; virtual void Slot69() = 0; virtual void Slot70() = 0; virtual void Slot71() = 0;
    virtual void Slot72() = 0; virtual void Slot73() = 0; virtual void Slot74() = 0; virtual void Slot75() = 0;
    virtual void Slot76() = 0; virtual void Slot77() = 0; virtual void Slot78() = 0; virtual void Slot79() = 0;
    virtual void Slot80() = 0; virtual void Slot81() = 0; virtual void Slot82() = 0; virtual void Slot83() = 0;
    virtual void Slot84() = 0; virtual void Slot85() = 0; virtual void Slot86() = 0; virtual void Slot87() = 0;
    virtual void Slot88() = 0; virtual void Slot89() = 0; virtual void Slot90() = 0; virtual void Slot91() = 0;
    virtual void Slot92() = 0; virtual void Slot93() = 0; virtual void Slot94() = 0; virtual void Slot95() = 0;
    virtual void AddRefHandle(void* pHandle) = 0; // slot 96 (+0x300)
};

extern IHandleNotifyService* g_pHandleNotifyService; // src: client.dll:0x111be48, server.dll:0x1254548

struct ResourceHandleRef_t {
    void* m_pHandle;
};

struct HandleOwnerNode_t {
    uint64_t m_HeaderWords[0x1a]; // +0x00..+0xd0
    void* m_pResourceHandle;      // +0xd0

    ResourceHandleRef_t CopyResourceHandle() const;
};
static_assert(offsetof(HandleOwnerNode_t, m_pResourceHandle) == 0xd0, "HandleOwnerNode_t::m_pResourceHandle");

ResourceHandleRef_t HandleOwnerNode_t::CopyResourceHandle() const {
    ResourceHandleRef_t out;
    out.m_pHandle = m_pResourceHandle;
    if (out.m_pHandle) {
        g_pHandleNotifyService->AddRefHandle(out.m_pHandle);
    }
    return out;
}
