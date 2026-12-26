// src: guess - CNetworkOriginQuantizedVector variant with -64..64/0..128 encoders (client.dll:0x08c820, 0x08c690, 0x08c910, 0x08bd10)
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h" // Vector, vec3_origin
#include "source2/networked_quantized_float.h"

class INetworkStateChanged {
public:
    virtual void NetworkStateChanged(void* pVar, uint32_t nOffset, int32_t nArrayIndex, int16_t nSubIndex) = 0;
};

struct CNetworkQuantizedVecTest {
    Vector m_vecValue;                 // +0x00
    INetworkStateChanged* m_pParent;   // +0x10
    CNetworkedQuantizedFloat m_vecX;   // +0x18
    CNetworkedQuantizedFloat m_vecY;   // +0x30
    CNetworkedQuantizedFloat m_vecZ;   // +0x48

    CNetworkQuantizedVecTest();
    CNetworkQuantizedVecTest(const CNetworkQuantizedVecTest& other);
    CNetworkQuantizedVecTest& operator=(const CNetworkQuantizedVecTest& other);

    CNetworkedQuantizedFloat& GetComponent(int i) {
        if (i == 0) return m_vecX;
        if (i == 1) return m_vecY;
        return m_vecZ;
    }

    void SetComponent(int i, float flVal) {
        m_vecValue[i] = flVal;
        CNetworkedQuantizedFloat& qf = GetComponent(i);
        qf.Set(m_vecValue[i]);
        m_vecValue[i] = qf;
        CNetworkedQuantizedFloat& qfOff = GetComponent(i);
        if (m_pParent) {
            uint32_t nOffset = static_cast<uint32_t>(
                reinterpret_cast<uintptr_t>(&qfOff) - reinterpret_cast<uintptr_t>(this));
            m_pParent->NetworkStateChanged(this, nOffset, -1, -1);
        }
    }
};
static_assert(sizeof(CNetworkQuantizedVecTest) == 0x60, "CNetworkQuantizedVecTest size");

// src: client.dll:0x08c690 (392 B)
CNetworkQuantizedVecTest::CNetworkQuantizedVecTest()
    : m_vecValue(vec3_origin)
    , m_pParent(nullptr)
    , m_vecX("m_vecX", 10, 4, -64.0f, 64.0f)
    , m_vecY("m_vecY", 10, 4, -64.0f, 64.0f)
    , m_vecZ("m_vecZ", 20, 4, 0.0f, 128.0f) {
}

// src: client.dll:0x08c820 (226 B)
CNetworkQuantizedVecTest& CNetworkQuantizedVecTest::operator=(const CNetworkQuantizedVecTest& other) {
    for (int i = 0; i < 3; ++i) {
        if (m_vecValue[i] != other.m_vecValue[i]) {
            SetComponent(i, other.m_vecValue[i]);
        }
    }
    return *this;
}

// src: client.dll:0x08c910 (416 B)
CNetworkQuantizedVecTest::CNetworkQuantizedVecTest(const CNetworkQuantizedVecTest& other)
    : m_vecValue(vec3_origin)
    , m_pParent(nullptr)
    , m_vecX("m_vecX", 10, 4, -64.0f, 64.0f)
    , m_vecY("m_vecY", 10, 4, -64.0f, 64.0f)
    , m_vecZ("m_vecZ", 20, 4, 0.0f, 128.0f) {
    *this = other;
}
