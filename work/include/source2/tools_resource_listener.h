#pragma once

#include <stdint.h>

// src: guess - resource change records consumed by the secondary listener
// at client.dll:0x2a9f80 and server.dll:0x3e72a0. Offset zero is unconfirmed.
struct BodyResourceChange_t {
    const void* m_pContext;
    uint64_t m_nResourceId;
    uint64_t m_nResourceType;
    int m_nChange;
};
static_assert(sizeof(BodyResourceChange_t) == 0x20, "resource change stride");

class IToolsResourceListener { // RTTI name
public:
    virtual void OnResourceChanges(const BodyResourceChange_t* changes, int count) = 0;
};
