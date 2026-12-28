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
    int nReserved04;       // guess: not read by any known function
    int blockNum;          // src: client.dll:0x8b1e05
    unsigned short offset; // src: client.dll:0x8b1e0b
    unsigned short length; // guess: SDK order
};
static_assert(sizeof(CaptionLookup_t) == 0x10, "CaptionLookup_t size");

// src: public Source SDK captioncompiler.h; expanded in the sort helper client.dll:0x8bca90
class CCaptionLookupLess {
public:
    bool Less(const CaptionLookup_t& lhs, const CaptionLookup_t& rhs, void* pContext) { return lhs.hash < rhs.hash; }
};

// public SDK captioncompiler.h; this build compares with version 2 (client.dll:0x8b971a)
#define COMPILED_CAPTION_FILEID (('D' << 24) + ('C' << 16) + ('C' << 8) + 'V')
#define COMPILED_CAPTION_VERSION 2

struct CompiledCaptionHeader_t {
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

    // src: public Source SDK; server.dll:0x9630c0 clears the header after the symbol
    AsyncCaption_t() : m_RequestedBlocks(0, 0, BlockInfo_t::Less) { memset(&m_Header, 0, sizeof(m_Header)); }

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
