// FUN_9e0220 family: gated forwarding thunk
struct CSubsystem { void Run(); void Run2(); };
struct CGlobals { char unk0[0x28]; CSubsystem *m_pSub; };
static_assert(__builtin_offsetof(CGlobals, m_pSub) == 0x28, "layout");
extern int g_nDepth;
extern CGlobals *g_pGlobals;
bool IsServerGate();

void Thunk_9e0220()
{
	int n = g_nDepth + 1;
	if ((IsServerGate() && n > 0) || n > 1)
		return;
	g_pGlobals->m_pSub->Run();
}
