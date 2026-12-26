#pragma once
// What CDAC_Ability::GetAbilityTargetType (slot 217) returns.
// guess: names, from the cases of server.dll:0x2c2500 (choice of the next cast) and 0x2c2950 (check of the current one)

enum EDACAbilityTargetType {
    k_EDACAbilityTargetType_None = 0,
    k_EDACAbilityTargetType_Unit = 1,
    k_EDACAbilityTargetType_Position = 2,
    k_EDACAbilityTargetType_UnitAndPosition = 3,
    k_EDACAbilityTargetType_OptionalUnit = 4,
};
