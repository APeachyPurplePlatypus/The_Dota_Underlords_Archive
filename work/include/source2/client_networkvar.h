#pragma once
// Client-side networked variable wrappers (Source SDK networkvar.h CNetworkVarBase / CNetworkColor32Base, without the
// server-side change notification).
// src: inline entity constructors in the client schema class ops: a networked member is default-constructed to zero and
//      an assignment in the constructor body only writes when the value differs (client.dll:0x7f8690 C_Func_LOD keeps
//      the zero store of m_nDisappearMaxDist merged into an 8-byte store before the body assigns 5800; 0x2ff710
//      C_ColorCorrection; 0x807ad0 C_ShadowControl compares three colour bytes before storing them); the write-on-change
//      assignment is also what the recorded input handlers need (work/src/client.dll/include/c_env_volumetric_fog_inputs.h).
#include <stdint.h>

#include "client_entities.h" // Color, Vector

template <class T>
class CNetworkVarBase {
public:
    CNetworkVarBase() { m_Value = 0; }

    const T& Set(const T& val) {
        if (m_Value != val) {
            m_Value = val;
        }
        return m_Value;
    }
    const T& operator=(const T& val) { return Set(val); }
    const T& operator=(const CNetworkVarBase<T>& val) { return Set(val.m_Value); }
    operator const T&() const { return m_Value; }
    const T& Get() const { return m_Value; }

    T m_Value;
};

// src: Source SDK networkvar.h CNetworkColor32Base (SetVal writes on change); client.dll:0x807ad0 C_ShadowControl,
//      0x277a90 C_EnvSky: the member constructor zeroes the Color with one 32-bit store, then sets the four components
//      through the write-on-change setter (bytes 1..3 are compared before they are stored).
class CNetworkColor32 {
public:
    CNetworkColor32() { SetColor(0, 0, 0, 0); }

    void SetR(uint8_t val) { SetVal(m_Value.r, val); }
    void SetG(uint8_t val) { SetVal(m_Value.g, val); }
    void SetB(uint8_t val) { SetVal(m_Value.b, val); }
    void SetA(uint8_t val) { SetVal(m_Value.a, val); }
    void SetColor(uint8_t rVal, uint8_t gVal, uint8_t bVal, uint8_t aVal) {
        SetR(rVal);
        SetG(gVal);
        SetB(bVal);
        SetA(aVal);
    }
    const Color& Get() const { return m_Value; }

    Color m_Value;

private:
    void SetVal(uint8_t& out, const uint8_t& in) {
        if (out != in) {
            out = in;
        }
    }
};
static_assert(sizeof(CNetworkColor32) == 4, "CNetworkColor32 size");

// src: Source SDK networkvar.h CNetworkVectorBase (NetworkVarConstruct( Vector& ) zeroes z, y, x: the inline constructors
//      store the upper 8 bytes first, then x).
template <class T>
class CNetworkVectorBase {
public:
    CNetworkVectorBase() { m_Value.x = m_Value.y = m_Value.z = 0.0f; }
    operator const T&() const { return m_Value; }
    const T& Get() const { return m_Value; }

    T m_Value;
};
