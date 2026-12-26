// src: str "IsLocked", "sortname" (client.dll:0x190f50)
// Comparator ordering panels by "IsLocked" class then "sortname" string attribute.
#include <stddef.h>
#include <stdint.h>
#include <string.h>

struct IUIPanelSortRaw {
    bool HasClass(const char* pszClass) const {
        typedef bool (*FnHasClass)(const IUIPanelSortRaw*, const char*);
        void** vt = *reinterpret_cast<void***>(const_cast<IUIPanelSortRaw*>(this));
        return reinterpret_cast<FnHasClass>(vt[0x4b0 / 8])(this, pszClass);
    }

    const char* GetAttributeString(const char* pszName, const char* pszDefault) const {
        typedef const char* (*FnGetAttrStr)(const IUIPanelSortRaw*, const char*, const char*);
        void** vt = *reinterpret_cast<void***>(const_cast<IUIPanelSortRaw*>(this));
        return reinterpret_cast<FnGetAttrStr>(vt[0x918 / 8])(this, pszName, pszDefault);
    }
};

class CSortPanel2D {
public:
    void* m_pVTable;
    IUIPanelSortRaw* m_pUIPanel; // +0x08
};

int ComparePanelsByLockedAndSortName(void* pUnused, CSortPanel2D* const* ppA, CSortPanel2D* const* ppB) {
    (void)pUnused;
    CSortPanel2D* pA = *ppA;
    CSortPanel2D* pB = *ppB;
    bool bLockedA = pA->m_pUIPanel->HasClass("IsLocked");
    bool bLockedB = pB->m_pUIPanel->HasClass("IsLocked");
    if (bLockedA == bLockedB) {
        const char* pszNameA = pA->m_pUIPanel->GetAttributeString("sortname", "");
        const char* pszNameB = pB->m_pUIPanel->GetAttributeString("sortname", "");
        return strcmp(pszNameA, pszNameB);
    }
    return (bLockedA <= bLockedB) ? -1 : 1;
}
