// src: guess - client.dll 0x6443a0 fills this message and writes reconnect.dat.
// The initializer uses InitDefaultsCClientReconnectInfoImpl (0x368690),
// which constructs the default instance at 0x1135308.
#include "dac_gamemessages.pb.cc"

CClientReconnectInfo g_ClientReconnectInfo;
