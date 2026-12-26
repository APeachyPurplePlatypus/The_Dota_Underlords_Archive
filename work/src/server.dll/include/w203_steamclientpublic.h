#pragma once
// src: Steamworks public SDK steam/steamclientpublic.h (EUniverse, EAccountType, chat instance flags, CSteamID bit layout)
//      confirmed by server.dll:0xb4cda0 / client.dll:0xaa1800 (CSteamID::Render): account type = bits 20..23 of the
//      high dword, universe = signed top byte, chat flags tested at instance bits 19 and 18.
#include <stdint.h>

enum EUniverse
{
	k_EUniverseInvalid = 0,
	k_EUniversePublic = 1,
	k_EUniverseBeta = 2,
	k_EUniverseInternal = 3,
	k_EUniverseDev = 4,
	k_EUniverseMax
};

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
	k_EAccountTypeMax
};

const unsigned int k_unSteamAccountInstanceMask = 0x000FFFFF;

// Special flags for Chat accounts - they go in the top 8 bits of the steam ID's "instance"
enum EChatSteamIDInstanceFlags
{
	k_EChatAccountInstanceMask = 0x00000FFF,
	k_EChatInstanceFlagClan = ( k_unSteamAccountInstanceMask + 1 ) >> 1,
	k_EChatInstanceFlagLobby = ( k_unSteamAccountInstanceMask + 1 ) >> 2,
	k_EChatInstanceFlagMMSLobby = ( k_unSteamAccountInstanceMask + 1 ) >> 3,
};

const unsigned int k_unSteamUserDefaultInstance = 1;

extern "C" __declspec(dllimport) int V_snprintf( char *pDest, int maxLen, const char *pFormat, ... );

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
			EUniverse m_EUniverse : 8;
		} m_comp;
		uint64_t m_unAll64Bits;
	} m_steamid;
};
