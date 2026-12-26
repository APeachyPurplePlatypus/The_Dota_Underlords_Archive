// src: guess - release existing texture CStrongHandle and register new .vtex resource by name
// client.dll:0x851470 (255 B, build 552)

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/resource_strong_handle.h"

class ITextureResourceSystem {
public:
    virtual ResourceHandle_t FindOrRegisterResourceByName(const char* pszName, bool bAsync) = 0; // slot 0
};

bool IsNullOrEmpty(const char* psz);         // src: client.dll:0xbf1ed0
uint64_t GetExtensionFourCC(const char* psz); // src: client.dll:0xbf1c30

void SetTextureByName(CStrongHandle<InfoForResourceTypeCTextureBase>& hOut, const char* pszName) {
    hOut.~CStrongHandle();
    ITextureResourceSystem* pResSys = reinterpret_cast<ITextureResourceSystem*>(g_pResourceHandleUtils);
    if (!IsNullOrEmpty(pszName) && GetExtensionFourCC(pszName) == 0x78657476ULL) {
        ResourceHandle_t pBinding = pResSys->FindOrRegisterResourceByName(pszName, true);
        hOut.m_pBinding = pBinding;
        if (pBinding) {
            if (pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS) {
                g_pResourceHandleUtils->ResourceReferenceLeakTracking_AddRef(
                    pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(&hOut));
            }
            _InterlockedIncrement(&hOut.m_pBinding->m_nRefCount.m_value);
        }
    } else {
        hOut.m_pBinding = nullptr;
    }
}
