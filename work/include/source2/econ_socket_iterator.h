#pragma once
// src: RTTI (.?AVCSocketIterator@@ in server.dll & client.dll);
//      disasm server.dll:0x9c0290 & client.dll:0x918840 (98 B x2 = 196 B, exact-refs).
// Canonical Source 2 CSocketIterator header.

#include <stddef.h>
#include <stdint.h>

struct ISocketItemObj {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual bool IsLocked(); // slot 10 (+0x50)
};

struct SocketRefHolder_t {
    ISocketItemObj* m_pObj; // +0x00
};

struct SocketDesc_t {
    uint8_t m_OpaqueDesc[0x24]; // +0x00..+0x24 // RULE-EXCEPTION: filler-member, opaque socket descriptor fields before m_nFlags (+0x24)
    uint32_t m_nFlags;          // +0x24
};
static_assert(offsetof(SocketDesc_t, m_nFlags) == 0x24, "SocketDesc_t::m_nFlags offset");

struct SocketSlot_t {
    SocketRefHolder_t* m_pHolder; // +0x00
    SocketDesc_t* m_pDesc;        // +0x08
};
static_assert(sizeof(SocketSlot_t) == 0x10, "SocketSlot_t size");

class CSocketIterator {
public:
    CSocketIterator(uint32_t nMask);
    virtual bool OnIterate(SocketDesc_t* pDesc, SocketRefHolder_t* pHolder); // src: server.dll:0x9c0290, client.dll:0x918840

    SocketSlot_t m_Slots[0x20]; // +0x08..+0x208
    int32_t m_nCount;           // +0x208
    int32_t m_nValidCount;      // +0x20c
    uint32_t m_nMask;           // +0x210
    uint32_t m_nReserved214;    // +0x214
};
static_assert(offsetof(CSocketIterator, m_nCount) == 0x208, "CSocketIterator::m_nCount offset");
static_assert(offsetof(CSocketIterator, m_nMask) == 0x210, "CSocketIterator::m_nMask offset");
static_assert(sizeof(CSocketIterator) == 0x218, "CSocketIterator size");
