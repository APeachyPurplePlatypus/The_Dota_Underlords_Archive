// src: server.dll:0x3b0b60 / client.dll:0x074490 (CEnvTimeOfDayPreviewer::GetTypeInfo, 222 B).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, /d2OptimizeMagicStatics-).
// Isolated in its own TU because static-local guard uses inline jle TLS check (< 0xb0fe80).

#include "source2/tod_previewer.h"

static const unsigned int GetIToolObjectTypeID() {
    static const unsigned int s_nID = ReflectionHashFuncSig("const unsigned int __cdecl IToolObject::MyTypeID(void)");
    return s_nID;
}

Reflection::Detail::TypeInfoT<IToolObject>* CEnvTimeOfDayPreviewer::GetTypeInfo() {
    static Reflection::Detail::TypeInfoT<IToolObject> s_TypeInfo("IToolObject", GetIToolObjectTypeID());
    return &s_TypeInfo;
}
