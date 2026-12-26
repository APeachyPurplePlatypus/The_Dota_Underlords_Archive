#pragma once
// src: public Source SDK game/server/hintsystem.h CHintSystem. Offsets: server.dll:0x867be8 (m_HintHistory at +0x10).
#include "source2/tier1/utlhashmaplarge.h" // CVarBitVecBase
#include <stddef.h>

class CBasePlayer;

class CHintSystem {
public:
    void ResetHints() { m_HintHistory.ClearAll(); }

private:
    CBasePlayer* m_pPlayer;                                 // +0x00 guess: name (public SDK order)
    const char** m_pszHintMessages;                         // +0x08 guess: name (public SDK order)
    CBitVecT<CVarBitVecBase<unsigned short>> m_HintHistory; // +0x10 hints already shown (public SDK CVarBitVec)
};
