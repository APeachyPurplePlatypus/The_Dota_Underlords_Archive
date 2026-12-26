#pragma once
// src: Source 2 networked-field wrapper (RTTI NetworkVar_<field> : CNetworkVarBase<T, ...>) as it appears in schema classes:
// the field holds only the value; Set() compares, notifies the owning entity through its NetworkStateChanged virtual
// (slot 20, +0xa0) with the field offset, then stores. The owner is found by subtracting the field offset from this.
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_entities.h"

template <class T, class TOuter, size_t FieldOffset>
class CNetworkVarBase {
public:
    const T& Get() const { return m_Value; }
    void Set(const T& value) {
        if (m_Value != value) {
            NetworkStateChanged(FieldOffset, ChangeAccessorFieldPathIndex_t());
            m_Value = value;
        }
    }
private:
    void NetworkStateChanged(size_t nOffset, ChangeAccessorFieldPathIndex_t path) {
        TOuter* pOuter = reinterpret_cast<TOuter*>(reinterpret_cast<char*>(this) - nOffset);
        pOuter->NetworkStateChanged(nOffset, -1, path);
    }
    T m_Value;
};
