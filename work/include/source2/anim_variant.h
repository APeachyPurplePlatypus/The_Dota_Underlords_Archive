#pragma once
// Animation-graph parameter value: a tagged 16-byte variant passed by const reference to
// CBaseAnimating::SetGraphParameter (server.dll:0x6f5990).
// src: server.dll:0x6f6340 / 0x6f63f0 / 0x6f6390 / 0x6f6440 (SetGraphParameterBool / Int / Float / Vector build one on
//      the stack: value at +0x00, type byte at +0x0c = 1 / 3 / 4 / 5).
#include <stddef.h>
#include <stdint.h>
// Needs a complete Vector: include the entity headers (server_entities.h / client_entities.h) or mathlib_types.h first
// (this header includes neither, because the two define the same class; see mathlib_types.h).

// guess: enum and enumerator names follow the public Source 2 schema enum AnimParamType_t (uint8), whose values
//        agree with the four type bytes stored here (bool 1, int 3, float 4, vector 5); 2 is the enum type of the
//        "SetGraphParameterEnum" script binding.
enum AnimParamType_t : uint8_t {
    ANIMPARAM_UNKNOWN = 0,
    ANIMPARAM_BOOL = 1,
    ANIMPARAM_ENUM = 2,
    ANIMPARAM_INT = 3,
    ANIMPARAM_FLOAT = 4,
    ANIMPARAM_VECTOR = 5,
};

// guess: class and member names (public Source 2 CAnimVariant); layout from the four setters.
class CAnimVariant {
public:
    CAnimVariant(bool bValue) : m_type(ANIMPARAM_BOOL) { m_bool = bValue; }
    CAnimVariant(int nValue) : m_type(ANIMPARAM_INT) { m_int = nValue; }
    CAnimVariant(float flValue) : m_type(ANIMPARAM_FLOAT) { m_float = flValue; }
    CAnimVariant(const Vector& vValue) : m_type(ANIMPARAM_VECTOR) {
        m_vector[0] = vValue.x;
        m_vector[1] = vValue.y;
        m_vector[2] = vValue.z;
    }

    union {
        bool m_bool;
        int m_int;
        float m_float;
        float m_vector[3];
    };                      // +0x00
    AnimParamType_t m_type; // +0x0c
};
static_assert(offsetof(CAnimVariant, m_type) == 0x0c, "CAnimVariant::m_type");
static_assert(sizeof(CAnimVariant) == 0x10, "CAnimVariant size");
