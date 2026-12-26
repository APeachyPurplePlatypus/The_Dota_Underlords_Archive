#pragma once
// CResourceName: a resource path with its type. src: public/resourcefile/resourcename.h, tier1/resourcename.cpp;
//      host.dll:0x29be30, server.dll:0xbcf760, client.dll:0xbf1510. The type is ResourceType_t: every caller passes characters
//      as a number ('vpcf' client.dll:0x6e854e, server.dll:0x2ccd70; 'vmdl' server.dll:0x9340e0) or a 64-bit member (client.dll:0x6ff75c).
#include <stddef.h>
#include <stdint.h>

#include "../resource_strong_handle.h"
#include "kv3_textparser.h"

static const ResourceType_t RESOURCE_TYPE_MATERIAL = 0x74616d76;        // "vmat" guess: name
static const ResourceType_t RESOURCE_TYPE_PARTICLE_SYSTEM = 0x66637076; // "vpcf" guess: name
static const ResourceType_t RESOURCE_TYPE_TEXTURE = 0x78657476;         // "vtex" guess: name

// guess: name. Normalises the path in a CBufferString and gives it the extension of a type (see tier1_resourcename_fixup.cpp).
bool FixupResourceNameWithType(CBufferString* pName, ResourceType_t nType, bool bForce); // src: server.dll:0xbd05b0, client.dll:0xbf1ee0

class CResourceName {
public:
    CBufferStringFixed<200> m_sName; // +0x00
    uint64_t m_nResourceID;          // +0xD0
    ResourceType_t m_nExtHash;       // +0xD8 the type; compared at client.dll:0xbf15a0

    explicit CResourceName(const char* pszName);               // src: host.dll:0x29be30 (52B x3), client.dll:0xbf14d0
    CResourceName(const char* pszName, ResourceType_t nType);  // src: server.dll:0xbcf760, client.dll:0xbf1510
    bool Set(const char* pszName);                             // src: host.dll:0x29c280
    bool IsEmpty() const;                                      // src: client.dll:0xbf1ed0 guess: name
    bool IsType(ResourceType_t nType) const;                   // src: client.dll:0xbf15a0 guess: name
};
static_assert(offsetof(CResourceName, m_nResourceID) == 0xD0, "CResourceName::m_nResourceID offset");
static_assert(sizeof(CResourceName) == 0xE0, "CResourceName size");
