#pragma once
// src: imp:tier0.dll!g_VProfCurrentProfile,
//      imp:tier0.dll!?EnterScope@CVProfile@@QEAAXPEBDH0_NH@Z,
//      imp:tier0.dll!?ExitScope@CVProfile@@QEAAXXZ;
//      str "PanoramaUI", "CPanel2D::SetDialogVariable - char *",
//          "CPanel2D::SetDialogVariable - int", "CPanel2D::SetDialogVariable - time",
//          "CPanel2D::SetDialogVariableFloat", "CPanel2D::SetDialogVariableInt",
//          "CPanel2D::SetDialogVariableUint";
//      verified against client.dll:0xafe340, 0xafe3f0, 0xafe4b0, 0xafe560, 0xafe610, 0xafe6d0, 0xafe8a0.
// Standalone Source 2 Panorama CPanel2D dialog variable setter overloads header
// (reads frozen panorama_panel2d.h and loopmodegame.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"
#include "source2/loopmodegame.h"

namespace panorama {

class IDialogVariableStore {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void SetDialogVariableInt32(IUIPanel* pPanel, const char* pszVar, int32_t nVal) = 0;      // slot 9 (+0x48)
    virtual void v10() = 0;
    virtual void SetDialogVariableTime(IUIPanel* pPanel, const char* pszVar, int64_t nTime) = 0;      // slot 11 (+0x58)
    virtual void SetDialogVariableString(IUIPanel* pPanel, const char* pszVar, const char* pszVal) = 0; // slot 12 (+0x60)
    virtual void SetDialogVariableInt64(IUIPanel* pPanel, const char* pszVar, int64_t nVal) = 0;      // slot 13 (+0x68)
    virtual void SetDialogVariableUint64(IUIPanel* pPanel, const char* pszVar, uint64_t nVal) = 0;    // slot 14 (+0x70)
    virtual void SetDialogVariableFloat(IUIPanel* pPanel, const char* pszVar, float flVal) = 0;       // slot 15 (+0x78)
};

class IUIEngineDialogVarAccess {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual IDialogVariableStore* GetDialogVariableStore() = 0; // slot 20 (+0xa0)
};

// Derives directly from frozen CPanel2D (panorama_panel2d.h) read-only.
class CPanel2DDialogVarOps : public CPanel2D {
public:
    void SetDialogVariable(const char* pszVar, const char* pszVal);       // client.dll:0xafe340 (173 B, exact-refs)
    void SetDialogVariable(const char* pszVar, const CUtlString& sVal);   // client.dll:0xafe3f0 (187 B, exact-refs)
    void SetDialogVariable(const char* pszVar, int32_t nVal);             // client.dll:0xafe4b0 (173 B, exact-refs)
    void SetDialogVariableTime(const char* pszVar, int64_t nTime);        // client.dll:0xafe560 (173 B, exact-refs)
    void SetDialogVariableFloat(const char* pszVar, float flVal);         // client.dll:0xafe610 (183 B, exact-refs)
    void SetDialogVariableInt(const char* pszVar, int64_t nVal);          // client.dll:0xafe6d0 (173 B, exact-refs)
    void SetDialogVariableUint(const char* pszVar, uint64_t nVal);        // client.dll:0xafe8a0 (173 B, exact-refs)
};

} // namespace panorama
