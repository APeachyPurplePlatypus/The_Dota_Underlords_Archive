#pragma once
// The compiled caption files of the closed caption code, in client.dll and server.dll.
// src: str "AsyncCaption_t::LoadFromFile_Internal" (client.dll:0x8b9600); public Source SDK game/client/hud_closecaption.cpp and
//      public/captioncompiler.h. Offsets: the constructor in client.dll:0x8b94da..0x8b951d, the assignment client.dll:0x8b91f0.
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "tier1/utlrbtree.h"
#include "tier1/utlsortvector.h"
#include "tier1/utlsymbol.h"

struct CaptionLookup_t {
    uint32_t hash;
    int blockNum;
    int nReserved08; // guess: the file has 16 bytes per entry, the SDK's 16-bit offset and length may be here and at +0x0c
    int nReserved0C;
};
static_assert(sizeof(CaptionLookup_t) == 0x10, "CaptionLookup_t size");

class CCaptionLookupLess;

struct CompiledCaptionHeader_t {
    CompiledCaptionHeader_t() { memset(this, 0, sizeof(*this)); } // src: expanded in server.dll:0x98e781

    int magic;
    int version;
    int numblocks;
    int blocksize;
    int directorysize;
    int dataoffset;
};

struct AsyncCaption_t {
    struct BlockInfo_t {
        int fileindex;
        int blocknum;
        void* handle; // guess: type

        static bool Less(const BlockInfo_t& lhs, const BlockInfo_t& rhs); // client.dll:0x8b1900
    };

    AsyncCaption_t() : m_RequestedBlocks(0, 0, BlockInfo_t::Less) {} // src: expanded in server.dll:0x98e77a

    bool LoadFromFile(const char* pszFullPath);          // server.dll:0x98e660, client.dll:0x8b93c0; name: public Source SDK
    bool LoadFromFile_Internal(const char* pszFullPath); // server.dll:0x98e8a0, client.dll:0x8b9600 (str)
    AsyncCaption_t& operator=(const AsyncCaption_t& rhs); // client.dll:0x8b91f0, server.dll:0x98e490

    CUtlRBTree<BlockInfo_t, unsigned short, bool (*)(const BlockInfo_t&, const BlockInfo_t&)> m_RequestedBlocks; // +0x00
    CUtlSortVector<CaptionLookup_t, CCaptionLookupLess> m_CaptionDirectory;                                    // +0x28
    CompiledCaptionHeader_t m_Header;                                                                          // +0x50
    CUtlSymbol m_DataBaseFile;                                                                                 // +0x68
};
static_assert(offsetof(AsyncCaption_t, m_CaptionDirectory) == 0x28, "m_CaptionDirectory");
static_assert(offsetof(AsyncCaption_t, m_Header) == 0x50, "m_Header");
static_assert(offsetof(AsyncCaption_t, m_DataBaseFile) == 0x68, "m_DataBaseFile");
static_assert(sizeof(AsyncCaption_t) == 0x70, "AsyncCaption_t size");
