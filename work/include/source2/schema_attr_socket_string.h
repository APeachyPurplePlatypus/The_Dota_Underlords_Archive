#pragma once
// src: RTTI (.?AVCSchemaAttributeType_Socket@@ in server.dll & client.dll);
//      str "gem_def_index", "gem_def_index: %u";
//      server.dll:0x9a42d0 (255 B), client.dll:0x8fc940 (255 B),
//      server.dll:0x3c6840 (sscanf, 81 B), client.dll:0x0905a0 (sscanf, 81 B).
// Standalone Source 2 CSchemaAttributeType_Socket string conversion header
// (reads frozen source2/schema_attr_types_g9.h read-only).

#include <stddef.h>
#include <stdint.h>
#include <string>

#include "source2/schema_attr_types_g9.h"

class CEconItemAttributeDefinition;

class IEconItemSocketBuilder {
public:
    virtual ~IEconItemSocketBuilder();                      // slot 0 (+0x00)
    virtual ISocketAttributeValue* BuildSocket() = 0;       // slot 1 (+0x08)
    virtual void ParseFromString(const std::string&) = 0;   // slot 2 (+0x10)
};

extern IEconItemSocketBuilder* CreateEconItemSocketBuilder(uint32_t unGemDefIndex); // src: server.dll:0x9be080

template <class T>
class CAutoPtrSocket {
public:
    T* m_p;
    explicit CAutoPtrSocket(T* p) : m_p(p) {}
    ~CAutoPtrSocket() {
        if (m_p) {
            delete m_p;
        }
    }
    T* operator->() const { return m_p; }
};

class CSchemaAttributeType_SocketStringOps : public CSchemaAttributeType_Socket {
public:
    virtual bool BConvertStringToAttribValue(
        const CEconItemAttributeDefinition* pAttrDef,
        const char* pszVal,
        ISocketAttributeValue** ppOut) const; // src: server.dll:0x9a42d0, client.dll:0x8fc940 (255 B)
};
