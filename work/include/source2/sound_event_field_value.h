#pragma once
// The typed value that sound event fields are set from and read into, in both modules.
// src: client.dll:0x86edc0; server.dll:0x94ce4c..0x94ce84, 0x95ca90..0x95cb05, 0x95cb3c..0x95cba9.
#include <stdint.h>
#include <string.h>

#include "tier0_memalloc.h"

class Vector;

// Small values are stored in place, larger ones on the heap.
struct SoundEventFieldValue_t { // guess: names
    enum { TYPE_UINT32 = 2, TYPE_FLOAT = 8, TYPE_VECTOR = 10, TYPE_SYMBOL = 15, TYPE_NONE = 0xff };

    explicit SoundEventFieldValue_t(float flDefault) {
        m_nElementSize = sizeof(float);
        m_nType = TYPE_FLOAT;
        m_pHeapData = nullptr;
        m_nSize = sizeof(float);
        memcpy(m_InlineData, &flDefault, sizeof(float));
    }
    explicit SoundEventFieldValue_t(const uint32_t& nValue) { // src: server.dll:0x936c45..0x936c65
        m_nElementSize = sizeof(uint32_t);
        m_nType = TYPE_UINT32;
        m_pHeapData = nullptr;
        m_nSize = sizeof(uint32_t);
        memcpy(m_InlineData, &nValue, sizeof(uint32_t));
    }
    explicit SoundEventFieldValue_t(const uint16_t& nSymbol) { // src: server.dll:0x95251c..0x952532
        m_nElementSize = sizeof(uint16_t);
        m_nType = TYPE_SYMBOL;
        m_pHeapData = nullptr;
        m_nSize = sizeof(uint16_t);
        memcpy(m_InlineData, &nSymbol, sizeof(uint16_t));
    }
    explicit SoundEventFieldValue_t(const Vector& vecValue); // server_sound_event_params.h
    SoundEventFieldValue_t(uint8_t nType, uint32_t nElementSize) { // empty; src: server.dll:0x406f56..0x406f64
        m_nElementSize = nElementSize;
        m_nType = nType;
        m_pHeapData = nullptr;
        m_nSize = 0;
    }
    ~SoundEventFieldValue_t() {
        if (m_nSize > sizeof(m_InlineData)) {
            g_pMemAlloc->Free(m_pHeapData);
        }
        // server.dll:0x9575c4..0x9575cc, 0x936d1c..0x936d37
        m_nType = TYPE_NONE;
        m_nElementSize = 0;
        m_nSize = 0;
        m_pHeapData = nullptr;
    }
    void SetSymbol(uint16_t nSymbol) { // src: server.dll:0x406f72..0x406fa6
        void* pData;
        if (m_nSize >= sizeof(nSymbol)) {
            pData = const_cast<void*>(Data());
        } else {
            m_nSize = sizeof(nSymbol);
            pData = m_InlineData;
        }
        if (pData) {
            *static_cast<uint16_t*>(pData) = nSymbol;
        }
    }
    const void* Data() const {
        if (m_nSize > sizeof(m_InlineData)) {
            return m_pHeapData;
        }
        return m_nSize ? m_InlineData : nullptr;
    }

    uint8_t m_nType;         // +0x00
    uint32_t m_nElementSize; // +0x04
    uint32_t m_nSize;        // +0x08
    union {                  // +0x10
        void* m_pHeapData;
        uint8_t m_InlineData[8];
    };
};
static_assert(sizeof(SoundEventFieldValue_t) == 0x18, "SoundEventFieldValue_t size");
