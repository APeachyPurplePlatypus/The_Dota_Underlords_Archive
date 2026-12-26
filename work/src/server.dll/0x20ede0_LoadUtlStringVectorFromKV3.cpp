// src: host.dll:0x1b1190 (LoadUtlStringVectorFromKV3, 2-DLL shared, 427 B x 2 = +854 B)
// src: guess - Populate a CUtlVector<CUtlString> from a KeyValues3 array or scalar string value.

#include <stdint.h>
#include <stddef.h>

class CUtlString {
public:
    char* m_pString;

    ~CUtlString() {
        if (m_pString) {
            FreeMemoryBlock();
        }
    }

    void FreeMemoryBlock();
    CUtlString& operator=(const char* pValue);
};
static_assert(sizeof(CUtlString) == 0x08, "CUtlString size");

template <class T>
class CUtlMemory {
public:
    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;
};

template <class T>
class CUtlVector {
public:
    int m_Size;
    CUtlMemory<T> m_Memory;

    int Count() const { return m_Size; }
    T& operator[](int i) { return m_Memory.m_pMemory[i]; }
    int InsertMultipleBefore(int elem, int num);

    void RemoveAll() {
        for (int i = m_Size; --i >= 0;) {
            m_Memory.m_pMemory[i].~T();
        }
        m_Size = 0;
    }

    void RemoveMultipleFromTail(int num) {
        int elem = m_Size - num;
        for (int i = elem; i < m_Size; ++i) {
            m_Memory.m_pMemory[i].~T();
        }
        m_Size -= num;
    }

    void SetCount(int count) {
        int delta = count - m_Size;
        if (delta > 0) {
            InsertMultipleBefore(m_Size, delta);
        } else if (delta < 0) {
            RemoveMultipleFromTail(-delta);
        }
    }
};

struct KeyValues3 {
    uint64_t m_bStandalone : 1;
    uint64_t m_bHasMeta : 1;
    uint64_t m_nTypeEx : 8;
    uint64_t m_nFlags : 16;
    uint64_t m_nClusterIndex : 6;
    uint64_t m_nArraySubType : 5;
    uint64_t m_nHighRest : 27;
    uint64_t m_nValue;

    uint8_t GetType() const { return (uint8_t)(m_nTypeEx & 0x0f); }
    int GetArrayLength() const;
    KeyValues3* GetArrayElementChecked(int nIndex);
    const char* GetString(const char* pDefault) const;
};
static_assert(sizeof(KeyValues3) == 0x10, "KeyValues3 size");

void LoadUtlStringVectorFromKV3(CUtlVector<CUtlString>& out, KeyValues3* pKV) {
    if (!pKV) {
        out.RemoveAll();
        return;
    }
    if (pKV->GetType() == 8) {
        out.SetCount(pKV->GetArrayLength());
        for (int i = 0; i < pKV->GetArrayLength(); ++i) {
            out[i] = pKV->GetArrayElementChecked(i)->GetString("");
        }
    } else {
        out.SetCount(1);
        out[0] = pKV->GetString("");
    }
}
