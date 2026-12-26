#pragma once
// src: disasm server.dll:0xb0c950 / client.dll:0xa3f6a0 (RestoreFromBinaryBuffer, 703 B x2) and
//      server.dll:0xb0a6e0 / client.dll:0xa3d430 (RestoreActor, 647 B x2);
//      public Source SDK choreoscene.cpp / choreoactor.cpp.
//      guess: CChoreoSceneBinaryLoader class and helper method names.

#include "choreo_scene.h"
#include "tier1/utlbuffer.h"

// src: public SDK tier1/utlbuffer.h; inlined at 0xb0c9ea / 0xb0a741 while GetUnsignedShort stays out of line (0xa55930).
inline unsigned char CUtlBuffer::GetUnsignedChar() {
    unsigned char c;
    if (!IsText()) {
        GetTypeBin(c);
    } else {
        c = (unsigned char)GetUnsignedShort();
    }
    return c;
}

class IChoreoStringPool {
public:
    virtual CUtlString GetString(int id) = 0;
};

// src: guess - binary scene loader holding scene and string pool (server.dll:0xb0c950, 0xb0a6e0)
class CChoreoSceneBinaryLoader {
public:
    bool RestoreFromBinaryBuffer(CUtlBuffer& buf, const char* pszFileName); // src: server.dll:0xb0c950 / client.dll:0xa3f6a0

private:
    bool RestoreEvent(int version, CUtlBuffer& buf, CChoreoEvent* pEvent); // src: server.dll:0xb0afb0
    bool RestoreActor(int version, CUtlBuffer& buf, CChoreoActor* pActor); // src: server.dll:0xb0a6e0 / client.dll:0xa3d430
    bool RestoreCurve(int version, CUtlBuffer& buf, CCurveData* pCurve);   // src: server.dll:0xb0a970

    CChoreoScene* m_pScene;        // +0x00
    IChoreoStringPool* m_pStrings; // +0x08
};
