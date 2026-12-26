#pragma once
// src: the callbacks that the 17 network field serializer registrations pass (work/src/tus/network_field_serializer_instances.cpp,
//      e.g. str "gameSceneNodeStepSimulationOriginSerializer", "cellx", "posx", "angle_normalize_positive").
// guess: all names below; the layout is what the callbacks read and write.
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"

enum NetFieldValueType_t {
    NET_FIELD_VALUE_INT = 1,   // cellx / celly / cellz
    NET_FIELD_VALUE_FLOAT = 3, // posx, the origin and angle serializers
};

// The value a serializer reads out of the entity: up to three floats or one integer, then the component count and the type.
struct NetFieldValue_t {
    union {
        float m_flComponents[10];
        uint64_t m_ulInteger;
    };
    int m_nComponents; // +0x28
    int m_nType;       // +0x2c NetFieldValueType_t

    void SetInteger(uint64_t ulValue) {
        m_ulInteger = ulValue;
        m_nType = NET_FIELD_VALUE_INT;
        m_nComponents = 1;
    }
    void SetFloat(float flValue) {
        m_flComponents[0] = flValue;
        m_nType = NET_FIELD_VALUE_FLOAT;
        m_nComponents = 1;
    }
    void SetFloat3(float x, float y, float z) {
        m_flComponents[0] = x;
        m_flComponents[1] = y;
        m_flComponents[2] = z;
        m_nType = NET_FIELD_VALUE_FLOAT;
        m_nComponents = 3;
    }
};
static_assert(offsetof(NetFieldValue_t, m_nComponents) == 0x28, "NetFieldValue_t::m_nComponents");
static_assert(offsetof(NetFieldValue_t, m_nType) == 0x2c, "NetFieldValue_t::m_nType");

struct NetFieldSerializeContext_t {
    void* m_pUnk00;       // +0x00
    void* m_pTarget;      // +0x08 written by the "set" callbacks
    void* m_pSource;      // +0x10 read by the "get" callbacks
    const void* m_pField; // +0x18 read by "angle_normalize_positive"
    int m_nUnk20;         // +0x20 not read yet
    int m_nEntityIndex;   // +0x24 the entity being sent (server "cellx" and "posx" callbacks, server.dll:0x7698af)
};
static_assert(offsetof(NetFieldSerializeContext_t, m_pField) == 0x18, "NetFieldSerializeContext_t::m_pField");
static_assert(offsetof(NetFieldSerializeContext_t, m_nEntityIndex) == 0x24, "NetFieldSerializeContext_t::m_nEntityIndex");
