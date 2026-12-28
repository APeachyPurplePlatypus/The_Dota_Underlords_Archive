#pragma once
// An entity output that carries a vector. src: public Source SDK game/server/entityoutput.h COutputVector.
#include "server_entities.h"
#include "entity_io.h"

template <>
class CEntityOutputTemplate<Vector> : public CEntityIOOutput {
public:
    // The value refers to the given vector instead of copying it (server.dll:0x981370).
    void Set(Vector vector, CEntityInstance* pActivator, CEntityInstance* pCaller) {
        m_Value.Free();
        m_Value.m_type = FIELD_VECTOR;
        m_Value.m_pData = &vector;
        FireOutputInternal(pActivator, pCaller, &m_Value, 0.0f);
    }
};
static_assert(sizeof(CEntityOutputTemplate<Vector>) == 0x28, "CEntityOutputTemplate<Vector> size");
