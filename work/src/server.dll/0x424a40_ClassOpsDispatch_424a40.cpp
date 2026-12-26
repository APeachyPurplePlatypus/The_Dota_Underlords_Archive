// src: FUN_00424a40 (per-class ops dispatcher, out-of-line constructor; op0 registers the type with the schema registry)
#include <new>

class IMemAlloc
{
public:
	virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
	virtual void* Alloc(size_t nSize) = 0;
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

inline void* __CRTDECL operator new(size_t nSize)
{
	return g_pMemAlloc->Alloc(nSize);
}

class ISchemaRegistry
{
public:
	virtual void* Slot0() = 0;
	virtual void* Slot1() = 0;
	virtual void* Slot2() = 0;
	virtual void* Slot3() = 0;
	virtual void* Slot4() = 0;
	virtual void* Slot5() = 0;
	virtual void* Slot6() = 0;
	virtual void* Slot7() = 0;
	virtual void* Slot8() = 0;
	virtual void* Slot9() = 0;
	virtual void* Slot10() = 0;
	virtual void* Slot11() = 0;
	virtual void* Slot12(const char* psz) = 0;
};

struct SchemaScope_t
{
	char m_pad[0x50];
	ISchemaRegistry* m_pRegistry;
};

class CUnkClass424a40
{
public:
	CUnkClass424a40();
	virtual void* Run();
	virtual ~CUnkClass424a40();
	unsigned long long unk8;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
	unsigned long long unk68;
	unsigned long long unk70;
	unsigned long long unk78;
	unsigned long long unk80;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unka0;
	unsigned long long unka8;
	unsigned long long unkb0;
	unsigned long long unkb8;
	unsigned long long unkc0;
	unsigned long long unkc8;
	unsigned long long unkd0;
	unsigned long long unkd8;
	unsigned long long unke0;
	unsigned long long unke8;
	unsigned long long unkf0;
	unsigned long long unkf8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
	unsigned long long unk118;
	unsigned long long unk120;
	unsigned long long unk128;
	unsigned long long unk130;
	unsigned long long unk138;
	unsigned long long unk140;
	unsigned long long unk148;
	unsigned long long unk150;
	unsigned long long unk158;
	unsigned long long unk160;
	unsigned long long unk168;
	unsigned long long unk170;
	unsigned long long unk178;
	unsigned long long unk180;
	unsigned long long unk188;
	unsigned long long unk190;
	unsigned long long unk198;
	unsigned long long unk1a0;
	unsigned long long unk1a8;
	unsigned long long unk1b0;
	unsigned long long unk1b8;
	unsigned long long unk1c0;
	unsigned long long unk1c8;
	unsigned long long unk1d0;
	unsigned long long unk1d8;
	unsigned long long unk1e0;
	unsigned long long unk1e8;
	unsigned long long unk1f0;
	unsigned long long unk1f8;
	unsigned long long unk200;
	unsigned long long unk208;
	unsigned long long unk210;
	unsigned long long unk218;
	unsigned long long unk220;
	unsigned long long unk228;
	unsigned long long unk230;
	unsigned long long unk238;
	unsigned long long unk240;
	unsigned long long unk248;
	unsigned long long unk250;
	unsigned long long unk258;
	unsigned long long unk260;
	unsigned long long unk268;
	unsigned long long unk270;
	unsigned long long unk278;
	unsigned long long unk280;
	unsigned long long unk288;
	unsigned long long unk290;
	unsigned long long unk298;
	unsigned long long unk2a0;
	unsigned long long unk2a8;
	unsigned long long unk2b0;
	unsigned long long unk2b8;
	unsigned long long unk2c0;
	unsigned long long unk2c8;
	unsigned long long unk2d0;
	unsigned long long unk2d8;
	unsigned long long unk2e0;
	unsigned long long unk2e8;
	unsigned long long unk2f0;
	unsigned long long unk2f8;
	unsigned long long unk300;
	unsigned long long unk308;
	unsigned long long unk310;
	unsigned long long unk318;
	unsigned long long unk320;
	unsigned long long unk328;
	unsigned long long unk330;
	unsigned long long unk338;
	unsigned long long unk340;
	unsigned long long unk348;
	unsigned long long unk350;
	unsigned long long unk358;
	unsigned long long unk360;
	unsigned long long unk368;
	unsigned long long unk370;
	unsigned long long unk378;
	unsigned long long unk380;
	unsigned long long unk388;
	unsigned long long unk390;
	unsigned long long unk398;
	unsigned long long unk3a0;
	unsigned long long unk3a8;
	unsigned long long unk3b0;
	unsigned long long unk3b8;
	unsigned long long unk3c0;
	unsigned long long unk3c8;
	unsigned long long unk3d0;
	unsigned long long unk3d8;
	unsigned long long unk3e0;
	unsigned long long unk3e8;
	unsigned long long unk3f0;
	unsigned long long unk3f8;
	unsigned long long unk400;
	unsigned long long unk408;
	unsigned long long unk410;
	unsigned long long unk418;
	unsigned long long unk420;
	unsigned long long unk428;
	unsigned long long unk430;
	unsigned long long unk438;
	unsigned long long unk440;
	unsigned long long unk448;
	unsigned long long unk450;
	unsigned long long unk458;
	unsigned long long unk460;
	unsigned long long unk468;
	unsigned long long unk470;
	unsigned long long unk478;
	unsigned long long unk480;
	unsigned long long unk488;
	unsigned long long unk490;
	unsigned long long unk498;
	unsigned long long unk4a0;
	unsigned long long unk4a8;
	unsigned long long unk4b0;
	unsigned long long unk4b8;
	unsigned long long unk4c0;
	unsigned long long unk4c8;
	unsigned long long unk4d0;
	unsigned long long unk4d8;
	unsigned long long unk4e0;
	unsigned long long unk4e8;
	unsigned long long unk4f0;
	unsigned long long unk4f8;
	unsigned long long unk500;
	unsigned long long unk508;
	unsigned long long unk510;
	unsigned long long unk518;
	unsigned long long unk520;
	unsigned long long unk528;
	unsigned long long unk530;
	unsigned long long unk538;
	unsigned long long unk540;
	unsigned long long unk548;
	unsigned long long unk550;
	unsigned long long unk558;
	unsigned long long unk560;
	unsigned long long unk568;
	unsigned long long unk570;
	unsigned long long unk578;
	unsigned long long unk580;
	unsigned long long unk588;
	unsigned long long unk590;
	unsigned long long unk598;
	unsigned long long unk5a0;
	unsigned long long unk5a8;
	unsigned long long unk5b0;
	unsigned long long unk5b8;
	unsigned long long unk5c0;
	unsigned long long unk5c8;
	unsigned long long unk5d0;
	unsigned long long unk5d8;
	unsigned long long unk5e0;
	unsigned long long unk5e8;
	unsigned long long unk5f0;
	unsigned long long unk5f8;
	unsigned long long unk600;
	unsigned long long unk608;
	unsigned long long unk610;
	unsigned long long unk618;
	unsigned long long unk620;
	unsigned long long unk628;
	unsigned long long unk630;
	unsigned long long unk638;
	unsigned long long unk640;
	unsigned long long unk648;
	unsigned long long unk650;
	unsigned long long unk658;
	unsigned long long unk660;
	unsigned long long unk668;
	unsigned long long unk670;
	unsigned long long unk678;
	unsigned long long unk680;
	unsigned long long unk688;
	unsigned long long unk690;
	unsigned long long unk698;
	unsigned long long unk6a0;
	unsigned long long unk6a8;
	unsigned long long unk6b0;
	unsigned long long unk6b8;
	unsigned long long unk6c0;
	unsigned long long unk6c8;
	unsigned long long unk6d0;
	unsigned long long unk6d8;
	unsigned long long unk6e0;
	unsigned long long unk6e8;
	unsigned long long unk6f0;
	unsigned long long unk6f8;
	unsigned long long unk700;
	unsigned long long unk708;
	unsigned long long unk710;
	unsigned long long unk718;
	unsigned long long unk720;
	unsigned long long unk728;
	unsigned long long unk730;
	unsigned long long unk738;
	unsigned long long unk740;
	unsigned long long unk748;
	unsigned long long unk750;
	unsigned long long unk758;
	unsigned long long unk760;
	unsigned long long unk768;
	unsigned long long unk770;
	unsigned long long unk778;
	unsigned long long unk780;
	unsigned long long unk788;
	unsigned long long unk790;
	unsigned long long unk798;
};

extern void* g_pTypeDesc;

void* ClassOpsDispatch(int op, void* pObj)
{
	switch (op)
	{
	case 0:
		g_pTypeDesc = static_cast<SchemaScope_t*>(pObj)->m_pRegistry->Slot12("CBaseAnimatingEasings_t");
		return pObj;
	case 2:
		return new CUnkClass424a40;
	case 3:
		delete static_cast<CUnkClass424a40*>(pObj);
		return (void*)1;
	case 4:
		return ::new (pObj) CUnkClass424a40;
	case 5:
		static_cast<CUnkClass424a40*>(pObj)->~CUnkClass424a40();
		return (void*)1;
	case 6:
		return static_cast<CUnkClass424a40*>(pObj)->Run();
	}
	return 0;
}
