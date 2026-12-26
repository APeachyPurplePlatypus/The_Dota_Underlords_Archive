#pragma once
// src: str (17 network field serializer names of client.dll and server.dll, e.g. "simulationTimeSerializer", "ClampHealth", "cellx", "ehandle"); server.dll:0x3ad830, client.dll:0x262550.
#include <stddef.h>
#include <stdint.h>

struct NetFieldSerializeContext_t; // network_field_serializer_proxies.h
struct NetFieldValue_t;
struct NetFieldTextOutput_t;

// The functions of one serializer. guess: names of the types and of the parameters; what each one does is read from the bodies of client.dll "simulationTimeSerializer".
typedef int (*FnGetNetField_t)(NetFieldSerializeContext_t* pContext, void* pObject, NetFieldValue_t* pValue);          // stores value, type and count (0x262410)
typedef int (*FnSetRawNetField_t)(NetFieldSerializeContext_t* pContext, void* pObject, const void* pRawValue);         // no type check (0x262450)
typedef const void* (*FnNetFieldUnknown_t)();                                                                          // returns 0 everywhere (0x742a0)
typedef bool (*FnNetFieldPredicate_t)();                                                                               // returns true everywhere (0x74430)
typedef bool (*FnFormatNetField_t)(const void* pValue, NetFieldTextOutput_t* pOutput);                                 // false = no text form (0x74440, 0xa55060)
typedef const char* (*FnGetNetFieldSerializerName_t)();                                                                // the registered name (0x262540)
typedef int (*FnSetNetField_t)(NetFieldSerializeContext_t* pContext, void* pObject, const NetFieldValue_t* pValue);    // checks type and count first (0x27f2a0)

class INetworkSerializerRegistry {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void RegisterFieldSerializer(const char* pszName, uint32_t nFlags, int nVersion, int nPriority, FnGetNetField_t pfnGet, FnSetRawNetField_t pfnSetRaw,
                                         FnNetFieldUnknown_t pfnUnknown, FnNetFieldPredicate_t pfnPredicate, FnFormatNetField_t pfnFormat,
                                         FnGetNetFieldSerializerName_t pfnGetName, FnGetNetField_t pfnGetAgain, FnSetNetField_t pfnSet) = 0; // slot 9 (+0x48)
};

extern INetworkSerializerRegistry* g_pNetworkSerializerRegistry;
