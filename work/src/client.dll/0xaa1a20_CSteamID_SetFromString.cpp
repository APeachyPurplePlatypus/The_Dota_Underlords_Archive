// src: str "(%u)", "%u:%u:%u", "%u:%u", "%u" -- CSteamID::SetFromString (Steamworks steamid.cpp), client.dll:0xaa1a20
//      (661 B), neighbour of CSteamID::Render (client.dll:0xaa1800). gcsdk area recipe: 14.29.30037 valve, no extra flags.
//      V_sscanf / V_atoui64 are the tier0.dll imports.
#include <string.h>
#include "../../include/source2/steamclientpublic.h"

// src: imp:tier0.dll!V_sscanf, imp:tier0.dll!V_atoui64 (tier0 string helpers, called through the IAT)
extern "C" __declspec(dllimport) int V_sscanf( const char *pBuffer, const char *pFormat, ... );
extern "C" __declspec(dllimport) uint64 V_atoui64( const char *pString );

//-----------------------------------------------------------------------------
// Purpose: Initializes a steam ID from a string
// Input  : pchSteamID -		text representation of a Steam ID
//-----------------------------------------------------------------------------
void CSteamID::SetFromString( const char *pchSteamID, EUniverse eDefaultUniverse )
{
	uint nAccountID = 0;
	uint nInstance = 1;
	EUniverse eUniverse = eDefaultUniverse;
	EAccountType eAccountType = k_EAccountTypeIndividual;

	if ( *pchSteamID == '[' )
		pchSteamID++;

	if ( *pchSteamID == 'A' )
	{
		pchSteamID++; // skip the A
		eAccountType = k_EAccountTypeAnonGameServer;
		if ( *pchSteamID == '-' || *pchSteamID == ':' )
			pchSteamID++; // skip the optional - or :

		if ( strchr( pchSteamID, '(' ) )
			V_sscanf( strchr( pchSteamID, '(' ), "(%u)", &nInstance );
		const char *pchColon = strchr( pchSteamID, ':' );
		if ( pchColon && *pchColon != 0 && strchr( pchColon + 1, ':' ) )
		{
			V_sscanf( pchSteamID, "%u:%u:%u", (uint *)&eUniverse, &nAccountID, &nInstance );
		}
		else if ( pchColon )
		{
			V_sscanf( pchSteamID, "%u:%u", (uint *)&eUniverse, &nAccountID );
		}
		else
		{
			V_sscanf( pchSteamID, "%u", &nAccountID );
		}

		if ( nAccountID == 0 )
		{
			// i.e. A:1:0 should be interpreted as A:1:0 (new account for game server)
			CreateBlankAnonLogon( eUniverse );
		}
		else
		{
			InstancedSet( nAccountID, nInstance, eUniverse, eAccountType );
		}
		return;
	}
	else if ( *pchSteamID == 'G' )
	{
		pchSteamID++; // skip the G
		eAccountType = k_EAccountTypeGameServer;
		if ( *pchSteamID == '-' || *pchSteamID == ':' )
			pchSteamID++; // skip the optional - or :
	}
	else if ( *pchSteamID == 'C' )
	{
		pchSteamID++; // skip the C
		eAccountType = k_EAccountTypeContentServer;
		if ( *pchSteamID == '-' || *pchSteamID == ':' )
			pchSteamID++; // skip the optional - or :
	}
	else if ( *pchSteamID == 'g' )
	{
		pchSteamID++; // skip the g
		eAccountType = k_EAccountTypeClan;
		nInstance = 0;
		if ( *pchSteamID == '-' || *pchSteamID == ':' )
			pchSteamID++; // skip the optional - or :
	}
	else if ( *pchSteamID == 'c' )
	{
		pchSteamID++; // skip the c
		eAccountType = k_EAccountTypeChat;
		nInstance = k_EChatInstanceFlagClan;
		if ( *pchSteamID == '-' || *pchSteamID == ':' )
			pchSteamID++; // skip the optional - or :
	}
	else if ( *pchSteamID == 'L' )
	{
		pchSteamID++; // skip the L
		eAccountType = k_EAccountTypeChat;
		nInstance = k_EChatInstanceFlagLobby;
		if ( *pchSteamID == '-' || *pchSteamID == ':' )
			pchSteamID++; // skip the optional - or :
	}
	else if ( *pchSteamID == 'T' )
	{
		pchSteamID++; // skip the T
		eAccountType = k_EAccountTypeChat;
		nInstance = 0; // Anon chat
		if ( *pchSteamID == '-' || *pchSteamID == ':' )
			pchSteamID++; // skip the optional - or :
	}
	else if ( *pchSteamID == 'U' )
	{
		pchSteamID++; // skip the U
		eAccountType = k_EAccountTypeIndividual;
		nInstance = 1;
		if ( *pchSteamID == '-' || *pchSteamID == ':' )
			pchSteamID++; // skip the optional - or :
	}
	else if ( *pchSteamID == 'i' )
	{
		pchSteamID++; // skip the i
		eAccountType = k_EAccountTypeInvalid;
		nInstance = 1;
		if ( *pchSteamID == '-' || *pchSteamID == ':' )
			pchSteamID++; // skip the optional - or :
	}
	else
	{
		// Check for a 64-bit Steam ID
		uint64 unVal64 = V_atoui64( pchSteamID );
		if ( unVal64 > 0xffffffffU )
		{
			SetFromUint64( unVal64 );
			return;
		}
	}

	if ( strchr( pchSteamID, ':' ) )
	{
		if ( *pchSteamID == '[' )
			pchSteamID++; // skip the optional [
		V_sscanf( pchSteamID, "%u:%u", (uint *)&eUniverse, &nAccountID );
		if ( eUniverse == k_EUniverseInvalid )
			eUniverse = eDefaultUniverse;
	}
	else
	{
		V_sscanf( pchSteamID, "%u", &nAccountID );
	}

	InstancedSet( nAccountID, nInstance, eUniverse, eAccountType );
}
