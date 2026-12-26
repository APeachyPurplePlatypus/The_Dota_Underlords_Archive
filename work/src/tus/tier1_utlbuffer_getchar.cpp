// src: public/tier1/utlbuffer.h, tier1/utlbuffer.cpp
//      host.dll:0x1b04b0, server.dll:0x6d5610, client.dll:0x5b75f0 (CUtlBuffer::GetChar; 3-DLL shared exact-refs)
// Reconstructed Source 2 Translation Unit: tier1/utlbuffer.cpp (GetChar).
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/tier1/legacy/utlbuffer.h" // legacy header (i5 2026-11-28): GetChar is inline in the SDK-form header

char CUtlBuffer::GetChar() {
    if (CheckGet(sizeof(char))) {
        char c = *static_cast<const char*>(PeekGet());
        m_nGet += sizeof(char);
        return c;
    }
    return 0;
}
