// sweep: scalar deleting dtor of a socket class holding one proto member at +8, total size N
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
class IItemSocket { public: virtual ~IItemSocket() {} };
template <int N> class CProtoMember { public: virtual ~CProtoMember(); char m_Data[N - 8]; };
template <int N> class CSocketT : public IItemSocket { public: CProtoMember<N> m_Proto; };
CSocketT<16> g_16;
CSocketT<24> g_24;
CSocketT<32> g_32;
CSocketT<40> g_40;
CSocketT<48> g_48;
CSocketT<56> g_56;
CSocketT<64> g_64;
CSocketT<72> g_72;
CSocketT<80> g_80;
CSocketT<88> g_88;
CSocketT<96> g_96;
CSocketT<104> g_104;
CSocketT<112> g_112;
CSocketT<120> g_120;
CSocketT<128> g_128;
CSocketT<136> g_136;
CSocketT<144> g_144;
CSocketT<152> g_152;
CSocketT<160> g_160;
CSocketT<168> g_168;
CSocketT<176> g_176;
CSocketT<184> g_184;
CSocketT<192> g_192;
CSocketT<200> g_200;
CSocketT<208> g_208;
CSocketT<216> g_216;
CSocketT<224> g_224;
CSocketT<232> g_232;
CSocketT<240> g_240;
CSocketT<248> g_248;
