#pragma once
// src: schema CNetworkVelocityVector, CNetworkOriginQuantizedVector (sizeof 0x60, fields m_vecX / m_vecY / m_vecZ at
//      +0x18 / +0x30 / +0x48, both modules); str "m_vecX", "m_vecY", "m_vecZ".
// Vectors networked as three quantized floats. The 0x18 bytes ahead of the components are a plain copy of the vector
// (constructed from vec3_origin, copied component by component) and a pointer the constructor clears; the entity
// constructor points it at the polymorphic helper object it places behind the member (server.dll:0x7cfba7:
// `m_vecVelocity + 0x10 = this + 0x2f8`).
// Constructors are out of line: CNetworkVelocityVector client.dll:0x314250 / server.dll:0x44ca80,
// CNetworkOriginQuantizedVector client.dll:0x313ef0 / server.dll:0x44c770. Copy assignment is implicit and expanded in the
// schema class ops (client.dll:0x314100, 0x313da0; server.dll:0x44c910, 0x44c620).
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h" // Vector
#include "networked_quantized_float.h"

struct CNetworkVelocityVector {
    CNetworkVelocityVector();

    Vector m_vecValue;               // +0x00 guess: name
    void* m_pChangeListener;         // +0x10 guess: name and pointee
    CNetworkedQuantizedFloat m_vecX; // +0x18
    CNetworkedQuantizedFloat m_vecY; // +0x30
    CNetworkedQuantizedFloat m_vecZ; // +0x48
};
static_assert(offsetof(CNetworkVelocityVector, m_vecX) == 0x18, "CNetworkVelocityVector::m_vecX offset");
static_assert(sizeof(CNetworkVelocityVector) == 0x60, "CNetworkVelocityVector size");

struct CNetworkOriginQuantizedVector {
    CNetworkOriginQuantizedVector();

    Vector m_vecValue;               // +0x00 guess: name
    void* m_pChangeListener;         // +0x10 guess: name and pointee
    CNetworkedQuantizedFloat m_vecX; // +0x18
    CNetworkedQuantizedFloat m_vecY; // +0x30
    CNetworkedQuantizedFloat m_vecZ; // +0x48
};
static_assert(offsetof(CNetworkOriginQuantizedVector, m_vecX) == 0x18, "CNetworkOriginQuantizedVector::m_vecX offset");
static_assert(sizeof(CNetworkOriginQuantizedVector) == 0x60, "CNetworkOriginQuantizedVector size");
