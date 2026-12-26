// src: RTTI (.?AVCPointClientUIWorldTextPanel@@, .?AVCPointClientUIWorldPanel@@ in server.dll);
//      schema (work/schemas/server.dll.json: CPointClientUIWorldPanel sizeof 0x840,
//              CPointClientUIWorldTextPanel sizeof 0xa40, m_messageText at +0x840 [512 B]);
//      imp (tier0.dll!g_pMemAlloc);
//      reuses work/include/source2/tier0_memalloc.h read-only.
// Reconstructed Source 2 server CPointClientUIWorldTextPanel scalar deleting destructor (server.dll:0x0a0150, 192 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/tier0_memalloc.h"

struct CWorldPanelMemory {
    ~CWorldPanelMemory() {
        Purge();
    }

    void Purge() {
        if ((m_nGrowSize & 0xC0000000u) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c
};
static_assert(sizeof(CWorldPanelMemory) == 0x10, "CWorldPanelMemory size");

struct CWorldPanelCSSVector {
    ~CWorldPanelCSSVector() {
        m_Size = 0;
        m_Memory.Purge();
    }

    int32_t m_Size;             // +0x00
    uint32_t m_nReserved04;     // +0x04
    CWorldPanelMemory m_Memory; // +0x08..+0x18
};
static_assert(sizeof(CWorldPanelCSSVector) == 0x18, "CWorldPanelCSSVector size");

class CBaseClientUIEntity {
public:
    virtual ~CBaseClientUIEntity(); // src: server.dll:0x09cbe0

    uint64_t m_aBaseFields[0x810 / 8]; // +0x008..+0x818
};
static_assert(sizeof(CBaseClientUIEntity) == 0x818, "CBaseClientUIEntity size");

class CPointClientUIWorldPanel : public CBaseClientUIEntity {
public:
    ~CPointClientUIWorldPanel() override {}

    CWorldPanelCSSVector m_vecCSSClasses; // +0x818..+0x830
    bool m_bOpaque;                       // +0x830
    bool m_bNoDepth;                      // +0x831
    bool m_bRenderBackface;               // +0x832
    bool m_bUseOffScreenIndicator;        // +0x833
    bool m_bExcludeFromSaveGames;         // +0x834
    bool m_bGrabbable;                    // +0x835
    bool m_bOnlyRenderToTexture;          // +0x836
    bool m_bDisableMipGen;                // +0x837
    int32_t m_nExplicitImageLayout;       // +0x838
    uint32_t m_nReserved83c;              // +0x83c
};
static_assert(offsetof(CPointClientUIWorldPanel, m_vecCSSClasses) == 0x818, "m_vecCSSClasses");
static_assert(sizeof(CPointClientUIWorldPanel) == 0x840, "CPointClientUIWorldPanel size");

class CPointClientUIWorldTextPanel : public CPointClientUIWorldPanel {
public:
    char m_messageText[512]; // +0x840..+0xa40
};
static_assert(offsetof(CPointClientUIWorldTextPanel, m_messageText) == 0x840, "m_messageText");
static_assert(sizeof(CPointClientUIWorldTextPanel) == 0xa40, "CPointClientUIWorldTextPanel size");

// server.dll:0x0a0150 (scalar deleting dtor, 192 B): compiler-emitted ??_GCPointClientUIWorldTextPanel@@UEAAPEAXI@Z
void DestroyWorldTextPanel(CPointClientUIWorldTextPanel* pPanel) {
    CPointClientUIWorldTextPanel panel;
    (void)panel;
    (void)pPanel;
}
