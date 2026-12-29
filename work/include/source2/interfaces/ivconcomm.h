#pragma once
// src: interface name "VConComm001" (interface table client.dll:0xcb7b38, pointer 0x111bcd0); the only slot that client.dll calls is
//      16, with a four character tag, a version, a size and the data ('ANTF' 0x81cac1, 0x880a0e; 'CMND' 0x2b27ea).
//      The parameters agree with RTTI .?AVIVConCommDataReceived@@ OnVConCommDataReceived(tag, version, size, data).
#include <stdint.h>
#include "iapp_system.h"

class IVConCommDataReceived;

class IVConComm : public IAppSystem {
public:
    virtual void VConCommSlot11() = 0;
    virtual void VConCommSlot12() = 0;
    virtual void VConCommSlot13() = 0;
    virtual void RegisterDataReceived(uint32_t nTag, int nVersion, IVConCommDataReceived* pCallback) = 0; // slot 14 (+0x70) // guess: name
    virtual void VConCommSlot15() = 0;
    virtual void SendData(uint32_t nTag, int nVersion, int nSize, const void* pData) = 0; // slot 16 (+0x80) // guess: name
};

extern IVConComm* g_pVConComm; // src: client.dll:0x111bcd0
