#pragma once
// src: RTTI (.?AVIEconItemDescription@@ in client.dll);
//      disasm client.dll:0x930c70 (66 B, Track B legacy src=None rebind).
// Canonical Source 2 IEconItemDescription header.

#include <stddef.h>
#include <stdint.h>

struct CEconItemDescriptionBlock {
    void* m_pElements;          // +0x00
    int32_t m_nCount;           // +0x08
    int32_t m_nCapacity;        // +0x0c
    void* m_pAllocInfo;         // +0x10

    ~CEconItemDescriptionBlock(); // src: client.dll:0x924e00
};
static_assert(sizeof(CEconItemDescriptionBlock) == 0x18, "CEconItemDescriptionBlock size");

class IEconItemDescription {
public:
    virtual ~IEconItemDescription(); // src: client.dll:0x930c70 (??_G, 66 B)

    CEconItemDescriptionBlock m_Lines; // +0x08..+0x20
};
static_assert(offsetof(IEconItemDescription, m_Lines) == 0x08, "IEconItemDescription::m_Lines");
static_assert(sizeof(IEconItemDescription) == 0x20, "IEconItemDescription size");
