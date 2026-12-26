// src: str ("wait", "notmostrecent", "quick", "autosave", "autosavedangerous")
//      disasm server.dll:0x782930..0x782a9f (367 B, 4 CHAININFO chunks), callers 0x73120b, 0x731a52
#include <stdint.h>

#include "source2/client_command_args.h"
#include "source2/tier1/utlstring.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* pStr1, const char* pStr2);

enum ESaveType : uint8_t { // src: guess - save type enum from string dispatch
    SAVE_NORMAL = 0,
    SAVE_QUICK = 1,
    SAVE_AUTOSAVE = 2,
    SAVE_AUTOSAVEDANGEROUS = 3,
};

struct SaveGameParams_t { // src: guess - save command parameters (sizeof 0x40, embedded in CEntity2SaveRestore at +0x20)
    ESaveType m_eSaveType;    // +0x00
    CUtlString m_sSaveName;   // +0x08
    CUtlString m_sStr1;       // +0x10
    CUtlString m_sStr2;       // +0x18
    CUtlString m_sStr3;       // +0x20
    CUtlString m_sStr4;       // +0x28
    CUtlString m_sStr5;       // +0x30
    bool m_bWait;             // +0x38
    bool m_bMostRecent;       // +0x39

    SaveGameParams_t(const char* pSaveName, const CCommand& args);
};

static_assert(sizeof(SaveGameParams_t) == 0x40, "SaveGameParams_t size");

SaveGameParams_t::SaveGameParams_t(const char* pSaveName, const CCommand& args)
    : m_eSaveType(SAVE_NORMAL),
      m_sSaveName(pSaveName),
      m_bWait(false),
      m_bMostRecent(true) {
    for (int i = 1; i < args.ArgC(); ++i) {
        if (!V_stricmp_fast(args.Arg(i), "wait")) {
            m_bWait = true;
        } else if (!V_stricmp_fast(args.Arg(i), "notmostrecent")) {
            m_bMostRecent = false;
        }
    }

    m_eSaveType = SAVE_NORMAL;
    if (!V_stricmp_fast(m_sSaveName.Get(), "quick")) {
        m_eSaveType = SAVE_QUICK;
    } else if (!V_stricmp_fast(m_sSaveName.Get(), "autosave")) {
        m_eSaveType = SAVE_AUTOSAVE;
    } else if (!V_stricmp_fast(m_sSaveName.Get(), "autosavedangerous")) {
        m_eSaveType = SAVE_AUTOSAVEDANGEROUS;
    }
}
