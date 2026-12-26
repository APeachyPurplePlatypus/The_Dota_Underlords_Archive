#pragma once
// CBaseCombatCharacter methods that server_entities.h does not declare in the class (SDK basecombatcharacter.cpp names).
#include "server_entities.h"

class CBaseCombatCharacterEffectOps : public CBaseCombatCharacter {
public:
    void SetEffects(int nEffects) override; // slot 196, server.dll:0x7c2bf0 (267 B)
};
static_assert(sizeof(CBaseCombatCharacterEffectOps) == sizeof(CBaseCombatCharacter), "CBaseCombatCharacterEffectOps adds no fields");
