// src: RTTI (.?AVCSchemaAttributeType_Socket@@ in server.dll & client.dll);
//      str "gem_def_index", "gem_def_index: %u";
//      server.dll:0x9a42d0 (255 B), client.dll:0x8fc940 (255 B),
//      server.dll:0x3c6840 (sscanf, 81 B), client.dll:0x0905a0 (sscanf, 81 B).
// Reconstructed Source 2 Translation Unit: CSchemaAttributeType_Socket::BConvertStringToAttribValue
// Canonical recipe: area=engine/game (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include <stdio.h>
#include <string.h>

#include "source2/schema_attr_socket_string.h"

bool CSchemaAttributeType_SocketStringOps::BConvertStringToAttribValue(
    const CEconItemAttributeDefinition* /*pAttrDef*/,
    const char* pszVal,
    ISocketAttributeValue** ppOut) const { // src: server.dll:0x9a42d0, client.dll:0x8fc940 (255 B)
    std::string str(pszVal);
    uint32_t unGemDefIndex = 0;
    const char* pszFound = strstr(str.c_str(), "gem_def_index");
    if (pszFound) {
        sscanf(pszFound, "gem_def_index: %u", &unGemDefIndex);
    }
    CAutoPtrSocket<IEconItemSocketBuilder> pBuilder(CreateEconItemSocketBuilder(unGemDefIndex));
    pBuilder->ParseFromString(str);
    *ppOut = pBuilder->BuildSocket();
    return true;
}
