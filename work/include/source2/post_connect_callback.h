#pragma once
// src: RTTI .?AVCPostConnectCallback@@ (vtable client.dll:0xcb8910, one slot); constructor client.dll:0xaa6b40, which puts
//      the object at the head of a list with its priority and its running number. guess: member and parameter names.
#include <stdint.h>

class CPostConnectCallback {
public:
    explicit CPostConnectCallback(int32_t nPriority); // src: client.dll:0xaa6b40
    virtual int32_t Init() = 0;                       // slot 0; the overrides return an InitReturnVal_t value (1 = done). guess: name

    CPostConnectCallback* m_pNext; // +0x08
    int32_t m_nPriority;           // +0x10
    int32_t m_nOrder;              // +0x14
};
static_assert(sizeof(CPostConnectCallback) == 0x18, "CPostConnectCallback size");
