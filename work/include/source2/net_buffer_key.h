#pragma once
// NetBufferKey_t: the key of the table of net buffers, in its own header so that a source can use it with either hash table header.
#include <stdint.h>

// The buffers the server keeps up to date, by type and id. guess: names
struct NetBufferKey_t {
    int32_t m_nType; // EDACNetBuffer
    uint32_t m_nID;

    bool operator==(const NetBufferKey_t& other) const { return m_nType == other.m_nType && m_nID == other.m_nID; }
};
