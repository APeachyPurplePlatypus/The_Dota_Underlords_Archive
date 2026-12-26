#pragma once
// src: schema (work/schemas/client.dll.json CViewAngleAnimation sizeof 1296, CViewAngleKeyFrame sizeof 32);
//      str "viewanim_save" / "Save current animation to file" / "No view anim created\n" / "keyframe" / "angles" /
//      "time" / "flags" (client.dll:0x8a9bf0), "viewanim_load" (client.dll:0x8a9de0).
// CViewAngleAnimation with the keyframe file methods that the viewanim_* console commands inline.
// The shared work/include/source2/client_view_angle_animation.h declares the same class without
// SaveAsAnimFile; this header is used instead of it (never both in one TU).

#include "../../../include/source2/client_entities.h"
#include "../../../include/source2/client_command_args.h"
#include "../../../include/source2/tier1/utlvector.h"

class IBaseFileSystem;

// src: client.dll IFileSystem (IAppSystem first, IBaseFileSystem second base at +0x08:
//      `lea rbp,[filesystem+8]` behind a null test at client.dll:0x8a9d72)
class IAppSystem {
public:
    virtual bool Connect(void* (*factory)(const char* pName, int* pReturnCode)) = 0;
};
class IBaseFileSystem {
public:
    virtual int Read(void* pOutput, int size, void* file) = 0;
};
class IFileSystem : public IAppSystem, public IBaseFileSystem {
};

extern IFileSystem* filesystem; // src: client.dll:0x118e7b8

// src: tier1 KeyValues (Source KeyValues.h layout, sizeof 0x14 with 4-byte packing: `mov ecx,0x14` before operator new)
#pragma pack(push, 4)
class KeyValues {
public:
    static void* operator new(size_t iAllocSize); // src: client.dll:0xbfc8e0
    explicit KeyValues(const char* setName);      // src: client.dll:0xbfc780

    KeyValues* CreateNewKey();                                     // src: client.dll:0xbfcf00
    void SetString(const char* keyName, const char* value);        // src: client.dll:0xc052d0
    void SetInt(const char* keyName, int value);                   // src: client.dll:0xc050c0
    void SetFloat(const char* keyName, float value);               // src: client.dll:0xc04ff0
    bool SaveToFile(IBaseFileSystem* filesystem, const char* resourceName, const char* pathID = nullptr,
                    bool bWriteEmptySubkeys = false);              // src: client.dll:0xc04f30
    void deleteThis();                                             // src: client.dll:0xc05a60

    union {
        int m_iValue;
        float m_flValue;
        void* m_pValue;
        char* m_sValue;
        wchar_t* m_wsValue;
        KeyValues* m_pSub;
        unsigned char m_Color[4];
    };
    uint32_t m_iKeyName : 24;
    uint32_t m_iDataType : 3;
    uint32_t m_bHasEscapeSequences : 1;
    uint32_t m_bAllocatedExternal : 1;
    uint32_t m_bKeySymbolCaseSensitive : 1;
    uint32_t m_bSubKey : 1;
    uint32_t m_bUnused : 1;
    KeyValues* m_pPeer;
};
#pragma pack(pop)
static_assert(sizeof(KeyValues) == 0x14, "KeyValues size");

// src: schema CViewAngleKeyFrame (sizeof 32; vtable at +0x00)
class CViewAngleKeyFrame {
public:
    // public Source SDK 2013 c_viewangleanimation.cpp; expanded at client.dll:0x8a9b8a
    CViewAngleKeyFrame(QAngle vecAngles, float flTime, int iFlags)
    {
        m_vecAngles = vecAngles;
        m_flTime = flTime;
        m_iFlags = iFlags;
    }
    virtual ~CViewAngleKeyFrame();

    QAngle m_vecAngles; // +0x08
    float m_flTime;     // +0x14
    int m_iFlags;       // +0x18
};
static_assert(offsetof(CViewAngleKeyFrame, m_vecAngles) == 0x08, "CViewAngleKeyFrame::m_vecAngles");
static_assert(offsetof(CViewAngleKeyFrame, m_flTime) == 0x14, "CViewAngleKeyFrame::m_flTime");
static_assert(offsetof(CViewAngleKeyFrame, m_iFlags) == 0x18, "CViewAngleKeyFrame::m_iFlags");

// src: schema CViewAngleAnimation (C_BaseEntity base, sizeof 1296)
class CViewAngleAnimation : public C_BaseEntity {
public:
    float m_flAnimStartTime;                       // +0x4d8
    bool m_bFinished;                              // +0x4dc
    CUtlVector<CViewAngleKeyFrame*> m_KeyFrames;   // +0x4e0
    QAngle m_vecBaseAngles;                        // +0x4f8
    int m_iFlags;                                  // +0x504

    void RunAnimation(QAngle angles);
    void AddKeyFrame(CViewAngleKeyFrame* pKeyFrame); // src: client.dll:0x8aa1b0
    void SaveAsAnimFile(const char* pKeyFrameFileName);
};

// src: CViewAngleAnimation::m_iFlags bit tested before overwriting keyframe 0 (client.dll:0x8a9a72)
#define VIEWANIM_RELATIVE (1 << 0)
static_assert(offsetof(CViewAngleAnimation, m_flAnimStartTime) == 0x4d8, "CViewAngleAnimation::m_flAnimStartTime");
static_assert(offsetof(CViewAngleAnimation, m_KeyFrames) == 0x4e0, "CViewAngleAnimation::m_KeyFrames");
static_assert(offsetof(CViewAngleAnimation, m_vecBaseAngles) == 0x4f8, "CViewAngleAnimation::m_vecBaseAngles");
static_assert(offsetof(CViewAngleAnimation, m_iFlags) == 0x504, "CViewAngleAnimation::m_iFlags");

extern CViewAngleAnimation* g_pTestAnimation; // src: client.dll:0x118f368
extern QAngle g_vecViewAngles;               // src: client.dll:0x1158b9c (client view angles; pitch reset by 0x826a80)
