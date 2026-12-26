#pragma once
// src: public/tier1/keyvalues.h, tier1/keyvalues.cpp
//      host.dll:0x29d470..0x29d5ff (KeyValues::LoadFromBuffer, 399B x3, 5 chunks),
//      host.dll:0x29e2d0..0x29e46f (KeyValues::LoadFromFile, 415B x3, 4 chunks),
//      host.dll:0x29fce0..0x29fdf4 (KeyValues::RemoveEverything, 276B x3, 3 chunks),
//      host.dll:0x29fe00..0x2a0045 (KeyValues::RemoveSubKey, 581B x3, 3 chunks);
//      3-DLL shared across host, server, client.
// Reconstructed Source 2 header: tier1/tier1_keyvalues_ops.h (standalone companion header keeping frozen tier1/keyvalues.h read-only).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "../tier0_memalloc.h"
#include "keyvalues.h"
#include "utlbuffer.h"

extern "C" {
__declspec(dllimport) int V_UTF16ToUTF8(const wchar_t* pUTF16, char* pUTF8, int cubDestSizeInBytes, int ePolicy); // src: imp:tier0.dll!V_UTF16ToUTF8
}

class IKVFileSystemPrimary {
public:
    virtual void FSP_00() = 0; virtual void FSP_01() = 0; virtual void FSP_02() = 0; virtual void FSP_03() = 0;
    virtual void FSP_04() = 0; virtual void FSP_05() = 0; virtual void FSP_06() = 0; virtual void FSP_07() = 0;
    virtual void FSP_08() = 0; virtual void FSP_09() = 0; virtual void FSP_10() = 0; virtual void FSP_11() = 0;
    virtual void FSP_12() = 0; virtual void FSP_13() = 0; virtual void FSP_14() = 0; virtual void FSP_15() = 0;
    virtual void FSP_16() = 0; virtual void FSP_17() = 0; virtual void FSP_18() = 0; virtual void FSP_19() = 0;
    virtual void FSP_20() = 0; virtual void FSP_21() = 0; virtual void FSP_22() = 0; virtual void FSP_23() = 0;
    virtual void FSP_24() = 0; virtual void FSP_25() = 0; virtual void FSP_26() = 0; virtual void FSP_27() = 0;
    virtual void FSP_28() = 0; virtual void FSP_29() = 0; virtual void FSP_30() = 0; virtual void FSP_31() = 0;
    virtual void FSP_32() = 0; virtual void FSP_33() = 0; virtual void FSP_34() = 0; virtual void FSP_35() = 0;
    virtual void FSP_36() = 0; virtual void FSP_37() = 0; virtual void FSP_38() = 0; virtual void FSP_39() = 0;
    virtual void FSP_40() = 0; virtual void FSP_41() = 0; virtual void FSP_42() = 0; virtual void FSP_43() = 0;
    virtual void FSP_44() = 0; virtual void FSP_45() = 0; virtual void FSP_46() = 0; virtual void FSP_47() = 0;
    virtual void FSP_48() = 0; virtual void FSP_49() = 0; virtual void FSP_50() = 0; virtual void FSP_51() = 0;
    virtual void FSP_52() = 0; virtual void FSP_53() = 0; virtual void FSP_54() = 0; virtual void FSP_55() = 0;
    virtual void FSP_56() = 0; virtual void FSP_57() = 0; virtual void FSP_58() = 0; virtual void FSP_59() = 0;
    virtual void FSP_60() = 0; virtual void FSP_61() = 0; virtual void FSP_62() = 0; virtual void FSP_63() = 0;
    virtual void FSP_64() = 0; virtual void FSP_65() = 0; virtual void FSP_66() = 0; virtual void FSP_67() = 0;
    virtual void FSP_68() = 0; virtual void FSP_69() = 0; virtual void FSP_70() = 0; virtual void FSP_71() = 0;
    virtual void FSP_72() = 0; virtual void FSP_73() = 0; virtual void FSP_74() = 0; virtual void FSP_75() = 0;
    virtual void FSP_76() = 0; virtual void FSP_77() = 0; virtual void FSP_78() = 0; virtual void FSP_79() = 0;
    virtual void FSP_80() = 0; virtual void FSP_81() = 0; virtual void FSP_82() = 0; virtual void FSP_83() = 0;
    virtual void FSP_84() = 0; virtual void FSP_85() = 0;
    virtual int ReadEx(void* pOutput, int sizeDest, int size, void* hFile) = 0;                                         // +0x2b0 (slot 86)
    virtual void FSP_87() = 0; virtual void FSP_88() = 0; virtual void FSP_89() = 0; virtual void FSP_90() = 0;
    virtual void FSP_91() = 0; virtual void FSP_92() = 0; virtual void FSP_93() = 0; virtual void FSP_94() = 0;
    virtual void FSP_95() = 0; virtual void FSP_96() = 0;
    virtual bool GetOptimalIOConstraints(void* hFile, unsigned* pOffsetAlign, unsigned* pSizeAlign, unsigned* pBufAlign) = 0; // +0x308 (slot 97)
    virtual void* AllocOptimalReadBuffer(void* hFile, unsigned nSize, unsigned nOffset) = 0;                           // +0x310 (slot 98)
    virtual void FreeOptimalReadBuffer(void* pBuf) = 0;                                                                // +0x318 (slot 99)
};

class IKVBaseFileSystem {
public:
    virtual void BFS_00() = 0;
    virtual void BFS_01() = 0;
    virtual void* Open(const char* pFileName, const char* pOptions, const char* pPathID) = 0; // +0x10 (slot 2)
    virtual void Close(void* hFile) = 0;                                                      // +0x18 (slot 3)
    virtual void BFS_04() = 0;
    virtual void BFS_05() = 0;
    virtual void BFS_06() = 0;
    virtual int64_t Size(void* hFile) = 0;                                                    // +0x38 (slot 7)
};

class IKVFullFileSystem : public IKVFileSystemPrimary, public IKVBaseFileSystem {};

// The buffer the loaders pass around is the shared CUtlBuffer (constructor host.dll:0x2a0370 =
// CUtlBuffer(const void*, int, int), host.dll:0x2a0490 = CUtlBuffer::AssumeMemory; i5's REQUEST, hs3 2026-11-29).

// Distinct type name avoids ODR clash with frozen tier1/keyvalues.h CKeyValuesTier1.
#pragma pack(push, 4)
class CKeyValuesOps {
public:
    enum types_t {
        TYPE_NONE = 0,
        TYPE_STRING = 1,
        TYPE_INT = 2,
        TYPE_FLOAT = 3,
        TYPE_PTR = 4,
        TYPE_WSTRING = 5,
        TYPE_COLOR = 6,
        TYPE_UINT64 = 7,
    };

    union {
        int m_iValue;
        float m_flValue;
        void* m_pValue;
        char* m_sValue;
        wchar_t* m_wsValue;
        uint64_t* m_pu64Value;
        CKeyValuesOps* m_pSub;
    }; // +0x00

    uint32_t m_iKeyName : 24;               // +0x08 bits 0..23
    uint32_t m_iDataType : 3;               // +0x08 bits 24..26
    uint32_t m_bHasEscapeSequences : 1;     // +0x08 bit 27
    uint32_t m_bAllocatedExternal : 1;      // +0x08 bit 28
    uint32_t m_bKeySymbolCaseSensitive : 1; // +0x08 bit 29
    uint32_t m_bSubKey : 1;                 // +0x08 bit 30
    uint32_t m_bUnused : 1;                 // +0x08 bit 31

    CKeyValuesOps* m_pPeer;                 // +0x0c

    void DeleteInternal(int nFlags); // src: host.dll:0x29c520
    void RemoveEverything();         // src: host.dll:0x29fce0 (276B x3, 3 chunks)
    void RemoveSubKey(CKeyValuesOps* pSubKey, bool bDelete = true); // src: host.dll:0x29fe00 (581B x3, 3 chunks)
    bool LoadFromBuffer(const char* pszResourceName, const char* pBuffer, void* pFileSystem,
                        const char* pszPathID, void* pfnEvalSymbolProc, void* pErrorSpew,
                        CKeyValuesOps* pParent); // src: host.dll:0x29d470 (399B x3, 5 chunks)
    bool LoadFromBufferUtl(const char* pszResourceName, CUtlBuffer& buf, void* pFileSystem,
                           const char* pszPathID, void* pfnEvalSymbolProc, void* pErrorSpew,
                           CKeyValuesOps* pParent); // src: host.dll:0x29d600
    bool LoadFromFile(IKVBaseFileSystem* pFileSystem, const char* pszResourceName, const char* pszPathID,
                      void* pfnEvalSymbolProc, CKeyValuesOps* pParent); // src: host.dll:0x29e2d0 (415B x3, 4 chunks)
};
#pragma pack(pop)
static_assert(sizeof(CKeyValuesOps) == 0x14, "CKeyValuesOps size");
