// src: disasm, str
#include <cstdint>
#include <cstring>

struct IMemAlloc {
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void Free(void* pMem) = 0;
    virtual void* Expand(void* pMem, size_t nSize) = 0;
    virtual size_t GetSize(void* pMem) = 0;
    virtual void FreeEx(void* pMem) = 0;
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

struct CSoundOpVarInput {
    uint64_t m_aCallerInfo[2]; // +0x00..+0x0f
    union {
        uint64_t m_nRaw;
        double m_flDouble;
    };                         // +0x10
    uint16_t m_nType;          // +0x18
};

struct CSoundOpVarValue {
    uint8_t m_nVarType;   // +0x00
    uint32_t m_nSize;     // +0x04
    uint32_t m_nAlloc;    // +0x08
    union {
        uint64_t m_nInlineBits;
        void* m_pHeapData;
    };                    // +0x10

    CSoundOpVarValue(float flVal) {
        m_nInlineBits = 0;
        memcpy(&m_nInlineBits, &flVal, sizeof(float));
        m_nSize = 4;
        m_nVarType = 8;
        m_nAlloc = 4;
    }

    ~CSoundOpVarValue() {
        if (m_nAlloc > 8) {
            g_pMemAlloc->FreeEx(m_pHeapData);
        }
    }
};

class CSoundOpVarEntity {
public:
    uint64_t m_aBaseFields[136]; // +0x000..+0x43f
    uint32_t m_nGuidLow;         // +0x440
    uint32_t m_nGuidHigh;        // +0x444
    const char* m_pszOpVarName;  // +0x448
    float m_flOpVarValue;        // +0x450

    void SetSoundOpVar(uint64_t nGuid, const char* pszName, CSoundOpVarValue* pVal, int nFlags);
    void InputSetGuidAndApply(CSoundOpVarInput& inputData);
};

void CSoundOpVarEntity::InputSetGuidAndApply(CSoundOpVarInput& inputData) {
    uint64_t nGuid = (inputData.m_nType == 0x22)
        ? static_cast<uint64_t>(static_cast<uint16_t>(static_cast<int32_t>(inputData.m_flDouble)))
        : inputData.m_nRaw;
    m_nGuidLow = static_cast<uint32_t>(nGuid);
    m_nGuidHigh = static_cast<uint32_t>(nGuid >> 32);
    if (static_cast<uint32_t>(nGuid) != 0) {
        CSoundOpVarValue val(m_flOpVarValue);
        const char* pszName = m_pszOpVarName ? m_pszOpVarName : "";
        uint64_t nStoredGuid = *reinterpret_cast<uint64_t*>(&m_nGuidLow);
        SetSoundOpVar(nStoredGuid, pszName, &val, 0);
    }
}
