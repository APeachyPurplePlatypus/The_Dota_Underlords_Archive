#pragma once
// src: Steamworks public SDK steam/steamclientpublic.h (EUniverse, EAccountType, chat instance flags, CSteamID bit
//      layout and inline setters InstancedSet / CreateBlankAnonLogon / SetFromUint64); same layout as
//      work/src/server.dll/include/w203_steamclientpublic.h (CSteamID::Render, server.dll:0xb4cda0). Do not include
//      both headers in one translation unit.
//      CSteamID::SetFromString (steamid.cpp): client.dll:0xaa1a20 (str "(%u)", "%u:%u:%u", "%u:%u", "%u").
#include <stdint.h>
#include <string.h>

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

typedef unsigned int uint;
typedef uint64_t uint64;
typedef uint32_t uint32;

// src: imp:tier0.dll!V_sscanf, imp:tier0.dll!V_atoui64 (tier0 string helpers, called through the IAT)
extern "C" __declspec(dllimport) int V_sscanf( const char *pBuffer, const char *pFormat, ... );
extern "C" __declspec(dllimport) uint64 V_atoui64( const char *pString );

class CSteamID
{
public:
	void SetFromString( const char *pchSteamID, EUniverse eDefaultUniverse );

	void SetFromUint64( uint64 ulSteamID )
	{
		m_steamid.m_unAll64Bits = ulSteamID;
	}

	void InstancedSet( uint32 unAccountID, uint32 unInstance, EUniverse eUniverse, EAccountType eAccountType )
	{
		m_steamid.m_comp.m_unAccountID = unAccountID;
		m_steamid.m_comp.m_EUniverse = eUniverse;
		m_steamid.m_comp.m_EAccountType = eAccountType;
		m_steamid.m_comp.m_unAccountInstance = unInstance;
	}

	// Create an anonymous game server login to be filled in by the AM
	void CreateBlankAnonLogon( EUniverse eUniverse )
	{
		m_steamid.m_comp.m_unAccountID = 0;
		m_steamid.m_comp.m_EAccountType = k_EAccountTypeAnonGameServer;
		m_steamid.m_comp.m_EUniverse = eUniverse;
		m_steamid.m_comp.m_unAccountInstance = 0;
	}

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
