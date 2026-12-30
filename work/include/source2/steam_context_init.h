#pragma once

// src: steam_api64.dll import shared by input and user stats.
extern "C" __declspec(dllimport) void* SteamInternal_ContextInit(void* pContextInitData);
