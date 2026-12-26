#pragma once
#include <stdint.h>

// src: str "[A:%u:%u:%u]" (Steamworks public SDK CSteamID layout)
enum EAccountType
{
	k_EAccountTypeInvalid = 0,
	k_EAccountTypeIndividual = 1,
	k_EAccountTypeMultiseat = 2,
	k_EAccountTypeGameServer = 3,
	k_EAccountTypeAnonGameServer = 4,
	k_EAccountTypePending = 5,
	k_EAccountTypeContentServer = 6,
	k_EAccountTypeClan = 7,
	k_EAccountTypeChat = 8,
	k_EAccountTypeConsoleUser = 9,
	k_EAccountTypeAnonUser = 10,
};

enum EChatSteamIDInstanceFlags
{
	k_EChatInstanceFlagClan = 0x80000,
	k_EChatInstanceFlagLobby = 0x40000,
};

extern "C" int V_snprintf( char *pDest, int maxLen, const char *pFormat, ... );

class CSteamID
{
public:
	const char *Render() const;

private:
	union SteamID_t
	{
		struct SteamIDComponent_t
		{
			uint32_t m_unAccountID : 32;
			unsigned int m_unAccountInstance : 20;
			unsigned int m_EAccountType : 4;
			int m_EUniverse : 8;
		} m_comp;
		uint64_t m_unAll64Bits;
	} m_steamid;
};
