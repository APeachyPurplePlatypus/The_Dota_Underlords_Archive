// server.dll: per-class operations dispatchers of the CDAC_Ability_* classes. Each instance is the switch over the
// operation code (new, delete, placement new, destructor, run) with the class constructor inlined: the base constructor
// call, the vtable store and the zero-initialised slot lists. Class names and base chains are from RTTI.
// src: FUN_0017ede0 (per-class ops dispatcher shape)
#include <new>
#include <stddef.h>
#include <stdint.h>

class IMemAlloc
{
public:
	virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
	virtual void* Alloc(size_t nSize) = 0;
};

__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;

inline void* __CRTDECL operator new(size_t nSize)
{
	return g_pMemAlloc->Alloc(nSize);
}

// Counted pointer pair, 0x18 bytes.
struct SlotList_t
{
	SlotList_t() : m_nCount(0), m_pFirst(0), m_pLast(0) {}
	int m_nCount;
	void* m_pFirst;
	void* m_pLast;
};

enum ClassOp_t
{
	CLASSOP_NEW = 2,
	CLASSOP_DELETE = 3,
	CLASSOP_PLACEMENT_NEW = 4,
	CLASSOP_DESTRUCT = 5,
	CLASSOP_RUN = 6,
};

// src: RTTI IHandleEntity
class IHandleEntity
{
public:
	virtual void* Unk_00();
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
// src: RTTI CDAC_Ability
class CDAC_Ability : public CBaseEntity
{
public:
	CDAC_Ability();
	virtual ~CDAC_Ability();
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
	uint64_t unk488;
	uint64_t unk490;
	uint64_t unk498;
	uint64_t unk4a0;
	uint64_t unk4a8;
	uint64_t unk4b0;
	uint64_t unk4b8;
	uint64_t unk4c0;
	uint64_t unk4c8;
	uint64_t unk4d0;
	uint64_t unk4d8;
	uint64_t unk4e0;
	uint64_t unk4e8;
	uint64_t unk4f0;
	uint64_t unk4f8;
	uint64_t unk500;
	uint64_t unk508;
	uint64_t unk510;
	uint64_t unk518;
	uint64_t unk520;
	uint64_t unk528;
	uint64_t unk530;
};
static_assert(sizeof(CDAC_Ability) == 0x538, "CDAC_Ability size");

// src: RTTI CDAC_Ability_Underlord
class CDAC_Ability_Underlord : public CDAC_Ability
{
public:
	CDAC_Ability_Underlord() {}
	virtual ~CDAC_Ability_Underlord();
};

// src: RTTI CDAC_Ability_Batrider_StickyNapalm
class CDAC_Ability_Batrider_StickyNapalm : public CDAC_Ability
{
public:
	CDAC_Ability_Batrider_StickyNapalm() {}
	virtual ~CDAC_Ability_Batrider_StickyNapalm();
	SlotList_t unk538;
	SlotList_t unk550;
	SlotList_t unk568;
	SlotList_t unk580;
	SlotList_t unk598;
	SlotList_t unk5b0;
	SlotList_t unk5c8;
};
static_assert(sizeof(CDAC_Ability_Batrider_StickyNapalm) == 1504, "CDAC_Ability_Batrider_StickyNapalm size");

// src: FUN_0017fe80, RTTI CDAC_Ability_Batrider_StickyNapalm
void* ClassOpsDispatch(int op, CDAC_Ability_Batrider_StickyNapalm* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Batrider_StickyNapalm;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Batrider_StickyNapalm;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Batrider_StickyNapalm();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_00();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Slark_DarkPact
class CDAC_Ability_Slark_DarkPact : public CDAC_Ability
{
public:
	CDAC_Ability_Slark_DarkPact() {}
	virtual ~CDAC_Ability_Slark_DarkPact();
	SlotList_t unk538;
	SlotList_t unk550;
	SlotList_t unk568;
	SlotList_t unk580;
	SlotList_t unk598;
	SlotList_t unk5b0;
};
static_assert(sizeof(CDAC_Ability_Slark_DarkPact) == 1480, "CDAC_Ability_Slark_DarkPact size");

// src: FUN_00181860, RTTI CDAC_Ability_Slark_DarkPact
void* ClassOpsDispatch(int op, CDAC_Ability_Slark_DarkPact* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Slark_DarkPact;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Slark_DarkPact;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Slark_DarkPact();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_00();
	}
	return 0;
}

// src: RTTI CDAC_Ogre_Magi_Bloodlust
class CDAC_Ogre_Magi_Bloodlust : public CDAC_Ability
{
public:
	CDAC_Ogre_Magi_Bloodlust() {}
	virtual ~CDAC_Ogre_Magi_Bloodlust();
	SlotList_t unk538;
	SlotList_t unk550;
	SlotList_t unk568;
	SlotList_t unk580;
	SlotList_t unk598;
	SlotList_t unk5b0;
};
static_assert(sizeof(CDAC_Ogre_Magi_Bloodlust) == 1480, "CDAC_Ogre_Magi_Bloodlust size");

// src: FUN_001848f0, RTTI CDAC_Ogre_Magi_Bloodlust
void* ClassOpsDispatch(int op, CDAC_Ogre_Magi_Bloodlust* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ogre_Magi_Bloodlust;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ogre_Magi_Bloodlust;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ogre_Magi_Bloodlust();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_00();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Medusa_StoneGaze
class CDAC_Ability_Medusa_StoneGaze : public CDAC_Ability
{
public:
	CDAC_Ability_Medusa_StoneGaze() {}
	virtual ~CDAC_Ability_Medusa_StoneGaze();
	SlotList_t unk538;
	SlotList_t unk550;
	SlotList_t unk568;
	SlotList_t unk580;
	SlotList_t unk598;
	SlotList_t unk5b0;
	SlotList_t unk5c8;
};
static_assert(sizeof(CDAC_Ability_Medusa_StoneGaze) == 1504, "CDAC_Ability_Medusa_StoneGaze size");

// src: FUN_001851f0, RTTI CDAC_Ability_Medusa_StoneGaze
void* ClassOpsDispatch(int op, CDAC_Ability_Medusa_StoneGaze* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Medusa_StoneGaze;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Medusa_StoneGaze;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Medusa_StoneGaze();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_00();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Treant_LeechSeed
class CDAC_Ability_Treant_LeechSeed : public CDAC_Ability
{
public:
	CDAC_Ability_Treant_LeechSeed() {}
	virtual ~CDAC_Ability_Treant_LeechSeed();
	SlotList_t unk538;
	SlotList_t unk550;
	SlotList_t unk568;
	SlotList_t unk580;
	SlotList_t unk598;
	SlotList_t unk5b0;
	SlotList_t unk5c8;
};
static_assert(sizeof(CDAC_Ability_Treant_LeechSeed) == 1504, "CDAC_Ability_Treant_LeechSeed size");

// src: FUN_00185340, RTTI CDAC_Ability_Treant_LeechSeed
void* ClassOpsDispatch(int op, CDAC_Ability_Treant_LeechSeed* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Treant_LeechSeed;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Treant_LeechSeed;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Treant_LeechSeed();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_00();
	}
	return 0;
}

// src: RTTI CDAC_Lycan_WolfSpawnAndShift
class CDAC_Lycan_WolfSpawnAndShift : public CDAC_Ability
{
public:
	CDAC_Lycan_WolfSpawnAndShift() {}
	virtual ~CDAC_Lycan_WolfSpawnAndShift();
	SlotList_t unk538;
	SlotList_t unk550;
	SlotList_t unk568;
	SlotList_t unk580;
	SlotList_t unk598;
	SlotList_t unk5b0;
};
static_assert(sizeof(CDAC_Lycan_WolfSpawnAndShift) == 1480, "CDAC_Lycan_WolfSpawnAndShift size");

// src: FUN_00186270, RTTI CDAC_Lycan_WolfSpawnAndShift
void* ClassOpsDispatch(int op, CDAC_Lycan_WolfSpawnAndShift* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Lycan_WolfSpawnAndShift;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Lycan_WolfSpawnAndShift;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Lycan_WolfSpawnAndShift();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_00();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Beastmaster_WildAxes
class CDAC_Ability_Beastmaster_WildAxes : public CDAC_Ability
{
public:
	CDAC_Ability_Beastmaster_WildAxes() {}
	virtual ~CDAC_Ability_Beastmaster_WildAxes();
	SlotList_t unk538;
	SlotList_t unk550;
	SlotList_t unk568;
	SlotList_t unk580;
	SlotList_t unk598;
	SlotList_t unk5b0;
};
static_assert(sizeof(CDAC_Ability_Beastmaster_WildAxes) == 1480, "CDAC_Ability_Beastmaster_WildAxes size");

// src: FUN_00187220, RTTI CDAC_Ability_Beastmaster_WildAxes
void* ClassOpsDispatch(int op, CDAC_Ability_Beastmaster_WildAxes* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Beastmaster_WildAxes;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Beastmaster_WildAxes;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Beastmaster_WildAxes();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_00();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Broodmother_Spawn_Spiderlings
class CDAC_Ability_Broodmother_Spawn_Spiderlings : public CDAC_Ability
{
public:
	CDAC_Ability_Broodmother_Spawn_Spiderlings() {}
	virtual ~CDAC_Ability_Broodmother_Spawn_Spiderlings();
	SlotList_t unk538;
	SlotList_t unk550;
	SlotList_t unk568;
	SlotList_t unk580;
	SlotList_t unk598;
	SlotList_t unk5b0;
};
static_assert(sizeof(CDAC_Ability_Broodmother_Spawn_Spiderlings) == 1480, "CDAC_Ability_Broodmother_Spawn_Spiderlings size");

// src: FUN_00188d90, RTTI CDAC_Ability_Broodmother_Spawn_Spiderlings
void* ClassOpsDispatch(int op, CDAC_Ability_Broodmother_Spawn_Spiderlings* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Broodmother_Spawn_Spiderlings;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Broodmother_Spawn_Spiderlings;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Broodmother_Spawn_Spiderlings();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_00();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Shadow_Demon_Demonic_Purge
class CDAC_Ability_Shadow_Demon_Demonic_Purge : public CDAC_Ability
{
public:
	CDAC_Ability_Shadow_Demon_Demonic_Purge() {}
	virtual ~CDAC_Ability_Shadow_Demon_Demonic_Purge();
	SlotList_t unk538;
	SlotList_t unk550;
	SlotList_t unk568;
	SlotList_t unk580;
	SlotList_t unk598;
	SlotList_t unk5b0;
};
static_assert(sizeof(CDAC_Ability_Shadow_Demon_Demonic_Purge) == 1480, "CDAC_Ability_Shadow_Demon_Demonic_Purge size");

// src: FUN_00189ac0, RTTI CDAC_Ability_Shadow_Demon_Demonic_Purge
void* ClassOpsDispatch(int op, CDAC_Ability_Shadow_Demon_Demonic_Purge* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Shadow_Demon_Demonic_Purge;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Shadow_Demon_Demonic_Purge;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Shadow_Demon_Demonic_Purge();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_00();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Dazzle_ShadowWave
class CDAC_Ability_Dazzle_ShadowWave : public CDAC_Ability
{
public:
	CDAC_Ability_Dazzle_ShadowWave() {}
	virtual ~CDAC_Ability_Dazzle_ShadowWave();
	uint64_t unk538;
	uint64_t unk540;
	SlotList_t unk548;
	SlotList_t unk560;
	SlotList_t unk578;
	SlotList_t unk590;
	SlotList_t unk5a8;
};
static_assert(sizeof(CDAC_Ability_Dazzle_ShadowWave) == 1472, "CDAC_Ability_Dazzle_ShadowWave size");

// src: FUN_00189d10, RTTI CDAC_Ability_Dazzle_ShadowWave
void* ClassOpsDispatch(int op, CDAC_Ability_Dazzle_ShadowWave* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Dazzle_ShadowWave;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Dazzle_ShadowWave;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Dazzle_ShadowWave();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_00();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Luna_Eclipse
class CDAC_Ability_Luna_Eclipse : public CDAC_Ability
{
public:
	CDAC_Ability_Luna_Eclipse() {}
	virtual ~CDAC_Ability_Luna_Eclipse();
	SlotList_t unk538;
	SlotList_t unk550;
	SlotList_t unk568;
	SlotList_t unk580;
	SlotList_t unk598;
	SlotList_t unk5b0;
};
static_assert(sizeof(CDAC_Ability_Luna_Eclipse) == 1480, "CDAC_Ability_Luna_Eclipse size");

// src: FUN_0018c360, RTTI CDAC_Ability_Luna_Eclipse
void* ClassOpsDispatch(int op, CDAC_Ability_Luna_Eclipse* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Luna_Eclipse;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Luna_Eclipse;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Luna_Eclipse();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_00();
	}
	return 0;
}

// src: RTTI CDAC_Ability_VengefulSpirit_WaveOfTerror
class CDAC_Ability_VengefulSpirit_WaveOfTerror : public CDAC_Ability
{
public:
	CDAC_Ability_VengefulSpirit_WaveOfTerror() {}
	virtual ~CDAC_Ability_VengefulSpirit_WaveOfTerror();
	SlotList_t unk538;
	SlotList_t unk550;
	SlotList_t unk568;
	SlotList_t unk580;
	SlotList_t unk598;
	SlotList_t unk5b0;
};
static_assert(sizeof(CDAC_Ability_VengefulSpirit_WaveOfTerror) == 1480, "CDAC_Ability_VengefulSpirit_WaveOfTerror size");

// src: FUN_003149d0, RTTI CDAC_Ability_VengefulSpirit_WaveOfTerror
void* ClassOpsDispatch(int op, CDAC_Ability_VengefulSpirit_WaveOfTerror* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_VengefulSpirit_WaveOfTerror;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_VengefulSpirit_WaveOfTerror;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_VengefulSpirit_WaveOfTerror();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_00();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Lich_FrostShield
class CDAC_Ability_Lich_FrostShield : public CDAC_Ability
{
public:
	CDAC_Ability_Lich_FrostShield() {}
	virtual ~CDAC_Ability_Lich_FrostShield();
	SlotList_t unk538;
	SlotList_t unk550;
	SlotList_t unk568;
	SlotList_t unk580;
	SlotList_t unk598;
	SlotList_t unk5b0;
	SlotList_t unk5c8;
};
static_assert(sizeof(CDAC_Ability_Lich_FrostShield) == 1504, "CDAC_Ability_Lich_FrostShield size");

// src: FUN_00316520, RTTI CDAC_Ability_Lich_FrostShield
void* ClassOpsDispatch(int op, CDAC_Ability_Lich_FrostShield* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Lich_FrostShield;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Lich_FrostShield;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Lich_FrostShield();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_00();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Pangolier_ShieldCrash
class CDAC_Ability_Pangolier_ShieldCrash : public CDAC_Ability
{
public:
	CDAC_Ability_Pangolier_ShieldCrash() {}
	virtual ~CDAC_Ability_Pangolier_ShieldCrash();
	SlotList_t unk538;
	SlotList_t unk550;
	SlotList_t unk568;
	SlotList_t unk580;
	SlotList_t unk598;
	SlotList_t unk5b0;
};
static_assert(sizeof(CDAC_Ability_Pangolier_ShieldCrash) == 1480, "CDAC_Ability_Pangolier_ShieldCrash size");

// src: FUN_00316670, RTTI CDAC_Ability_Pangolier_ShieldCrash
void* ClassOpsDispatch(int op, CDAC_Ability_Pangolier_ShieldCrash* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Pangolier_ShieldCrash;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Pangolier_ShieldCrash;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Pangolier_ShieldCrash();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_00();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Anessix_MartyrsBoon
class CDAC_Ability_Anessix_MartyrsBoon : public CDAC_Ability_Underlord
{
public:
	CDAC_Ability_Anessix_MartyrsBoon() {}
	virtual ~CDAC_Ability_Anessix_MartyrsBoon();
	SlotList_t unk538;
	SlotList_t unk550;
	SlotList_t unk568;
	SlotList_t unk580;
	SlotList_t unk598;
	SlotList_t unk5b0;
};
static_assert(sizeof(CDAC_Ability_Anessix_MartyrsBoon) == 1480, "CDAC_Ability_Anessix_MartyrsBoon size");

// src: FUN_003627a0, RTTI CDAC_Ability_Anessix_MartyrsBoon
void* ClassOpsDispatch(int op, CDAC_Ability_Anessix_MartyrsBoon* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Anessix_MartyrsBoon;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Anessix_MartyrsBoon;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Anessix_MartyrsBoon();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_00();
	}
	return 0;
}
