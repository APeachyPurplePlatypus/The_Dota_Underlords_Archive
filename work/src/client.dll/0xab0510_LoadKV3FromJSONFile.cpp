// src: str "Missing file '%s'" (client.dll:0xab0510, server.dll:0xb63dc0, 217 B x2); kv3lib JSON file loader:
//      reads the file through g_pFullFileSystem->ReadFile into a text CUtlBuffer, then hands the text to
//      LoadKV3FromJSON (client.dll:0xab02e0). Name and (kv, error, path, filename) parameter order as declared in the
//      public Source 2 SDK keyvalues3.h (LoadKV3FromJSONFile); this build has no trailing flags argument.
//      CUtlStringKV3 is kv3.h's declaration of tier1 CUtlString (with Format).
// Canonical recipe: area=tier1 (14.29.30037, --profile valve, /fp:fast).
#include "../../include/source2/tier1/kv3.h"
#include "../../include/source2/tier1/utlbuffer.h"
#include "../../src/client.dll/include/i8_util_kvfile.h"

bool LoadKV3FromJSON(KeyValues3* pKV, CUtlStringKV3* pError, const char* pszInput, const char* pszName); // src: client.dll:0xab02e0

bool LoadKV3FromJSONFile(KeyValues3* pKV, CUtlStringKV3* pError, const char* pszPath, const char* pszFilename) { // src: client.dll:0xab0510
    CUtlBuffer buf(0, 0, CUtlBuffer::TEXT_BUFFER);
    if (!g_pFullFileSystem->ReadFile(pszFilename, pszPath, buf)) {
        if (pError) {
            pError->Format("Missing file '%s'", pszFilename);
        }
        return false;
    }
    return LoadKV3FromJSON(pKV, pError, (const char*)buf.Base(), pszFilename);
}
