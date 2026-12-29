// src: RTTI (.?AVCNavArea@@ in server.dll, vtable 0xc794f8 slot 24 at 0xbba500);
//      str ("NavAttributes" at server.dll:0xc79648);
//      guess: CollectAttributes method name (exports serializable nav attribute bits as key/value strings).
// Reconstructed Source 2 server CNavArea::CollectAttributes (server.dll:0xbba500, 618 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#include "source2/navlib_volumes.h"
#include "source2/tier1/utlstring.h"

// src: guess - collects all serializable nav attributes set on this area as ("NavAttributes", name) pairs (server.dll:0xbba500, 618 B)
void CNavArea::CollectAttributes(void* pUnused, CUtlVector<CUtlString>& vecKeys, CUtlVector<CUtlString>& vecVals) {
    (void)pUnused;
    CNavAttrMask mask = GetSerializableAttributeMask();
    for (int i = 0; i < 64; ++i) {
        uint64_t nBit = 1ULL << i;
        if ((mask.m_nBits & nBit) && (m_nAttributeFlags & nBit)) {
            const char* pszName = NavAttributeBitToString(nBit);
            if (pszName) {
                vecKeys.AddToTail(CUtlString("NavAttributes"));
                vecVals.AddToTail(CUtlString(pszName));
            }
        }
    }
}
