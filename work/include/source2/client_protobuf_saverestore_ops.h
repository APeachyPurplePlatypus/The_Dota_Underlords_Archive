#pragma once
// src: RTTI (.?AV?$CProtobufSaveRestoreOps@VPlaceDecalEvent_t@@@@ in client.dll);
//      disasm client.dll:0x8524e0 (Restore, 194 B), client.dll:0x8525b0 (Save, 167 B).
// Standalone Source 2 CProtobufSaveRestoreOps<PlaceDecalEvent_t> header
// (reads frozen source2/tier1_resource_name_table.h and source2/usercmd_bitbuf.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1_resource_name_table.h"
#include "source2/usercmd_bitbuf.h"

struct PlaceDecalEvent_t;

class CProtobufBitRead : public bf_read {
public:
    CProtobufBitRead(const char* pDebugName, const void* pData, int nBytes, int nBits = -1); // src: client.dll:0xc08900

    const char* m_pDebugName; // +0x18
};
static_assert(sizeof(CProtobufBitRead) == 0x20, "CProtobufBitRead size");

class CProtobufBitWrite : public bf_write {
public:
    CProtobufBitWrite(const char* pDebugName, void* pData, int nBytes, int nMaxBits = -1); // src: client.dll:0xc089b0
};
static_assert(sizeof(CProtobufBitWrite) == 0x20, "CProtobufBitWrite size");

class IProtobufSaveBinding {
public:
    virtual const char* GetName() = 0;                                             // slot 0 (+0x00)
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual bool Unserialize(PlaceDecalEvent_t* pMsg, CProtobufBitRead* pBuf) = 0; // slot 6 (+0x30)
    virtual bool Serialize(const PlaceDecalEvent_t* pMsg, CProtobufBitWrite* pBuf) = 0; // slot 7 (+0x38)
};

class CProtobufBindingPlaceDecal : public IProtobufSaveBinding {
public:
    virtual const char* GetName() override;
    virtual void v01() override;
    virtual void v02() override;
    virtual void v03() override;
    virtual void v04() override;
    virtual void v05() override;
    virtual bool Unserialize(PlaceDecalEvent_t* pMsg, CProtobufBitRead* pBuf) override;
    virtual bool Serialize(const PlaceDecalEvent_t* pMsg, CProtobufBitWrite* pBuf) override;
};

extern CProtobufBindingPlaceDecal g_PlaceDecalBinding; // src: client.dll:0x1094310

struct ProtobufSaveFieldInfo_t {
    PlaceDecalEvent_t* m_pField;
};

struct ProtobufSaveHeader_t {
    uint16_t m_nSize;
    uint16_t m_nSymbol;
};
static_assert(sizeof(ProtobufSaveHeader_t) == 4, "ProtobufSaveHeader_t size");

class IProtobufSave {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual void WriteData(const char* pszName, int nSize, const void* pData); // slot 26 (+0xd0)
};

class IProtobufRestore {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual void ReadHeader(ProtobufSaveHeader_t* pHeader); // slot 11 (+0x58)
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40();
    virtual int ReadData(const char* pszName, void* pBuf, int nBufSize, int nReadSize); // slot 41 (+0x148)
};

class IProtobufSaveRestoreOps {
public:
    virtual void Save(const ProtobufSaveFieldInfo_t& fieldInfo, IProtobufSave* pSave) = 0;
    virtual void Restore(const ProtobufSaveFieldInfo_t& fieldInfo, IProtobufRestore* pRestore) = 0;
};

template <typename T>
class CProtobufSaveRestoreOps : public IProtobufSaveRestoreOps {
public:
    virtual void Save(const ProtobufSaveFieldInfo_t& fieldInfo, IProtobufSave* pSave) override;
    virtual void Restore(const ProtobufSaveFieldInfo_t& fieldInfo, IProtobufRestore* pRestore) override;
};
