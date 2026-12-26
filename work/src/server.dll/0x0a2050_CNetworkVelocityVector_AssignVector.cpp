// src: guess - CNetworkVelocityVector::operator=(const Vector&) (same layout as CNetworkOriginQuantizedVector,
//      see work/include/source2/networked_quantized_vectors.h and server.dll:0x44c620);
//      imp:vstdlib.dll!GetQuantizedFloatEncoderByIndex.
// Assigns each component of a Vector to m_vecValue and, when changed, clamps through the corresponding
// CNetworkedQuantizedFloat encoder, writes the clamped value back to m_vecValue, and notifies m_pChangeListener.
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/networked_quantized_float.h"

struct IQuantizedVectorChangeListener {
    virtual void NetworkStateChanged(void* pObject, int nOffset, int nElement, int16_t nArrayIndex) = 0;
};

struct CNetworkQuantizedVectorBase {
    CNetworkedQuantizedFloat& GetComponent(int nIndex) {
        if (nIndex == 0)
            return m_vecX;
        if (nIndex == 1)
            return m_vecY;
        return m_vecZ;
    }

    CNetworkQuantizedVectorBase& operator=(const Vector& src) {
        for (int i = 0; i < 3; ++i) {
            if (m_vecValue[i] != src[i]) {
                m_vecValue[i] = src[i];
                CNetworkedQuantizedFloat& qf = GetComponent(i);
                qf.Set(m_vecValue[i]);
                m_vecValue[i] = qf.m_flValue;
                CNetworkedQuantizedFloat& qfNotify = GetComponent(i);
                if (m_pChangeListener) {
                    int nOffset = static_cast<int>(reinterpret_cast<const uint8_t*>(&qfNotify) -
                                                   reinterpret_cast<const uint8_t*>(this));
                    m_pChangeListener->NetworkStateChanged(this, nOffset, -1, -1);
                }
            }
        }
        return *this;
    }

    Vector m_vecValue;                                // +0x00
    IQuantizedVectorChangeListener* m_pChangeListener; // +0x10
    CNetworkedQuantizedFloat m_vecX;                  // +0x18
    CNetworkedQuantizedFloat m_vecY;                  // +0x30
    CNetworkedQuantizedFloat m_vecZ;                  // +0x48
};
static_assert(sizeof(CNetworkQuantizedVectorBase) == 0x60, "CNetworkQuantizedVectorBase size");

CNetworkQuantizedVectorBase& AssignQuantizedVector(CNetworkQuantizedVectorBase* pDst, const Vector& src) {
    return (*pDst = src);
}
