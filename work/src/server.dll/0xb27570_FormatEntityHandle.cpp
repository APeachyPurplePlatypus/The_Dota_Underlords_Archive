// src: str "NULL" "%d (s/n %d)" - format packed entity handle to string (server.dll:0xb27570, client.dll:0xa55060)
#include <stdint.h>

struct OutputBuf {
    void Set(const char* pszText);
    void Format(const char* pszFmt, ...);
};

struct CEntityHandle {
    uint32_t m_Index;

    int GetEntryIndex() const {
        if (m_Index == 0xffffffffu) {
            return 0x7fff;
        }
        return m_Index & 0x7fff;
    }

    int GetSerialNumber() const {
        return m_Index >> 15;
    }
};

struct EntityHandleWrap {
    uint64_t m_Value;
};

static inline CEntityHandle UnpackHandle(uint32_t nRaw) {
    CEntityHandle h;
    if (nRaw == 0xffffffu) {
        h.m_Index = 0xffffffffu;
    } else {
        h.m_Index = ((nRaw & 0xffc000u) << 1) | (nRaw & 0x3fffu);
    }
    return h;
}

bool FormatEntityHandle(const EntityHandleWrap* pHandle, OutputBuf* pOut) {
    uint64_t nFull = pHandle->m_Value;
    if (nFull == 0xffffffULL) {
        pOut->Set("NULL");
        return true;
    }
    CEntityHandle h = UnpackHandle(static_cast<uint32_t>(nFull));
    pOut->Format("%d (s/n %d)", h.GetEntryIndex(), h.GetSerialNumber());
    return true;
}
