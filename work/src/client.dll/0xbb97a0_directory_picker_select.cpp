// src: client.dll:0xbb97a0 (432 B), imp:tier0.dll!_V_strncpy, V_RemoveDotSlashes, V_StripTrailingSlash,
//      _V_AppendSlash, V_stricmp_fast; calls client.dll:0xb60960 (CDropDown::SetSelected).
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include)
#include <stddef.h>
#include <stdint.h>
#include <string.h>

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int nMaxLen);         // src: imp:tier0.dll!_V_strncpy
extern "C" __declspec(dllimport) bool V_RemoveDotSlashes(char* pFilename, char separator = '\\');     // src: imp:tier0.dll!V_RemoveDotSlashes
extern "C" __declspec(dllimport) void V_StripTrailingSlash(char* ppath);                              // src: imp:tier0.dll!V_StripTrailingSlash
extern "C" __declspec(dllimport) void _V_AppendSlash(char* pStr, int strSize, char separator = '\\'); // src: imp:tier0.dll!_V_AppendSlash
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);                  // src: imp:tier0.dll!V_stricmp_fast

#pragma pack(push, 4)
struct CPanelHandle {
    union {
        uint64_t m_Value;
        struct {
            uint32_t m_nIndex;
            uint32_t m_nSerial;
        };
    };
    CPanelHandle() : m_Value(0) {}
    bool operator==(const CPanelHandle& rhs) const {
        return m_nIndex == rhs.m_nIndex && m_nSerial == rhs.m_nSerial;
    }
    bool operator!=(const CPanelHandle& rhs) const {
        return !(*this == rhs);
    }
    CPanelHandle& operator=(const CPanelHandle& rhs) {
        m_Value = rhs.m_Value;
        return *this;
    }
};
#pragma pack(pop)

extern CPanelHandle g_InvalidPanelHandle; // src: client.dll:0x1052a50

struct IFileSystem {
    virtual void v000(); virtual void v008(); virtual void v010(); virtual void v018();
    virtual void v020(); virtual void v028(); virtual void v030(); virtual void v038();
    virtual void v040(); virtual void v048(); virtual void v050(); virtual void v058();
    virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078();
    virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098();
    virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8();
    virtual void v0c0(); virtual void v0c8(); virtual void v0d0(); virtual void v0d8();
    virtual void v0e0(); virtual void v0e8(); virtual void v0f0();
    virtual bool IsDirectory(const char* pFileName, const char* pPathID); // +0xf8
};

extern IFileSystem* g_pFullFileSystem; // src: client.dll:0x111bc20

namespace panorama {

class IUIPanelClient;

struct IUIPanel {
    virtual void v000(); virtual void v008(); virtual void v010(); virtual void v018();
    virtual void v020(); virtual void v028(); virtual void v030();
    virtual IUIPanelClient* ClientPtr(); // +0x38
    virtual void v040();
    virtual const char* GetID(); // +0x48
    virtual void v050(); virtual void v058();
    virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078();
    virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098();
    virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8();
    virtual void v0c0(); virtual void v0c8(); virtual void v0d0(); virtual void v0d8();
    virtual void v0e0(); virtual void v0e8(); virtual void v0f0(); virtual void v0f8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8();
    virtual int GetChildCount(); // +0x1b0
    virtual IUIPanel* GetChild(int i); // +0x1b8
};

struct IUIEngine {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual IUIPanel* GetPanelFromHandle(const CPanelHandle& hPanel); // +0x118
};

} // namespace panorama

extern panorama::IUIEngine* g_pUIEngine; // src: client.dll:0x1121670

namespace panorama {

class IUIPanelClient {
public:
    virtual IUIPanel* GetPanel(); // +0x00
    IUIPanel* m_pPanel;           // +0x08
};

class CPanel2D : public IUIPanelClient {
public:
    virtual void v008(); virtual void v010();
    virtual void v018(); virtual void v020(); virtual void v028(); virtual void v030();
    virtual void v038(); virtual void v040(); virtual void v048(); virtual void v050();
    virtual void v058(); virtual void v060(); virtual void v068(); virtual void v070();
    virtual void v078(); virtual void v080(); virtual void v088(); virtual void v090();
    virtual void v098(); virtual void v0a0(); virtual void v0a8(); virtual void v0b0();
    virtual void v0b8(); virtual void v0c0(); virtual void v0c8(); virtual void v0d0();
    virtual void v0d8(); virtual void v0e0(); virtual void v0e8(); virtual void v0f0();
    virtual void v0f8(); virtual void v100(); virtual void v108(); virtual void v110();
    virtual void v118(); virtual void v120(); virtual void v128(); virtual void v130();
    virtual void v138(); virtual void v140(); virtual void v148(); virtual void v150();
    virtual void v158(); virtual void v160(); virtual void v168(); virtual void v170();
    virtual void v178(); virtual void v180(); virtual void v188(); virtual void v190();
    virtual void v198(); virtual void v1a0(); virtual void v1a8(); virtual void v1b0();
    virtual void v1b8(); virtual void v1c0(); virtual void v1c8(); virtual void v1d0();
    virtual void v1d8(); virtual void v1e0(); virtual void v1e8(); virtual void v1f0();
    virtual void v1f8(); virtual void v200(); virtual void v208(); virtual void v210();
    virtual void v218(); virtual void v220(); virtual void v228(); virtual void v230();
    virtual void v238(); virtual void v240(); virtual void v248(); virtual void v250();
    virtual void v258(); virtual void v260(); virtual void v268(); virtual void v270();
    virtual void v278(); virtual void v280();
    virtual const char* GetText(); // +0x288

    uint64_t m_unk10; // +0x10
    uint64_t m_unk18; // +0x18
};

template <typename T>
class CPanelPtr {
public:
    CPanelHandle m_Handle;

    T* Get() {
        if (m_Handle != g_InvalidPanelHandle && g_pUIEngine) {
            IUIPanel* pPanel = g_pUIEngine->GetPanelFromHandle(m_Handle);
            if (pPanel) {
                return static_cast<T*>(pPanel->ClientPtr());
            }
            m_Handle = g_InvalidPanelHandle;
        }
        return nullptr;
    }
};

class CDropDown : public CPanel2D {
public:
    CPanelPtr<CPanel2D> m_hMenu; // +0x20

    void SetSelected(const char* pszID, bool bNotify); // src: client.dll:0xb60960
};

class CDirectoryPicker : public CPanel2D {
public:
    CDropDown* m_pDropDown; // +0x20
    uint64_t m_unk28; uint64_t m_unk30; uint64_t m_unk38;
    uint64_t m_unk40; uint64_t m_unk48; uint64_t m_unk50; uint64_t m_unk58;
    uint64_t m_unk60; uint64_t m_unk68; uint64_t m_unk70; uint64_t m_unk78;
    uint32_t m_unk80;
    uint8_t m_unk84;
    char m_szPath[1024]; // +0x85

    // src: guess - normalizes directory path and selects matching dropdown entry (client.dll:0xbb97a0)
    void NormalizeAndSelectPath();
};

void CDirectoryPicker::NormalizeAndSelectPath() {
    char szPath[1040];
    _V_strncpy(szPath, m_szPath, 780);
    V_RemoveDotSlashes(szPath, '\\');
    if (static_cast<int>(strlen(szPath)) != 3) {
        V_StripTrailingSlash(szPath);
    }
    if (g_pFullFileSystem->IsDirectory(szPath, nullptr)) {
        _V_AppendSlash(szPath, sizeof(szPath), '\\');
        _V_strncpy(m_szPath, szPath, sizeof(m_szPath));
    }

    CPanel2D* pMenu = m_pDropDown->m_hMenu.Get();
    for (int i = 0; i < pMenu->m_pPanel->GetChildCount(); ++i) {
        IUIPanel* pChildPanel = pMenu->m_pPanel->GetChild(i);
        CPanel2D* pChild = pChildPanel ? static_cast<CPanel2D*>(pChildPanel->ClientPtr()) : nullptr;
        if (V_stricmp_fast(pChild->GetText(), m_szPath) == 0) {
            m_pDropDown->SetSelected(pChild->m_pPanel->GetID(), false);
            break;
        }
    }
}

} // namespace panorama
