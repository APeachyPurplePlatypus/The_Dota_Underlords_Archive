// Per-instance gated forwarding thunks of server.dll: each forwards to a method of the subsystem held by a global object,
// unless the depth counter it increments is past the gate (n > 1, or n > 0 when the gate function returns true).
// Globals and callees are unrecovered (g_unk_<rva>, FUN_<rva>).

class CSubsystem {
public:
	void FUN_009f4280();
	void FUN_009f7550();
	void FUN_009f7810();
	void FUN_009f7a00();
	void FUN_009f7b60();
	void FUN_009f7e20();
	void FUN_009f7fa0();
	void FUN_009f8260();
	void FUN_009f87d0();
	void FUN_009f8a50();
	void FUN_009f8db0();
	void FUN_009f8f60();
	void FUN_009f9100();
	void FUN_009f9300();
	void FUN_009f9510();
	void FUN_009f9ed0();
	void FUN_009fc2e0();
	void FUN_009fc660();
	void FUN_009fcd40();
	void FUN_009fd2d0();
	void FUN_009fd680();
	void FUN_009fdb60(int nArg);
	void FUN_009fdd70();
	void FUN_009ff880();
	void FUN_00a00320();
};
struct CGlobals { char unk0[0x28]; CSubsystem* m_pSub; };
static_assert(sizeof(CGlobals) == 0x30, "layout");

extern int g_unk_0127eeb8;
extern CGlobals* g_unk_01259f68;
bool FUN_00bfefc0();

// src: FUN_009e0260
void FUN_009e0260()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009f7810();
}

// src: FUN_009e07b0
void FUN_009e07b0()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009f7a00();
}

// src: FUN_009e0a90
void FUN_009e0a90()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009f7b60();
}

// src: FUN_009e0ad0
void FUN_009e0ad0()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009f7e20();
}

// src: FUN_009e0b10
void FUN_009e0b10()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009f7fa0();
}

// src: FUN_009e0b50
void FUN_009e0b50()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009f8260();
}

// src: FUN_009e1000
void FUN_009e1000()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009f87d0();
}

// src: FUN_009e1040
void FUN_009e1040()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009f8a50();
}

// src: FUN_009e10d0
void FUN_009e10d0()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009f8db0();
}

// src: FUN_009e1110
void FUN_009e1110()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009f8f60();
}

// src: FUN_009e1150
void FUN_009e1150()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009f9300();
}

// src: FUN_009e1190
void FUN_009e1190()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009f9100();
}

// src: FUN_009e11d0
void FUN_009e11d0()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009f9510();
}

// src: FUN_009e1350
void FUN_009e1350()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009f9ed0();
}

// src: FUN_009e1390
void FUN_009e1390()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009fc660();
}

// src: FUN_009e13d0
void FUN_009e13d0()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009fc2e0();
}

// src: FUN_009e1410
void FUN_009e1410()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009fcd40();
}

// src: FUN_009e1450
void FUN_009e1450()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009fd2d0();
}

// src: FUN_009e1490
void FUN_009e1490()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009fd680();
}

// src: FUN_009e19f0
void FUN_009e19f0()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009fdd70();
}

// src: FUN_009e1b00
void FUN_009e1b00()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009ff880();
}

// src: FUN_009e1c30
void FUN_009e1c30()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_00a00320();
}

// src: FUN_009e29f0
void FUN_009e29f0()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009f4280();
}

// src: FUN_009e0220
void FUN_009e0220()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009f7550();
}

// src: FUN_009e14d0
void FUN_009e14d0()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009fdb60(1);
}

// src: FUN_009e1510
void FUN_009e1510()
{
	int n = g_unk_0127eeb8 + 1;
	if ((FUN_00bfefc0() && n > 0) || n > 1)
		return;
	g_unk_01259f68->m_pSub->FUN_009fdb60(4);
}
