// Reconstructed Source 2 panorama batch 17 (gem-w1, r11)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"

namespace panorama {

// =============================================================================
// 1. CUtlString + CUtlVector<CUtlString> record destructor (client.dll:0xbb2b20, 173 B)
// =============================================================================
class CUtlStringRaw {
public:
    char* m_pString;

    ~CUtlStringRaw() {
        if (m_pString) {
            Purge();
        }
    }

    void Purge(); // src: client.dll:0xaf4d00
};

class CUtlMemoryStringRaw {
public:
    CUtlStringRaw* m_pMemory;   // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    bool IsExternallyAllocated() const {
        return (m_nGrowSize & 0xc0000000) != 0;
    }

    void Purge() {
        if (!IsExternallyAllocated()) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CUtlMemoryStringRaw() {
        Purge();
    }
};

class CUtlStringVectorRaw {
public:
    int32_t m_nSize;              // +0x00
    uint32_t m_nPad04;            // +0x04
    CUtlMemoryStringRaw m_Memory; // +0x08

    void Purge() {
        for (int32_t i = m_nSize - 1; i >= 0; --i) {
            m_Memory.m_pMemory[i].~CUtlStringRaw();
        }
        m_nSize = 0;
        m_Memory.Purge();
    }

    ~CUtlStringVectorRaw() {
        Purge();
    }
};

struct SStringRecord {
    uint64_t m_nHeader;          // +0x00
    CUtlStringRaw m_Name;        // +0x08
    CUtlStringVectorRaw m_Items; // +0x10
};
static_assert(offsetof(SStringRecord, m_Name) == 0x08, "m_Name");
static_assert(offsetof(SStringRecord, m_Items) == 0x10, "m_Items");

// src: guess - destroys embedded CUtlString vector and name (client.dll:0xbb2b20)
void DestroyStringRecord(SStringRecord* pRec) {
    pRec->~SStringRecord();
}

// =============================================================================
// 2. CreateFileOpenDialogEntry factory (client.dll:0xbb5f30, 238 B)
// =============================================================================
extern CPanoramaSymbol g_SymFileRowEvent; // src: client.dll:0x104c108

class CFileRowButtonBase : public CPanel2D {
public:
    CFileRowButtonBase(CPanel2D* pParent, const char* pchID); // src: client.dll:0xaff670
    virtual ~CFileRowButtonBase();                            // src: client.dll:0xaf5df0
};

// src: RTTI (.?AVCFileOpenDialogEntry@panorama@@, vtable client.dll:0xcdcea0)
class CFileOpenDialogEntry : public CFileRowButtonBase {
public:
    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0

    CFileOpenDialogEntry(const char* pchID, IUIPanel* pParent)
        : CFileRowButtonBase(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchID)
        , m_pUnk20(nullptr)
        , m_pUnk28(nullptr)
        , m_pUnk38(nullptr)
        , m_pUnk40(nullptr)
        , m_pUnk58(nullptr)
        , m_pUnk60(nullptr)
        , m_pUnk68(nullptr) {
        m_pPanel->AddClass("FileRow");
        m_bFlag78 = false;
        if (g_pUIEngine) {
            g_pUIEngine->RegisterEventHandler(
                g_SymFileRowEvent,
                this,
                UtlMakeDelegate(this, &CFileOpenDialogEntry::OnEvent));
        }
    }

    bool OnEvent(); // src: client.dll:0xbb8ad0

    void* m_pUnk20;     // +0x20
    void* m_pUnk28;     // +0x28
    uint64_t m_nUnk30;  // +0x30
    void* m_pUnk38;     // +0x38
    void* m_pUnk40;     // +0x40
    uint64_t m_nUnk48;  // +0x48
    uint64_t m_nUnk50;  // +0x50
    void* m_pUnk58;     // +0x58
    void* m_pUnk60;     // +0x60
    void* m_pUnk68;     // +0x68
    uint64_t m_nUnk70;  // +0x70
    bool m_bFlag78;     // +0x78
    uint8_t m_Pad79[7]; // +0x79..+0x80 // RULE-EXCEPTION: filler-member, tail alignment padding to 0x80
};
static_assert(sizeof(CFileOpenDialogEntry) == 0x80, "CFileOpenDialogEntry size");

// src: RTTI (.?AVCFileOpenDialogEntry@panorama@@)
CFileOpenDialogEntry* CreateFileOpenDialogEntry(const char* pchID, IUIPanel* pParent) {
    return new CFileOpenDialogEntry(pchID, pParent);
}

// =============================================================================
// 3. CGamepadClassesPanel::UpdateControllerClasses (client.dll:0xbbbec0, 159 B)
// =============================================================================
class IUIInputEngineGamepad {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0;
    virtual int32_t GetGamepadType() = 0; // slot 17 (+0x88)
};

class CGamepadClassesPanel : public CPanel2D {
public:
    // src: str "D0gPad"/"XInputPad"/"SteamPad" (client.dll:0xbbbec0)
    bool UpdateControllerClasses();
};

bool CGamepadClassesPanel::UpdateControllerClasses() {
    IUIInputEngine* pInput = g_pUIEngine ? g_pUIEngine->UIInputEngine() : nullptr;
    int32_t nType = reinterpret_cast<IUIInputEngineGamepad*>(pInput)->GetGamepadType();
    if (nType == 3) {
        m_pPanel->AddClass("D0gPad");
        m_pPanel->AddClass("XInputPad");
        m_pPanel->RemoveClass("SteamPad");
    } else {
        m_pPanel->AddClass("XInputPad");
        m_pPanel->RemoveClass("SteamPad");
        m_pPanel->RemoveClass("D0gPad");
    }
    return true;
}

// =============================================================================
// 4. CDualLabelPanel::SetBothTexts (client.dll:0xbbf1d0, 78 B)
// =============================================================================
class CDualLabelPanel : public CPanel2D {
public:
    uint8_t m_OpaqueHead[0x128]; // +0x20..+0x148 // RULE-EXCEPTION: filler-member, opaque prefix before +0x148
    CLabel* m_pLabelA;           // +0x148
    CLabel* m_pLabelB;           // +0x150

    // src: guess - sets text on both child labels (client.dll:0xbbf1d0)
    void SetBothTexts(const char* pchTextA, const char* pchTextB);
};
static_assert(offsetof(CDualLabelPanel, m_pLabelA) == 0x148, "m_pLabelA");
static_assert(offsetof(CDualLabelPanel, m_pLabelB) == 0x150, "m_pLabelB");

void CDualLabelPanel::SetBothTexts(const char* pchTextA, const char* pchTextB) {
    if (m_pLabelA) {
        m_pLabelA->SetText(pchTextA, 0);
    }
    if (m_pLabelB) {
        m_pLabelB->SetText(pchTextB, 0);
    }
}

// =============================================================================
// 5. CTrackedList::RemoveEntry (client.dll:0xbc3d00, 117 B)
// =============================================================================
class IListListener {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void OnListChanged() = 0; // slot 2 (+0x10)
};

struct STrackedTarget {
    uint8_t m_OpaqueHead[0x58]; // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque prefix before +0x58
    void* m_pOwner;             // +0x58
};
static_assert(offsetof(STrackedTarget, m_pOwner) == 0x58, "m_pOwner");

struct STrackedEntry {
    uint64_t m_nKey00;         // +0x00
    uint64_t m_nKey08;         // +0x08
    uint64_t m_nKey10;         // +0x10
    STrackedTarget* m_pTarget; // +0x18
};
static_assert(sizeof(STrackedEntry) == 0x20, "STrackedEntry size");

class CTrackedVector {
public:
    int32_t m_nCount;          // +0x00
    uint32_t m_nPad04;         // +0x04
    STrackedEntry* m_pEntries; // +0x08

    void RemoveAt(int32_t iIndex); // src: client.dll:0xbc3e50
};

class CTrackedList {
public:
    uint64_t m_nHeader00;       // +0x00
    IListListener* m_pListener; // +0x08
    CTrackedVector m_Entries;   // +0x10

    // src: guess - finds target in vector, clears owner, notifies listener, and removes entry (client.dll:0xbc3d00)
    void RemoveEntry(STrackedTarget* pTarget);
};
static_assert(offsetof(CTrackedList, m_pListener) == 0x08, "m_pListener");
static_assert(offsetof(CTrackedList, m_Entries) == 0x10, "m_Entries");

void CTrackedList::RemoveEntry(STrackedTarget* pTarget) {
    int32_t iFound = -1;
    for (int32_t i = 0; i < m_Entries.m_nCount; ++i) {
        if (m_Entries.m_pEntries[i].m_pTarget == pTarget) {
            iFound = i;
            break;
        }
    }
    if (iFound != -1) {
        pTarget->m_pOwner = nullptr;
        if (m_pListener) {
            m_pListener->OnListChanged();
        }
        m_Entries.RemoveAt(iFound);
    }
}

// =============================================================================
// 6. COptionalFloatProp::GetValue (client.dll:0xbf47b0, 53 B)
// =============================================================================
struct SPropValue {
    uint64_t m_nVal;
    float ToFloat(); // src: client.dll:0xc23690
};

struct SPropSource {
    void GetRawValue(SPropValue* pOut); // src: client.dll:0xbf4800
};

class COptionalFloatProp {
public:
    uint8_t m_OpaqueHead[0x154]; // +0x00..+0x154 // RULE-EXCEPTION: filler-member, opaque prefix before +0x154
    SPropSource m_Source;        // +0x154
    uint8_t m_OpaqueMid[0x0d];   // +0x155..+0x162 // RULE-EXCEPTION: filler-member, opaque state before flags +0x162
    uint8_t m_nFlags;            // +0x162

    // src: guess - returns decoded float value when flag bit 0x08 is set, else 0.0f (client.dll:0xbf47b0)
    float GetValue();
};
static_assert(offsetof(COptionalFloatProp, m_Source) == 0x154, "m_Source");
static_assert(offsetof(COptionalFloatProp, m_nFlags) == 0x162, "m_nFlags");

float COptionalFloatProp::GetValue() {
    if ((m_nFlags & 0x08) != 0) {
        SPropValue val;
        m_Source.GetRawValue(&val);
        return val.ToFloat();
    }
    return 0.0f;
}

} // namespace panorama
