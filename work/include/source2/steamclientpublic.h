#pragma once
// Steam id type shared by server.dll and client.dll.
// src: Steamworks public SDK steam/steamclientpublic.h (EUniverse, EAccountType, chat instance flags, class CSteamID:
//      bit layout, constructors and inline accessors in the SDK's own form).
// Evidence in this binary: CSteamID::Render server.dll:0xb4cda0 / client.dll:0xaa1800 (account type = bits 20..23 of
//      the high dword, universe = signed top byte, chat flags at instance bits 19 and 18); CSteamID::SetFromString
//      client.dll:0xaa1a20; the zeroing default constructor is inlined into panel constructors that hold an id member
//      (CDAC_UI_PartyInvite factory client.dll:0x1aa290 stores one 64-bit zero at +0x20 before the layout is loaded).
// The one shared copy: replaces work/src/server.dll/include/w203_steamclientpublic.h and
// work/src/client.dll/include/w210_steamid.h (same layout; those lacked the constructors).
#include <stdint.h>

typedef unsigned int uint;
typedef uint64_t uint64;
typedef uint32_t uint32;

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

const unsigned int k_unSteamAccountIDMask = 0xFFFFFFFF;
const unsigned int k_unSteamAccountInstanceMask = 0x000FFFFF;
const unsigned int k_unSteamUserDefaultInstance = 1;

// Special flags for Chat accounts - they go in the top 8 bits of the steam ID's "instance"
enum EChatSteamIDInstanceFlags
{
	k_EChatAccountInstanceMask = 0x00000FFF,
	k_EChatInstanceFlagClan = ( k_unSteamAccountInstanceMask + 1 ) >> 1,
	k_EChatInstanceFlagLobby = ( k_unSteamAccountInstanceMask + 1 ) >> 2,
	k_EChatInstanceFlagMMSLobby = ( k_unSteamAccountInstanceMask + 1 ) >> 3,
};

class CSteamID
{
public:
	CSteamID()
	{
		m_steamid.m_comp.m_unAccountID = 0;
		m_steamid.m_comp.m_EAccountType = k_EAccountTypeInvalid;
		m_steamid.m_comp.m_EUniverse = k_EUniverseInvalid;
		m_steamid.m_comp.m_unAccountInstance = 0;
	}

	CSteamID( uint32 unAccountID, EUniverse eUniverse, EAccountType eAccountType )
	{
		Set( unAccountID, eUniverse, eAccountType );
	}

	CSteamID( uint32 unAccountID, unsigned int unAccountInstance, EUniverse eUniverse, EAccountType eAccountType )
	{
		InstancedSet( unAccountID, unAccountInstance, eUniverse, eAccountType );
	}

	CSteamID( uint64 ulSteamID )
	{
		SetFromUint64( ulSteamID );
	}

	void Set( uint32 unAccountID, EUniverse eUniverse, EAccountType eAccountType )
	{
		m_steamid.m_comp.m_unAccountID = unAccountID;
		m_steamid.m_comp.m_EUniverse = eUniverse;
		m_steamid.m_comp.m_EAccountType = eAccountType;

		if ( eAccountType == k_EAccountTypeClan || eAccountType == k_EAccountTypeGameServer )
		{
			m_steamid.m_comp.m_unAccountInstance = 0;
		}
		else
		{
			m_steamid.m_comp.m_unAccountInstance = k_unSteamUserDefaultInstance;
		}
	}

	void InstancedSet( uint32 unAccountID, uint32 unInstance, EUniverse eUniverse, EAccountType eAccountType )
	{
		m_steamid.m_comp.m_unAccountID = unAccountID;
		m_steamid.m_comp.m_EUniverse = eUniverse;
		m_steamid.m_comp.m_EAccountType = eAccountType;
		m_steamid.m_comp.m_unAccountInstance = unInstance;
	}

	void SetFromUint64( uint64 ulSteamID )
	{
		m_steamid.m_unAll64Bits = ulSteamID;
	}

	void Clear()
	{
		m_steamid.m_comp.m_unAccountID = 0;
		m_steamid.m_comp.m_EAccountType = k_EAccountTypeInvalid;
		m_steamid.m_comp.m_EUniverse = k_EUniverseInvalid;
		m_steamid.m_comp.m_unAccountInstance = 0;
	}

	// src: public Steamworks SDK steam/steamclientpublic.h; expanded at server.dll:0x31c2e1
	bool IsValid() const
	{
		if ( m_steamid.m_comp.m_EAccountType <= k_EAccountTypeInvalid || m_steamid.m_comp.m_EAccountType >= k_EAccountTypeMax )
			return false;

		if ( m_steamid.m_comp.m_EUniverse <= k_EUniverseInvalid || m_steamid.m_comp.m_EUniverse >= k_EUniverseMax )
			return false;

		if ( m_steamid.m_comp.m_EAccountType == k_EAccountTypeIndividual )
		{
			if ( m_steamid.m_comp.m_unAccountID == 0 || m_steamid.m_comp.m_unAccountInstance != k_unSteamUserDefaultInstance )
				return false;
		}

		if ( m_steamid.m_comp.m_EAccountType == k_EAccountTypeClan )
		{
			if ( m_steamid.m_comp.m_unAccountID == 0 || m_steamid.m_comp.m_unAccountInstance != 0 )
				return false;
		}

		if ( m_steamid.m_comp.m_EAccountType == k_EAccountTypeGameServer )
		{
			if ( m_steamid.m_comp.m_unAccountID == 0 )
				return false;
		}

		return true;
	}

	uint64 ConvertToUint64() const
	{
		return m_steamid.m_unAll64Bits;
	}

	// Create an anonymous game server login to be filled in by the AM
	void CreateBlankAnonLogon( EUniverse eUniverse )
	{
		m_steamid.m_comp.m_unAccountID = 0;
		m_steamid.m_comp.m_EAccountType = k_EAccountTypeAnonGameServer;
		m_steamid.m_comp.m_EUniverse = eUniverse;
		m_steamid.m_comp.m_unAccountInstance = 0;
	}

	uint32 GetAccountID() const { return m_steamid.m_comp.m_unAccountID; }
	uint32 GetUnAccountInstance() const { return m_steamid.m_comp.m_unAccountInstance; }
	EAccountType GetEAccountType() const { return ( EAccountType ) m_steamid.m_comp.m_EAccountType; }
	EUniverse GetEUniverse() const { return m_steamid.m_comp.m_EUniverse; }

	// steamid.cpp
	const char *Render() const;                                              // src: server.dll:0xb4cda0, client.dll:0xaa1800
	void SetFromString( const char *pchSteamID, EUniverse eDefaultUniverse ); // src: client.dll:0xaa1a20

	inline bool operator==( const CSteamID &val ) const { return m_steamid.m_unAll64Bits == val.m_steamid.m_unAll64Bits; }
	inline bool operator!=( const CSteamID &val ) const { return !operator==( val ); }
	inline bool operator<( const CSteamID &val ) const { return m_steamid.m_unAll64Bits < val.m_steamid.m_unAll64Bits; }
	inline bool operator>( const CSteamID &val ) const { return m_steamid.m_unAll64Bits > val.m_steamid.m_unAll64Bits; }

private:
	union SteamID_t
	{
		struct SteamIDComponent_t
		{
			uint32 m_unAccountID : 32;
			unsigned int m_unAccountInstance : 20;
			unsigned int m_EAccountType : 4;
			EUniverse m_EUniverse : 8;
		} m_comp;

		uint64 m_unAll64Bits;
	} m_steamid;
};
static_assert( sizeof( CSteamID ) == 8, "CSteamID size" );
