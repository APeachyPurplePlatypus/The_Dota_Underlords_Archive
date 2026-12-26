#pragma once
// src: build 552 libnetworksystem.dylib CFlattenedSerializers_FS (38 slots, RTTI verified)
//      ("FlattenedSerializersVersion001") + Windows call-site verification on server.dll:0x12544f8:
//        slot 0  (+0x00): BuildFlattenedSerializers (server.dll:0xb3e0b3, "-net_no_parallel_build")
//        slot 16 (+0x80): RegisterFieldChangeCallback (server.dll:0xac8b5)
//        slot 18 (+0x90): RegisterChangeAccessorFieldPathIndex (server.dll:0x7d9484, ChangeAccessorFieldPathIndex_t)
//        slot 20 (+0xa0): ResolveFieldPath (server.dll:0xac2bf)
//        slot 21 (+0xa8): BuildFieldPathFromIndices (server.dll:0x3c1ded, CFieldPath::Path_SetCount)
//        slot 22 (+0xb0): RegisterSerializerMetadata (server.dll:0xac132)
//        slot 23 (+0xb8): FindSerializerField (server.dll:0x703889, "m_vecViewOffset")
//        slot 33 (+0x108): RegisterSerializerBuildHook (server.dll:0x74895d)

#include <stdint.h>

class IFlattenedSerializers {
public:
    virtual void BuildFlattenedSerializers(void* pArg1, int nFlags) = 0;                                       // slot 0  (+0x00) // src: guess - server.dll:0xb3e0b3
    virtual void FsSlot1() = 0;
    virtual void FsSlot2() = 0;
    virtual void FsSlot3() = 0;
    virtual void FsSlot4() = 0;
    virtual void FsSlot5() = 0;
    virtual void FsSlot6() = 0;
    virtual void FsSlot7() = 0;
    virtual void FsSlot8() = 0;
    virtual void FsSlot9() = 0;
    virtual void FsSlot10() = 0;
    virtual void FsSlot11() = 0;
    virtual void FsSlot12() = 0;
    virtual void FsSlot13() = 0;
    virtual void FsSlot14() = 0;
    virtual void FsSlot15() = 0;
    virtual void RegisterFieldChangeCallback(void* pSerializer, void* pDesc, void* pUserData, void* pExtra) = 0; // slot 16 (+0x80) // src: guess - server.dll:0xac8b5
    virtual void FsSlot17() = 0;
    virtual void RegisterChangeAccessorFieldPathIndex(void* pOut, void* pSerializer, void* pField, void* pArg4) = 0; // slot 18 (+0x90) // src: guess - server.dll:0x7d9484
    virtual void FsSlot19() = 0;
    virtual bool ResolveFieldPath(void* pSerializer, void* pFieldPath, void* pOut, void* pArg4) = 0;           // slot 20 (+0xa0) // src: guess - server.dll:0xac2bf
    virtual void* BuildFieldPathFromIndices(void* pOut, void* pSerializer, void* pDesc, void* pEntity, void* pField) = 0; // slot 21 (+0xa8) // src: guess - server.dll:0x3c1ded
    virtual void RegisterSerializerMetadata(void* pSerializer, void* pMeta) = 0;                               // slot 22 (+0xb0) // src: guess - server.dll:0xac132
    virtual bool FindSerializerField(void* pOut, const char* pszFieldName) = 0;                                // slot 23 (+0xb8) // src: guess - server.dll:0x703889
    virtual void FsSlot24() = 0;
    virtual void FsSlot25() = 0;
    virtual void FsSlot26() = 0;
    virtual void FsSlot27() = 0;
    virtual void FsSlot28() = 0;
    virtual void FsSlot29() = 0;
    virtual void FsSlot30() = 0;
    virtual void FsSlot31() = 0;
    virtual void FsSlot32() = 0;
    virtual void RegisterSerializerBuildHook(void* pCallback) = 0;                                             // slot 33 (+0x108) // src: guess - server.dll:0x74895d
};

extern IFlattenedSerializers* g_pFlattenedSerializers; // src: server.dll:0x12544f8
