#pragma once
// Addresses and identities of the Steam networking sockets, and the part of ISteamNetworkingSockets that the game calls.
// src: Steamworks public SDK steam/steamnetworkingtypes.h, steam/isteamnetworkingsockets.h; layouts checked against
//      CDACNetwork_Client::ConnectToServer (client.dll:0x6c0b30: the mapped IPv4 address, type 16 with the 8 bytes of a Steam id)
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "steamclientpublic.h"

typedef uint32_t HSteamNetConnection;
typedef uint32_t HSteamListenSocket;
typedef uint32_t HSteamNetPollGroup;
struct SteamNetworkingConfigValue_t;

#pragma pack( push, 1 )
struct SteamNetworkingIPAddr
{
	void Clear() { memset( this, 0, sizeof( *this ) ); }
	void SetIPv4( uint32_t nIP, uint16_t nPort )
	{
		m_ipv4.m_8zeros = 0;
		m_ipv4.m_0000 = 0;
		m_ipv4.m_ffff = 0xffff;
		m_ipv4.m_ip[0] = uint8_t( nIP >> 24 );
		m_ipv4.m_ip[1] = uint8_t( nIP >> 16 );
		m_ipv4.m_ip[2] = uint8_t( nIP >> 8 );
		m_ipv4.m_ip[3] = uint8_t( nIP );
		m_port = nPort;
	}

	struct IPv4MappedAddress
	{
		uint64_t m_8zeros;
		uint16_t m_0000;
		uint16_t m_ffff;
		uint8_t m_ip[4];
	};
	union
	{
		uint8_t m_ipv6[16];
		IPv4MappedAddress m_ipv4;
	};
	uint16_t m_port;
};
#pragma pack( pop )
static_assert( sizeof( SteamNetworkingIPAddr ) == 0x12, "SteamNetworkingIPAddr size" );

enum ESteamNetworkingIdentityType
{
	k_ESteamNetworkingIdentityType_Invalid = 0,
	k_ESteamNetworkingIdentityType_SteamID = 16,
};

struct SteamNetworkingIdentity
{
	ESteamNetworkingIdentityType m_eType;

	CSteamID GetSteamID() const { return CSteamID( m_eType == k_ESteamNetworkingIdentityType_SteamID ? m_steamID64 : 0 ); }
	void SetSteamID( CSteamID steamID ) { SetSteamID64( steamID.ConvertToUint64() ); }
	void SetSteamID64( uint64_t steamID )
	{
		m_eType = k_ESteamNetworkingIdentityType_SteamID;
		m_cbSize = sizeof( m_steamID64 );
		m_steamID64 = steamID;
	}

	int m_cbSize;
	union
	{
		uint64_t m_steamID64;
		char m_szUnknownRawString[128];
	};
};
static_assert( sizeof( SteamNetworkingIdentity ) == 0x88, "SteamNetworkingIdentity size" );

const int k_nSteamNetworkingSend_Reliable = 8; // src: Steamworks public SDK steam/steamnetworkingtypes.h

// src: Steamworks SDK steamnetworkingtypes.h, prefix through m_pfnRelease (server.dll:0x39e820).
struct SteamNetworkingMessage_t
{
	void *m_pData;
	int m_cbSize;
	HSteamNetConnection m_conn;
	SteamNetworkingIdentity m_identityPeer;
	int64_t m_nConnUserData;
	int64_t m_usecTimeReceived;
	int64_t m_nMessageNumber;
	void (*m_pfnFreeData)( SteamNetworkingMessage_t * );
	void (*m_pfnRelease)( SteamNetworkingMessage_t * );

	void Release() { m_pfnRelease( this ); }
};
static_assert( offsetof( SteamNetworkingMessage_t, m_pfnRelease ) == 0xb8, "Steam message release callback" );

enum ESteamNetworkingConfigValue { k_ESteamNetworkingConfig_SendBufferSize = 9 };
enum ESteamNetworkingConfigScope { k_ESteamNetworkingConfig_Global = 1 };
enum ESteamNetworkingConfigDataType { k_ESteamNetworkingConfig_Int32 = 1 };

// src: Steamworks SDK isteamnetworkingutils.h, server.dll:0x39e846.
class ISteamNetworkingUtils
{
public:
	virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
	virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
	virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
	virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
	virtual bool SetConfigValue( ESteamNetworkingConfigValue value, ESteamNetworkingConfigScope scope,
								 intptr_t scopeObject, ESteamNetworkingConfigDataType type, const void *data ) = 0;
};

class ISteamNetworkingSockets
{
public:
	virtual HSteamListenSocket CreateListenSocketIP( const SteamNetworkingIPAddr &localAddress, int nOptions, const SteamNetworkingConfigValue_t *pOptions ) = 0;
	virtual HSteamNetConnection ConnectByIPAddress( const SteamNetworkingIPAddr &address, int nOptions, const SteamNetworkingConfigValue_t *pOptions ) = 0; // slot 1
	virtual void Slot2() = 0; virtual void Slot3() = 0; virtual void Slot4() = 0;
	virtual bool CloseConnection( HSteamNetConnection hPeer, int nReason, const char *pszDebug, bool bEnableLinger ) = 0; // slot 5 (client.dll:0x6c0950)
	virtual void Slot6() = 0; virtual void Slot7() = 0; virtual void Slot8() = 0; virtual void Slot9() = 0;
	virtual void Slot10() = 0;
	virtual int SendMessageToConnection( HSteamNetConnection hConn, const void *pData, uint32_t cbData, int nSendFlags, int64_t *pOutMessageNumber ) = 0; // slot 11 (+0x58, client.dll:0x6be1e0); returns EResult
	virtual void Slot12() = 0; virtual void Slot13() = 0;
	virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
	virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot20() = 0; virtual void Slot21() = 0;
	virtual void Slot22() = 0; virtual void Slot23() = 0;
	virtual HSteamNetPollGroup CreatePollGroup() = 0; // slot 24 (+0xc0, server.dll:0x1a6170; Steamworks public SDK)
	virtual void Slot25() = 0;
	virtual void Slot26() = 0;
	virtual int ReceiveMessagesOnPollGroup( HSteamNetPollGroup group, SteamNetworkingMessage_t **messages, int maxMessages ) = 0;
	virtual void Slot28() = 0; virtual void Slot29() = 0;
	virtual HSteamNetConnection ConnectToHostedDedicatedServer( const SteamNetworkingIdentity &identityTarget, int nVirtualPort, int nOptions,
	                                                            const SteamNetworkingConfigValue_t *pOptions ) = 0; // slot 30 (+0xf0)
};
