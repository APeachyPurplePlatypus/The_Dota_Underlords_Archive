// src: RTTI (.?AVCStylePropertyTransform3D@panorama@@ in client.dll), str "none" @ 0xd1bf00, "\n" @ 0xd51058
// client.dll:0xb4d140 CStylePropertyTransform3D::GetValueAsString (285 B, 3-chunk CHAININFO):
//   "none" when there are no transforms, otherwise each transform written through FUN_00b33490,
//   separated by newlines. Declared on a local ops class because the shared header is frozen.
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, panorama area, no extra flags)

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/panorama_style_p16.h"

namespace panorama {

extern void FUN_00b33490(CStyleBufferString* pOut, CTransform3D* pTransform); // src: client.dll:0xb33490

class CStylePropertyTransform3DStringOps : public CStylePropertyTransform3D {
public:
    void GetValueAsString(CStyleBufferString* pOut); // src: client.dll:0xb4d140
};

void CStylePropertyTransform3DStringOps::GetValueAsString(CStyleBufferString* pOut) {
    if (m_vecTransforms.m_Size == 0) {
        pOut->AppendInline("none");
        return;
    }
    for (int32_t i = 0; i < m_vecTransforms.m_Size; ++i) {
        if (i > 0) {
            pOut->AppendInline("\n");
        }
        FUN_00b33490(pOut, m_vecTransforms.m_Memory.m_pMemory[i]);
    }
}

} // namespace panorama
