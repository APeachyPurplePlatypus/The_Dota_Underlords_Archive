// Per-instance global registrations of module server.dll: each initializer registers a pair of callbacks with a global
// registry through its registration function (FUN_<rva>); registry objects are .data globals whose contents are
// not recovered. Callbacks are unrecovered .text functions.

struct FUN_00b3a510_Pair { void (*pfnA)(); void (*pfnB)(); };
struct FUN_00b3a510_Registry { char data[1]; };
void FUN_00b3a510(FUN_00b3a510_Registry* pRegistry, FUN_00b3a510_Pair* pPair);

extern FUN_00b3a510_Registry g_unk_01253820;
extern FUN_00b3a510_Registry g_unk_01253838;
extern FUN_00b3a510_Registry g_unk_01253880;
extern FUN_00b3a510_Registry g_unk_01253d40;
extern FUN_00b3a510_Registry g_unk_01276d38;
extern FUN_00b3a510_Registry g_unk_01276dd8;
extern FUN_00b3a510_Registry g_unk_01276e78;
extern FUN_00b3a510_Registry g_unk_01276f18;
extern FUN_00b3a510_Registry g_unk_01276fb8;
extern FUN_00b3a510_Registry g_unk_01277058;
extern FUN_00b3a510_Registry g_unk_012770f8;
extern FUN_00b3a510_Registry g_unk_0127b018;
extern FUN_00b3a510_Registry g_unk_0127b0b8;
extern FUN_00b3a510_Registry g_unk_0127b158;
extern FUN_00b3a510_Registry g_unk_0127b1f8;
extern FUN_00b3a510_Registry g_unk_0127b298;
extern FUN_00b3a510_Registry g_unk_0127b458;
extern FUN_00b3a510_Registry g_unk_0127b4f8;
extern FUN_00b3a510_Registry g_unk_0127b598;
extern FUN_00b3a510_Registry g_unk_0127b638;
void FUN_003ad830();
void FUN_003ad930();
void FUN_003adb40();
void FUN_003adc20();
void FUN_003adcf0();
void FUN_003adde0();
void FUN_003adec0();
void FUN_003c3a70();
void FUN_007562c0();
void FUN_00756520();
void FUN_00756660();
void FUN_00756720();
void FUN_007567b0();
void FUN_00756840();
void FUN_00756900();
void FUN_00756990();
void FUN_00756a20();
void FUN_00b28820();
void FUN_00b288b0();
void FUN_00b288d0();
void FUN_00b3f030();

// src: FUN_000516a0
void FUN_000516a0()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_003ad830;
    FUN_00b3a510(&g_unk_01276d38, &pair);
}

// src: FUN_000516e0
void FUN_000516e0()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_003ad930;
    FUN_00b3a510(&g_unk_01276dd8, &pair);
}

// src: FUN_00051720
void FUN_00051720()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_003adb40;
    FUN_00b3a510(&g_unk_01276e78, &pair);
}

// src: FUN_00051760
void FUN_00051760()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_003adc20;
    FUN_00b3a510(&g_unk_01276f18, &pair);
}

// src: FUN_000517a0
void FUN_000517a0()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_003adcf0;
    FUN_00b3a510(&g_unk_01276fb8, &pair);
}

// src: FUN_000517e0
void FUN_000517e0()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_003adde0;
    FUN_00b3a510(&g_unk_01277058, &pair);
}

// src: FUN_00051820
void FUN_00051820()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_003adec0;
    FUN_00b3a510(&g_unk_012770f8, &pair);
}

// src: FUN_000636d0
void FUN_000636d0()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_007562c0;
    FUN_00b3a510(&g_unk_0127b018, &pair);
}

// src: FUN_00063710
void FUN_00063710()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_00756520;
    FUN_00b3a510(&g_unk_0127b0b8, &pair);
}

// src: FUN_00063750
void FUN_00063750()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_00756660;
    FUN_00b3a510(&g_unk_0127b158, &pair);
}

// src: FUN_00063790
void FUN_00063790()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_00756720;
    FUN_00b3a510(&g_unk_0127b1f8, &pair);
}

// src: FUN_000637d0
void FUN_000637d0()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_007567b0;
    FUN_00b3a510(&g_unk_0127b298, &pair);
}

// src: FUN_00063810
void FUN_00063810()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_00756840;
    FUN_00b3a510(&g_unk_0127b458, &pair);
}

// src: FUN_00063850
void FUN_00063850()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_00756900;
    FUN_00b3a510(&g_unk_0127b4f8, &pair);
}

// src: FUN_00063890
void FUN_00063890()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_00756990;
    FUN_00b3a510(&g_unk_0127b598, &pair);
}

// src: FUN_000638d0
void FUN_000638d0()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_00756a20;
    FUN_00b3a510(&g_unk_0127b638, &pair);
}

// src: FUN_00092820
void FUN_00092820()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_00b28820;
    FUN_00b3a510(&g_unk_01253820, &pair);
}

// src: FUN_00092860
void FUN_00092860()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_00b288b0;
    FUN_00b3a510(&g_unk_01253880, &pair);
}

// src: FUN_000928a0
void FUN_000928a0()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_00b288d0;
    FUN_00b3a510(&g_unk_01253838, &pair);
}

// src: FUN_000931c0
void FUN_000931c0()
{
    FUN_00b3a510_Pair pair;
    pair.pfnB = FUN_003c3a70;
    pair.pfnA = FUN_00b3f030;
    FUN_00b3a510(&g_unk_01253d40, &pair);
}
