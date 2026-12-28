#pragma once
// src: RTTI (.?AVCSave@@; 8 unbound Write*Data virtuals x 2 DLLs = 16 heads / 48 rows across
//            client.dll:0x6f7c20..0x6f8aa0 and server.dll:0x737dd0..0x738c50);
//      imp:tier0.dll!Warning (via read-only entity2saverestore.h -> tier1/memstack.h);
//      read-only mathlib_types.h (Vector, Quaternion).
// Standalone CSave data-writer helper (keeps entity2saverestore.h, navlib_volumes.h, and mathlib_types.h read-only).

#include "source2/entity2saverestore.h"
#include "source2/mathlib_types.h"

struct CSaveVMatrix { float m[4][4]; };
struct CSaveTransform32 { float m[8]; };

class CSaveHeaderWriter {
public:
    virtual ~CSaveHeaderWriter();
    void* m_pOwner;                 // +0x08
    CSaveRestoreData* m_pSaveData;  // +0x10 (offset -0x30 from secondary interface at +0x40)
    void* m_pSymbolTable;           // +0x18
    void* m_pBlockHeader;           // +0x20
    void* m_pEntityTable;           // +0x28
    bool m_bSpewEnabled;            // +0x30 (guess: name; read by CSaveRestoreShared spew server.dll:0x73a61b)
    bool m_bClientSave;             // +0x31 (guess: name; written by ISave slot 90 server.dll:0x737cf0)
    bool m_bNetworkedEntity;        // +0x32 (written by ISave slot 91 SetNetworkedEntity, read by slot 92 & CSave::ShouldSaveField)
    void* m_pGameSaveRestoreBlockSet; // +0x38

    inline void WriteData(const void* pSrc, int nBytes) {
        CSaveRestoreData* pData = m_pSaveData;
        if (!pData) {
            return;
        }
        int nBufferSize = pData->m_nBufferSize;
        if (nBytes > nBufferSize - pData->m_nSize) {
            pData->m_nSize = nBufferSize;
            Warning("Save/Restore overflow!\n");
            return;
        }
        memcpy(pData->m_pCurrentData, pSrc, static_cast<size_t>(nBytes));
        pData->m_pCurrentData += nBytes;
        pData->m_nSize += nBytes;
    }
};
static_assert(offsetof(CSaveHeaderWriter, m_pSaveData) == 0x10, "CSaveHeaderWriter::m_pSaveData offset");
static_assert(sizeof(CSaveHeaderWriter) == 0x40, "CSaveHeaderWriter size");
