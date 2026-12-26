// src: RTTI panorama::CDebugStyleBlock; str "PropName", "PropValue", "Invalid property name", "Could not find layout panel",
//      "Could not replace defines", "Invalid property value", "Value set w/o name". guess: name. Area panorama.
#include "source2/panorama/debug_style_block.h"
#include "source2/panorama/iuilayoutmanager.h"
#include "source2/panorama_panel2d.h"
#include "source2/panorama_style_border.h"
#include <string.h>

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int nMaxLen); // src: imp:tier0.dll!_V_strncpy

namespace panorama {

struct UpdateStyleInMemory {};
template <typename EVENT, typename... ARGS>
bool DispatchEvent(EVENT, IUIPanelClient* pTarget, ARGS... args); // src: client.dll:0xb913e0 (<UpdateStyleInMemory>)

inline CTextEntry* FindTextEntry(CPanel2D* pParent, const char* pchID) {
    IUIPanel* pChild = pParent->m_pPanel->FindChild(pchID);
    return pChild ? static_cast<CTextEntry*>(pChild->ClientPtr()) : nullptr;
}

// A property name that is empty or starts a comment.
inline bool IsCommentOrEmpty(const char* pchName) {
    return pchName[0] == '\0' || (pchName[0] == '/' && (pchName[1] == '/' || pchName[1] == '*' || pchName[1] == '\0'));
}

// client.dll:0xb98c20
bool CDebugStyleBlock::CommitPropertyRow(CPanel2D* pEntry) {
    if (!pEntry || !m_bRowsChanged)
        return false;
    m_bRowsChanged = false;
    bool bValueEntry = strcmp(pEntry->m_pPanel->GetID(), "PropName") != 0;
    const char* pchID = pEntry->m_pPanel->GetID();
    if (bValueEntry && strcmp(pchID, "PropValue") != 0)
        return false;

    CPanel2D* pPropRow = ToPanel2D(pEntry->m_pPanel->GetParent());
    const char* pchName = FindTextEntry(pPropRow, "PropName")->GetText();
    const char* pchValue = FindTextEntry(pPropRow, "PropValue")->GetText();
    if (IsCommentOrEmpty(pchName)) {
        if (pchValue[0] != '\0') {
            AddPropertyError(pPropRow, "Value set w/o name");
            return true;
        }
        RemovePropertyError(pPropRow);
        DispatchEvent(UpdateStyleInMemory(), this);
        return true;
    }

    CStyleSymbol symName = ParseStylePropertyName(pchName);
    CStyleProperty* pProperty = UIEngine()->UIStyleFactory()->CreateStyleProperty(symName);
    if (!pProperty) {
        AddPropertyError(pPropRow, "Invalid property name");
        return true;
    }
    if (!bValueEntry)
        SetPropertyHelpTooltip(pPropRow, pProperty->GetDescription(symName));

    if (pchValue[0] == '\0') {
        RemovePropertyError(pPropRow);
    } else {
        IUILayoutFile* pLayoutFile = UIEngine()->UILayoutManager()->GetLayoutFile(CPanoramaSymbol(m_Location.m_symFile));
        if (!pLayoutFile) {
            AddPropertyError(pPropRow, "Could not find layout panel");
            UIEngine()->UIStyleFactory()->FreeStyleProperty(pProperty);
            return false;
        }
        char szValue[1024];
        _V_strncpy(szValue, pchValue, sizeof(szValue));
        if (!pLayoutFile->BReplaceDefines(szValue, sizeof(szValue), m_Location.m_nUnk04)) {
            AddPropertyError(pPropRow, "Could not replace defines");
            UIEngine()->UIStyleFactory()->FreeStyleProperty(pProperty);
            return false;
        }
        if (!pProperty->BSetFromString(symName, szValue)) {
            AddPropertyError(pPropRow, "Invalid property value");
        } else {
            RemovePropertyError(pPropRow);
            DispatchEvent(UpdateStyleInMemory(), this);
        }
    }
    UIEngine()->UIStyleFactory()->FreeStyleProperty(pProperty);
    return true;
}

} // namespace panorama
