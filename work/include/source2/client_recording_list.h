#pragma once
// src: RTTI (.?AVCRecordingList@@ in client.dll:0x7c2fe0)
// Canonical Source 2 CRecordingList header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

class CRecordingList {
public:
    virtual ~CRecordingList() {}
    int32_t m_nCount;     // +0x08
    uint32_t m_nPad0C;    // +0x0c
    int32_t* m_pElements; // +0x10

    void Remove(int32_t nId); // src: client.dll:0x7c2fe0
};
static_assert(offsetof(CRecordingList, m_nCount) == 0x08, "m_nCount");
static_assert(offsetof(CRecordingList, m_pElements) == 0x10, "m_pElements");
