// src: guess - member-style invoker thunk calling raw string factory fn returning owned CUtlString (client.dll:0x724600)
#include <stddef.h>
#include <stdint.h>

class COwnedCUtlString {
public:
    void Purge(); // src: client.dll:0xaf4d00
    ~COwnedCUtlString() {
        if (m_pString) {
            Purge();
        }
    }
    COwnedCUtlString(COwnedCUtlString&& other) : m_pString(other.m_pString) {
        other.m_pString = nullptr;
    }
    char* m_pString; // +0x00
};

using StringFactoryFn = COwnedCUtlString (*)(int nParam0, const void* pParam1, uint32_t nParam2);

class CStringFactoryThunk {
public:
    COwnedCUtlString Invoke(int nParam0, const void* pParam1, uint32_t nParam2) const; // src: guess - forward to function pointer at this (client.dll:0x724600)
};

COwnedCUtlString CStringFactoryThunk::Invoke(int nParam0, const void* pParam1, uint32_t nParam2) const {
    auto fn = reinterpret_cast<StringFactoryFn>(const_cast<CStringFactoryThunk*>(this));
    return fn(nParam0, pParam1, nParam2);
}
