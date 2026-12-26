// src: RTTI .?AVCSource2Client@@, vtable client.dll:0xe82b28 slot 78; str "input_forceuser"
#include "../../include/source2/client_entities.h"
#include "../../include/source2/convar_bitbuf_p21.h"

// The mouse movement since the last sample. guess: names
extern float g_flAccumulatedMouseX; // src: client.dll:0x1158ab8
extern float g_flAccumulatedMouseY; // src: client.dll:0x1158abc

// The reference of the convar, with the destructor the shipped code registers (client.dll:0xc7ecd0).
class CConVarRef : public CConVarRefInit {
public:
    explicit CConVarRef(const char* pszName) : CConVarRefInit(pszName) {}
    ~CConVarRef(); // src: client.dll:0xbf98e0
};

// client.dll:0x818b90 (179 B)
void CSource2Client::AccumulateMouse(int nDeltaX, int nDeltaY) {
    static CConVarRef input_forceuser("input_forceuser");
    g_flAccumulatedMouseX += nDeltaX;
    g_flAccumulatedMouseY += nDeltaY;
}
