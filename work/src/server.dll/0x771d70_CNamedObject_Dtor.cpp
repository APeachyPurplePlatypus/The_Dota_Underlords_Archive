// src: disasm
#include <cstdint>

struct CUtlStringHolder {
    char* m_pString;
    void Purge();
    ~CUtlStringHolder() {
        if (m_pString) {
            Purge();
        }
    }
};

class CNamedObject {
public:
    virtual ~CNamedObject() = default;
    uint64_t m_aFields[6];    // +0x08..+0x37
    CUtlStringHolder m_sName; // +0x38 (total 0x40)
};

CNamedObject* CreateNamedObject() {
    return new CNamedObject();
}
