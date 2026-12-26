// src: disasm / public Source SDK filesystem.h + tier1/utlbuffer.h (client.dll:0xa253b0, 214 B)
// guess: SaveObjectToFile (serializes object into CUtlBuffer via 0xa25490, then writes to filesystem)

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/filesystem.h"
#include "source2/tier1/utlbuffer.h"

extern bool SerializeToUtlBuffer(void* pObj, CUtlBuffer* pBuf, int nFlags); // src: client.dll:0xa25490

// client.dll:0xa253b0 (214 B)
bool SaveObjectToFile(void* pObj, const char* pszFilename, int nFlags)
{
    CUtlBuffer buf(0, 0, 0);
    if (!SerializeToUtlBuffer(pObj, &buf, nFlags)) {
        return false;
    }

    FileHandle_t hFile = filesystem->Open(pszFilename, "wb", nullptr);
    if (!hFile) {
        return false;
    }

    filesystem->Write(buf.Base(), buf.TellPut(), hFile);
    filesystem->Close(hFile);
    return true;
}
