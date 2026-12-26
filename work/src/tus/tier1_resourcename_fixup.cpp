// src: tier1 resourcename.cpp range (server.dll:0xbcf720..0xbd06f0, client.dll:0xbf14d0..0xbf2180), next to
//      CResourceName::CResourceName (server.dll:0xbcf720).
// FUN_bcfc00: server.dll:0xbcfc00 (89 B), client.dll:0xbf19b0.  FUN_bd03f0: server.dll:0xbd03f0 (98 B).
#include "../../include/source2/tier0/bufferstring.h"
#include "../../include/source2/resource_strong_handle.h"

// guess: names. 0xbcf950 normalises the path held in a CBufferString (absolute-path test, extension lookup);
// 0xbd05b0 does the same and then forces an extension (it calls 0xbcf950 and CBufferString::SetExtension).
bool FixupResourceName(CBufferString& name);                                                    // src: server.dll:0xbcf950
bool FixupResourceNameWithType(CBufferString* pName, ResourceType_t nType, bool bForce);         // src: server.dll:0xbd05b0

// src: server.dll:0xbcfc00
bool FixupResourceName(const char* pName, CBufferString* pOut) {
    if (!pName) {
        pName = "";
    }
    pOut->Set(pName);
    return FixupResourceName(*pOut);
}

// src: server.dll:0xbd03f0
bool SetResourceNameWithType(CBufferString* pName, const char* pString, ResourceType_t nType) {
    pName->Set(pString);
    return FixupResourceNameWithType(pName, nType, true);
}
