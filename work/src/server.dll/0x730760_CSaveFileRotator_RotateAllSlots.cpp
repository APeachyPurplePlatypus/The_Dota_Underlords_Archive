// src: disasm, str
#include <cstdint>

class CSaveFileRotator {
public:
    void RotateSaveSlot(const char* pszBaseName, const char* pszExt, int nSlot);
    void RotateAllSlots(const char* pszBaseName, int nCount);
};

void CSaveFileRotator::RotateAllSlots(const char* pszBaseName, int nCount) {
    for (int i = nCount; i > 0; --i) {
        RotateSaveSlot(pszBaseName, "sav", i);
        RotateSaveSlot(pszBaseName, "jpg", i);
    }
}
