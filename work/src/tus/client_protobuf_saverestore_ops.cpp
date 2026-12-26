// src: RTTI (.?AV?$CProtobufSaveRestoreOps@VPlaceDecalEvent_t@@@@ in client.dll);
//      disasm client.dll:0x8524e0 (Restore, 194 B), client.dll:0x8525b0 (Save, 167 B).
// Reconstructed Source 2 Translation Unit: client CProtobufSaveRestoreOps<PlaceDecalEvent_t>
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/client_protobuf_saverestore_ops.h"

// forceinline: binding accessor inlined into Save/Restore
static __forceinline IProtobufSaveBinding* GetPlaceDecalBinding() {
    return &g_PlaceDecalBinding;
}

template <typename T>
void CProtobufSaveRestoreOps<T>::Save(const ProtobufSaveFieldInfo_t& fieldInfo, IProtobufSave* pSave) { // src: client.dll:0x8525b0 (167 B)
    PlaceDecalEvent_t* pMsg = fieldInfo.m_pField;
    uint8_t aBuf[0x400];
    CProtobufBitWrite buf(GetPlaceDecalBinding()->GetName(), aBuf, sizeof(aBuf), -1);
    GetPlaceDecalBinding()->Serialize(pMsg, &buf);
    int nBytes = buf.GetNumBytesWritten();
    pSave->WriteData(GetPlaceDecalBinding()->GetName(), nBytes, aBuf);
}

template <typename T>
void CProtobufSaveRestoreOps<T>::Restore(const ProtobufSaveFieldInfo_t& fieldInfo, IProtobufRestore* pRestore) { // src: client.dll:0x8524e0 (194 B)
    PlaceDecalEvent_t* pMsg = fieldInfo.m_pField;
    ProtobufSaveHeader_t hdr;
    pRestore->ReadHeader(&hdr);
    uint8_t aBuf[0x400];
    pRestore->ReadData(GetPlaceDecalBinding()->GetName(), aBuf, sizeof(aBuf), hdr.m_nSize);
    CProtobufBitRead buf(GetPlaceDecalBinding()->GetName(), aBuf, sizeof(aBuf), -1);
    GetPlaceDecalBinding()->Unserialize(pMsg, &buf);
}

template void CProtobufSaveRestoreOps<PlaceDecalEvent_t>::Save(const ProtobufSaveFieldInfo_t&, IProtobufSave*);
template void CProtobufSaveRestoreOps<PlaceDecalEvent_t>::Restore(const ProtobufSaveFieldInfo_t&, IProtobufRestore*);
