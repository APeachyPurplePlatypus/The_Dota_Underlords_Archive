// server.dll: scalar deleting destructors of entity classes that own lean buffer members (pointer, count, flags: the
// memory is freed through g_pMemAlloc when the owned flag is set). Class names and base chains are from RTTI; members
// are at the offsets the shipped destructors tear down, bytes in between are typed unk<offset> members.
// guess: CUtlLeanBuf layout (pointer, element count, flags word) and which ancestor owns each buffer member
#include <stdint.h>
#include <stddef.h>

class IMemAlloc
{
public:
	virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
	virtual void* Alloc(size_t nSize) = 0;
	virtual void* Realloc_Debug(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0;
	virtual void* Realloc(void* pMem, size_t nSize) = 0;
	virtual void Free_Debug(void* pMem, const char* pFileName, int nLine) = 0;
	virtual void Free(void* pMem) = 0;
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;
void operator delete(void*, size_t);

struct CUtlLeanBuf
{
	void* m_pMemory;
	uint16_t m_nCount;
	uint16_t m_nFlags;
	uint32_t m_nReserved;
	~CUtlLeanBuf()
	{
		if (m_nFlags & 1)
		{
			g_pMemAlloc->Free(m_pMemory);
			m_nFlags &= 0xfffe;
		}
		m_pMemory = 0;
		m_nCount = 0;
	}
};

// src: RTTI IHandleEntity
class IHandleEntity
{
public:
	virtual ~IHandleEntity();
};

// src: RTTI CEntityInstance
class CEntityInstance : public IHandleEntity
{
public:
	virtual ~CEntityInstance();
};

// src: RTTI CGameEntity
class CGameEntity : public CEntityInstance
{
public:
	virtual ~CGameEntity();
};

// src: RTTI CBaseEntity
class CBaseEntity : public CGameEntity
{
public:
	virtual ~CBaseEntity();
};

// src: RTTI CInfoWorldLayer
class CInfoWorldLayer : public CBaseEntity
{
public:
	CInfoWorldLayer();
	virtual ~CInfoWorldLayer() {}
	uint64_t unk8;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
	uint64_t unk50;
	uint64_t unk58;
	uint64_t unk60;
	uint64_t unk68;
	uint64_t unk70;
	uint64_t unk78;
	uint64_t unk80;
	uint64_t unk88;
	uint64_t unk90;
	uint64_t unk98;
	uint64_t unka0;
	uint64_t unka8;
	uint64_t unkb0;
	uint64_t unkb8;
	uint64_t unkc0;
	uint64_t unkc8;
	uint64_t unkd0;
	uint64_t unkd8;
	uint64_t unke0;
	uint64_t unke8;
	uint64_t unkf0;
	uint64_t unkf8;
	uint64_t unk100;
	uint64_t unk108;
	uint64_t unk110;
	uint64_t unk118;
	uint64_t unk120;
	uint64_t unk128;
	uint64_t unk130;
	uint64_t unk138;
	uint64_t unk140;
	uint64_t unk148;
	uint64_t unk150;
	uint64_t unk158;
	uint64_t unk160;
	uint64_t unk168;
	uint64_t unk170;
	uint64_t unk178;
	uint64_t unk180;
	uint64_t unk188;
	uint64_t unk190;
	uint64_t unk198;
	uint64_t unk1a0;
	uint64_t unk1a8;
	uint64_t unk1b0;
	uint64_t unk1b8;
	uint64_t unk1c0;
	uint64_t unk1c8;
	uint64_t unk1d0;
	uint64_t unk1d8;
	uint64_t unk1e0;
	uint64_t unk1e8;
	uint64_t unk1f0;
	uint64_t unk1f8;
	uint64_t unk200;
	uint64_t unk208;
	uint64_t unk210;
	uint64_t unk218;
	uint64_t unk220;
	uint64_t unk228;
	uint64_t unk230;
	uint64_t unk238;
	uint64_t unk240;
	uint64_t unk248;
	uint64_t unk250;
	uint64_t unk258;
	uint64_t unk260;
	uint64_t unk268;
	uint64_t unk270;
	uint64_t unk278;
	uint64_t unk280;
	uint64_t unk288;
	uint64_t unk290;
	uint64_t unk298;
	uint64_t unk2a0;
	uint64_t unk2a8;
	uint64_t unk2b0;
	uint64_t unk2b8;
	uint64_t unk2c0;
	uint64_t unk2c8;
	uint64_t unk2d0;
	uint64_t unk2d8;
	uint64_t unk2e0;
	uint64_t unk2e8;
	uint64_t unk2f0;
	uint64_t unk2f8;
	uint64_t unk300;
	uint64_t unk308;
	uint64_t unk310;
	uint64_t unk318;
	uint64_t unk320;
	uint64_t unk328;
	uint64_t unk330;
	uint64_t unk338;
	uint64_t unk340;
	uint64_t unk348;
	uint64_t unk350;
	uint64_t unk358;
	uint64_t unk360;
	uint64_t unk368;
	uint64_t unk370;
	uint64_t unk378;
	uint64_t unk380;
	uint64_t unk388;
	uint64_t unk390;
	uint64_t unk398;
	uint64_t unk3a0;
	uint64_t unk3a8;
	uint64_t unk3b0;
	uint64_t unk3b8;
	uint64_t unk3c0;
	uint64_t unk3c8;
	uint64_t unk3d0;
	uint64_t unk3d8;
	uint64_t unk3e0;
	uint64_t unk3e8;
	uint64_t unk3f0;
	uint64_t unk3f8;
	uint64_t unk400;
	uint64_t unk408;
	uint64_t unk410;
	uint64_t unk418;
	uint64_t unk420;
	uint64_t unk428;
	uint64_t unk430;
	uint64_t unk438;
	uint64_t unk440;
	uint64_t unk448;
	uint64_t unk450;
	CUtlLeanBuf unk458;
	uint64_t unk468;
	uint64_t unk470;
	uint64_t unk478;
};
static_assert(sizeof(CInfoWorldLayer) == 0x480, "CInfoWorldLayer size");
static_assert(offsetof(CInfoWorldLayer, unk458) == 0x458, "CInfoWorldLayer::unk458");
CInfoWorldLayer::CInfoWorldLayer() {}

// src: RTTI CServerOnlyEntity
class CServerOnlyEntity : public CBaseEntity
{
public:
	virtual ~CServerOnlyEntity();
};

// src: RTTI CLogicalEntity
class CLogicalEntity : public CServerOnlyEntity
{
public:
	virtual ~CLogicalEntity();
};

// src: RTTI CPhysConstraint
class CPhysConstraint : public CLogicalEntity
{
public:
	CPhysConstraint();
	virtual ~CPhysConstraint() {}
	uint64_t unk8;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
	uint64_t unk50;
	uint64_t unk58;
	uint64_t unk60;
	uint64_t unk68;
	uint64_t unk70;
	uint64_t unk78;
	uint64_t unk80;
	uint64_t unk88;
	uint64_t unk90;
	uint64_t unk98;
	uint64_t unka0;
	uint64_t unka8;
	uint64_t unkb0;
	uint64_t unkb8;
	uint64_t unkc0;
	uint64_t unkc8;
	uint64_t unkd0;
	uint64_t unkd8;
	uint64_t unke0;
	uint64_t unke8;
	uint64_t unkf0;
	uint64_t unkf8;
	uint64_t unk100;
	uint64_t unk108;
	uint64_t unk110;
	uint64_t unk118;
	uint64_t unk120;
	uint64_t unk128;
	uint64_t unk130;
	uint64_t unk138;
	uint64_t unk140;
	uint64_t unk148;
	uint64_t unk150;
	uint64_t unk158;
	uint64_t unk160;
	uint64_t unk168;
	uint64_t unk170;
	uint64_t unk178;
	uint64_t unk180;
	uint64_t unk188;
	uint64_t unk190;
	uint64_t unk198;
	uint64_t unk1a0;
	uint64_t unk1a8;
	uint64_t unk1b0;
	uint64_t unk1b8;
	uint64_t unk1c0;
	uint64_t unk1c8;
	uint64_t unk1d0;
	uint64_t unk1d8;
	uint64_t unk1e0;
	uint64_t unk1e8;
	uint64_t unk1f0;
	uint64_t unk1f8;
	uint64_t unk200;
	uint64_t unk208;
	uint64_t unk210;
	uint64_t unk218;
	uint64_t unk220;
	uint64_t unk228;
	uint64_t unk230;
	uint64_t unk238;
	uint64_t unk240;
	uint64_t unk248;
	uint64_t unk250;
	uint64_t unk258;
	uint64_t unk260;
	uint64_t unk268;
	uint64_t unk270;
	uint64_t unk278;
	uint64_t unk280;
	uint64_t unk288;
	uint64_t unk290;
	uint64_t unk298;
	uint64_t unk2a0;
	uint64_t unk2a8;
	uint64_t unk2b0;
	uint64_t unk2b8;
	uint64_t unk2c0;
	uint64_t unk2c8;
	uint64_t unk2d0;
	uint64_t unk2d8;
	uint64_t unk2e0;
	uint64_t unk2e8;
	uint64_t unk2f0;
	uint64_t unk2f8;
	uint64_t unk300;
	uint64_t unk308;
	uint64_t unk310;
	uint64_t unk318;
	uint64_t unk320;
	uint64_t unk328;
	uint64_t unk330;
	uint64_t unk338;
	uint64_t unk340;
	uint64_t unk348;
	uint64_t unk350;
	uint64_t unk358;
	uint64_t unk360;
	uint64_t unk368;
	uint64_t unk370;
	uint64_t unk378;
	uint64_t unk380;
	uint64_t unk388;
	uint64_t unk390;
	uint64_t unk398;
	uint64_t unk3a0;
	uint64_t unk3a8;
	uint64_t unk3b0;
	uint64_t unk3b8;
	uint64_t unk3c0;
	uint64_t unk3c8;
	uint64_t unk3d0;
	uint64_t unk3d8;
	uint64_t unk3e0;
	uint64_t unk3e8;
	uint64_t unk3f0;
	uint64_t unk3f8;
	uint64_t unk400;
	uint64_t unk408;
	uint64_t unk410;
	uint64_t unk418;
	uint64_t unk420;
	uint64_t unk428;
	uint64_t unk430;
	uint64_t unk438;
	uint64_t unk440;
	uint64_t unk448;
	uint64_t unk450;
	uint64_t unk458;
	uint64_t unk460;
	uint64_t unk468;
	uint64_t unk470;
	uint64_t unk478;
	uint64_t unk480;
	CUtlLeanBuf unk488;
};
static_assert(sizeof(CPhysConstraint) == 0x498, "CPhysConstraint size");
static_assert(offsetof(CPhysConstraint, unk488) == 0x488, "CPhysConstraint::unk488");
CPhysConstraint::CPhysConstraint() {}

// src: RTTI CPhysFixed
class CPhysFixed : public CPhysConstraint
{
public:
	CPhysFixed();
	virtual ~CPhysFixed() {}
	uint64_t unk498;
	uint64_t unk4a0;
	uint64_t unk4a8;
};
static_assert(sizeof(CPhysFixed) == 0x4b0, "CPhysFixed size");
CPhysFixed::CPhysFixed() {}

// src: RTTI CPhysBallSocket
class CPhysBallSocket : public CPhysConstraint
{
public:
	CPhysBallSocket();
	virtual ~CPhysBallSocket() {}
	uint64_t unk498;
};
static_assert(sizeof(CPhysBallSocket) == 0x4a0, "CPhysBallSocket size");
CPhysBallSocket::CPhysBallSocket() {}

// src: RTTI CPhysLength
class CPhysLength : public CPhysConstraint
{
public:
	CPhysLength();
	virtual ~CPhysLength() {}
	uint64_t unk498;
	uint64_t unk4a0;
	uint64_t unk4a8;
	uint64_t unk4b0;
	uint64_t unk4b8;
	uint64_t unk4c0;
};
static_assert(sizeof(CPhysLength) == 0x4c8, "CPhysLength size");
CPhysLength::CPhysLength() {}

// src: RTTI CRagdollConstraint
class CRagdollConstraint : public CPhysConstraint
{
public:
	CRagdollConstraint();
	virtual ~CRagdollConstraint() {}
	uint64_t unk498;
	uint64_t unk4a0;
	uint64_t unk4a8;
	uint64_t unk4b0;
	uint64_t unk4b8;
};
static_assert(sizeof(CRagdollConstraint) == 0x4c0, "CRagdollConstraint size");
CRagdollConstraint::CRagdollConstraint() {}

