#pragma once
// src: RTTI (.?AVCSaveRestoreBlockSet@@, .?AVISaveRestoreBlockHandler@@);
//      vtable server.dll:0xef3b90 (slots 0..9: GetBlockName 0x734ec0, PreSave 0x734ee0, Save 0x734fa0,
//      PostSave 0x735150, WriteSaveHeaders 0x735610, PreRestore 0x7356b0, ReadRestoreHeaders 0x735700,
//      Restore 0x735b50, PostRestore 0x735d00, AddBlockHandler 0x735d90);
//      paired twins server.dll:0x735d00/client.dll:0x6f6ab0 (5ch 129 B) and
//      server.dll:0x735610/client.dll:0x6f63c0 (5ch 153 B).
//      Reuses frozen tier0_memalloc.h, tier1_containers.h, and entity2saverestore.h read-only.

#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlstring.h"
#include "source2/entity2saverestore.h"
#include "source2/entity_saverestore_handler.h"
#include "source2/saverestore_element_types.h"

class ISaveRestoreBlockHandler {
public:
    virtual const char* GetBlockName() = 0;                        // slot 0 (+0x00)
    virtual void PreSave(void* pSave, void* pData) = 0;            // slot 1 (+0x08)
    virtual void Save(IESRSave* pSave) = 0;                        // slot 2 (+0x10)
    virtual void PostSave(IESRSave* pSave) = 0;                    // slot 3 (+0x18)
    virtual void WriteSaveHeaders(void* pSave) = 0;                // slot 4 (+0x20)
    virtual void PreRestore() = 0;                                 // slot 5 (+0x28)
    virtual void ReadRestoreHeaders(IESRRestore* pRestore) = 0;    // slot 6 (+0x30)
    // slot 7 (+0x38); nLevel: guess: name, handed on unread by the block set
    virtual void Restore(IESRRestore* pRestore, int32_t nLevel, bool bCreatePlayers) = 0;
    virtual void PostRestore() = 0;                                // slot 8 (+0x40)
};

class CSaveRestoreBlockSet : public ISaveRestoreBlockHandler {
public:
    void PreSave(void* pSave, void* pData) override;                                // server.dll:0x734ee0, client.dll:0x6f5c90 (186 B)
    void Save(IESRSave* pSave) override;                                            // server.dll:0x734fa0, client.dll:0x6f5d50 (424 B)
    void PostSave(IESRSave* pSave) override;                                        // server.dll:0x735150, client.dll:0x6f5f00 (1201 B)
    void WriteSaveHeaders(void* pSave) override;                                    // server.dll:0x735610, client.dll:0x6f63c0
    void ReadRestoreHeaders(IESRRestore* pRestore) override;                        // server.dll:0x735700, client.dll:0x6f64b0 (882 B)
    void Restore(IESRRestore* pRestore, int32_t nLevel, bool bCreatePlayers) override; // server.dll:0x735b50, client.dll:0x6f6900 (418 B)
    void PostRestore() override;                                                    // server.dll:0x735d00, client.dll:0x6f6ab0
    virtual void AddBlockHandler(ISaveRestoreBlockHandler* pHandler);               // slot 9 (+0x48) server.dll:0x735d90
    virtual void RemoveBlockHandler(ISaveRestoreBlockHandler* pHandler);            // slot 10 (+0x50) server.dll:0x735e80
    // slot 11 (+0x58) server.dll:0x735a80; public SDK shared/saverestore.cpp
    virtual void CallBlockHandlerRestore(ISaveRestoreBlockHandler* pHandler, int32_t nBaseFilePos, IESRRestore* pRestore,
                                         int32_t nLevel, bool bCreatePlayers);

    // public SDK shared/saverestore.cpp; expanded in ReadRestoreHeaders and CallBlockHandlerRestore
    int32_t GetBlockHeaderLoc(const char* pszName) const {
        for (int i = 0; i < m_BlockHeaders.Count(); i++) {
            const SaveRestoreBlockHeader_t* pHeader = &m_BlockHeaders[i];
            if (strcmp(pHeader->m_sBlockName, pszName) == 0) {
                return pHeader->m_locHeader;
            }
        }
        return -1;
    }

    CUtlString m_sName;                                   // +0x08 src: server.dll:0x734ec0 (GetBlockName)
    int32_t m_nLocHeader;                                 // +0x10 src: server.dll:0x735794 (ReadRestoreHeaders)
    int32_t m_nLocBody;                                   // +0x14 src: server.dll:0x735137 (Save), 0x7357b0, 0x735cd3
    CUtlVector<ISaveRestoreBlockHandler*> m_Handlers; // +0x18 src: server.dll:0x735d10, 0x735628, 0x734efb
    CUtlVector<SaveRestoreBlockHeader_t> m_BlockHeaders;  // +0x30 src: server.dll:0x735d3e, 0x735661
};
static_assert(offsetof(CSaveRestoreBlockSet, m_Handlers) == 0x18, "CSaveRestoreBlockSet::m_Handlers");
static_assert(offsetof(CSaveRestoreBlockSet, m_BlockHeaders) == 0x30, "CSaveRestoreBlockSet::m_BlockHeaders");
static_assert(sizeof(CSaveRestoreBlockSet) == 0x48, "CSaveRestoreBlockSet size");
