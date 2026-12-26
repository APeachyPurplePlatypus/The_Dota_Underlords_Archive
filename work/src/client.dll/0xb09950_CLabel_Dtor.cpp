// src: RTTI (.?AVCLabel@panorama@@ in client.dll)
// Reconstructed panorama::CLabel::~CLabel (client.dll:0xb09950, 354 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include <stdint.h>

extern "C" {
struct IMemAlloc_t {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void Free(void* pMem); // slot 5 (+0x28)
};
__declspec(dllimport) extern IMemAlloc_t* g_pMemAlloc;
}

namespace panorama {

class IUIEngineLabel {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual void ReleaseTextObject(void* pObj); // slot 17 (+0x88)
};

extern IUIEngineLabel* g_pUIEngine; // src: client.dll:0x1121670

class ILabelSubObj {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void Release(); // slot 7 (+0x38)
};

struct LabelUtlMemory {
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    void Purge() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~LabelUtlMemory() { Purge(); }
};

struct LabelUtlVector {
    int32_t m_Size;
    LabelUtlMemory m_Memory;

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~LabelUtlVector() { Purge(); }
};

struct LabelSubVector {
    int32_t m_Size;
    LabelUtlMemory m_Memory;

    void PurgeAndDestroy(); // src: client.dll:0xb10670
    ~LabelSubVector() {
        PurgeAndDestroy();
        m_Memory.Purge();
    }
};

class CPanel2D {
public:
    virtual ~CPanel2D(); // src: client.dll:0xaf5df0
    void* m_pPanel;   // +0x08
    void* m_pField10; // +0x10
    void* m_pField18; // +0x18
};

class ILocalizationStringSizeResolver {
public:
    virtual ~ILocalizationStringSizeResolver() {}
};

struct LabelSubObjPtr {
    ILabelSubObj* m_pObj;
    void* m_pField08;

    ~LabelSubObjPtr() {
        if (m_pObj) {
            m_pObj->Release();
            m_pObj = nullptr;
        }
    }
};

class CLabel : public CPanel2D, public ILocalizationStringSizeResolver {
public:
    ~CLabel() override;
    void ClearText(); // src: client.dll:0xb107c0

    void* m_pField28;              // +0x28
    void* m_pField30;              // +0x30
    void* m_pField38;              // +0x38
    void* m_pField40;              // +0x40
    void* m_pField48;              // +0x48
    void* m_pField50;              // +0x50
    LabelUtlVector m_vecA;         // +0x58
    void* m_pField70;              // +0x70
    void* m_pField78;              // +0x78
    LabelSubObjPtr m_subObj80;     // +0x80
    LabelSubObjPtr m_subObj90;     // +0x90
    LabelSubVector m_vecB;         // +0xa0
    void* m_pFieldB8;              // +0xb8
    void* m_pFieldC0;              // +0xc0
    void* m_pFieldC8;              // +0xc8
    void* m_pFieldD0;              // +0xd0
    void* m_pFieldD8;              // +0xd8
    void* m_pFieldE0;              // +0xe0
    void* m_pFieldE8;              // +0xe8
    void* m_pFieldF0;              // +0xf0
    void* m_pTextObj;              // +0xf8

    uint8_t m_aUnnamedTail[0x108 - 0x100]; // +0x100; src: size passed to operator delete at client.dll:0xb09ac0
};

// client.dll:0xb09950 (354 B)
CLabel::~CLabel() {
    if (m_pTextObj) {
        g_pUIEngine->ReleaseTextObject(m_pTextObj);
        m_pTextObj = nullptr;
    }
    ClearText();
}

} // namespace panorama
