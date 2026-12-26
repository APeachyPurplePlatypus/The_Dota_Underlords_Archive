// Per-instance global registrations of module client.dll: each initializer registers a pair of callbacks with a global
// registry through its registration function (FUN_<rva>); registry objects are .data globals whose contents are
// not recovered. Callbacks are unrecovered .text functions.

struct FUN_00a69880_Pair { void (*pfnA)(); void (*pfnB)(); };
struct FUN_00a69880_Registry { char data[1]; };
void FUN_00a69880(FUN_00a69880_Registry* pRegistry, FUN_00a69880_Pair* pPair);

extern FUN_00a69880_Registry g_unk_0111afc0;
extern FUN_00a69880_Registry g_unk_0111afd8;
extern FUN_00a69880_Registry g_unk_0111b020;
extern FUN_00a69880_Registry g_unk_0111b578;
extern FUN_00a69880_Registry g_unk_01143e50;
extern FUN_00a69880_Registry g_unk_01149268;
extern FUN_00a69880_Registry g_unk_01149318;
extern FUN_00a69880_Registry g_unk_011493b8;
extern FUN_00a69880_Registry g_unk_01149458;
extern FUN_00a69880_Registry g_unk_011494f8;
extern FUN_00a69880_Registry g_unk_01149598;
extern FUN_00a69880_Registry g_unk_01149638;
extern FUN_00a69880_Registry g_unk_011496d8;
extern FUN_00a69880_Registry g_unk_01149928;
extern FUN_00a69880_Registry g_unk_0114a268;
extern FUN_00a69880_Registry g_unk_0114bf48;
extern FUN_00a69880_Registry g_unk_0114c0a8;
extern FUN_00a69880_Registry g_unk_0114c268;
extern FUN_00a69880_Registry g_unk_0114c428;
extern FUN_00a69880_Registry g_unk_0114ce18;
extern FUN_00a69880_Registry g_unk_0114cf78;
extern FUN_00a69880_Registry g_unk_0114d348;
extern FUN_00a69880_Registry g_unk_0114d568;
extern FUN_00a69880_Registry g_unk_0114d968;
extern FUN_00a69880_Registry g_unk_0114da98;
extern FUN_00a69880_Registry g_unk_0114dce8;
extern FUN_00a69880_Registry g_unk_0114dea8;
extern FUN_00a69880_Registry g_unk_0114ff58;
extern FUN_00a69880_Registry g_unk_01150238;
extern FUN_00a69880_Registry g_unk_01150368;
extern FUN_00a69880_Registry g_unk_01151638;
extern FUN_00a69880_Registry g_unk_01151670;
extern FUN_00a69880_Registry g_unk_01151698;
extern FUN_00a69880_Registry g_unk_011516b0;
extern FUN_00a69880_Registry g_unk_011516c8;
extern FUN_00a69880_Registry g_unk_011516e0;
extern FUN_00a69880_Registry g_unk_01151710;
extern FUN_00a69880_Registry g_unk_01151738;
extern FUN_00a69880_Registry g_unk_01151750;
extern FUN_00a69880_Registry g_unk_01151768;
extern FUN_00a69880_Registry g_unk_01151780;
extern FUN_00a69880_Registry g_unk_01153c88;
extern FUN_00a69880_Registry g_unk_01153d28;
extern FUN_00a69880_Registry g_unk_01153dc8;
extern FUN_00a69880_Registry g_unk_01153e68;
extern FUN_00a69880_Registry g_unk_01153f08;
extern FUN_00a69880_Registry g_unk_01153fa8;
extern FUN_00a69880_Registry g_unk_01154048;
extern FUN_00a69880_Registry g_unk_011540e8;
extern FUN_00a69880_Registry g_unk_01154188;
extern FUN_00a69880_Registry g_unk_01161928;
void FUN_0007c650();
void FUN_000884a0();
void FUN_002624b0();
void FUN_00262550();
void FUN_00262650();
void FUN_00262840();
void FUN_00262920();
void FUN_002629f0();
void FUN_00262ae0();
void FUN_00262bc0();
void FUN_002662c0();
void FUN_00277bd0();
void FUN_002990c0();
void FUN_00299860();
void FUN_0029abd0();
void FUN_0029e5d0();
void FUN_002f8a40();
void FUN_002fa040();
void FUN_002fabd0();
void FUN_002fb210();
void FUN_002fca00();
void FUN_002fdd10();
void FUN_002fe850();
void FUN_002fef60();
void FUN_00306bf0();
void FUN_00307e10();
void FUN_00308510();
void FUN_0030ecf0();
void FUN_00310070();
void FUN_00310c60();
void FUN_00310e60();
void FUN_00311480();
void FUN_00311640();
void FUN_00313310();
void FUN_00313d30();
void FUN_00314090();
void FUN_003143f0();
void FUN_00314520();
void FUN_00713ed0();
void FUN_00713ff0();
void FUN_007140f0();
void FUN_007141b0();
void FUN_00714240();
void FUN_007142d0();
void FUN_00714390();
void FUN_00714420();
void FUN_007144b0();
void FUN_0097b330();
void FUN_00a56300();
void FUN_00a56390();
void FUN_00a563b0();
void FUN_00a707a0();

// src: FUN_00001f00
void FUN_00001f00()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_0007c650;
    FUN_00a69880(&g_unk_01143e50, &pair);
}

// src: FUN_00021640
void FUN_00021640()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_002624b0;
    FUN_00a69880(&g_unk_01149268, &pair);
}

// src: FUN_00021680
void FUN_00021680()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00262550;
    FUN_00a69880(&g_unk_01149318, &pair);
}

// src: FUN_000216c0
void FUN_000216c0()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00262650;
    FUN_00a69880(&g_unk_011493b8, &pair);
}

// src: FUN_00021700
void FUN_00021700()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00262840;
    FUN_00a69880(&g_unk_01149458, &pair);
}

// src: FUN_00021740
void FUN_00021740()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00262920;
    FUN_00a69880(&g_unk_011494f8, &pair);
}

// src: FUN_00021780
void FUN_00021780()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_002629f0;
    FUN_00a69880(&g_unk_01149598, &pair);
}

// src: FUN_000217c0
void FUN_000217c0()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00262ae0;
    FUN_00a69880(&g_unk_01149638, &pair);
}

// src: FUN_00021800
void FUN_00021800()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00262bc0;
    FUN_00a69880(&g_unk_011496d8, &pair);
}

// src: FUN_000220d0
void FUN_000220d0()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_002662c0;
    FUN_00a69880(&g_unk_01149928, &pair);
}

// src: FUN_00022e90
void FUN_00022e90()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00277bd0;
    FUN_00a69880(&g_unk_0114a268, &pair);
}

// src: FUN_00025cd0
void FUN_00025cd0()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_002990c0;
    FUN_00a69880(&g_unk_0114bf48, &pair);
}

// src: FUN_00025d30
void FUN_00025d30()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00299860;
    FUN_00a69880(&g_unk_0114c0a8, &pair);
}

// src: FUN_00026010
void FUN_00026010()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_0029abd0;
    FUN_00a69880(&g_unk_0114c268, &pair);
}

// src: FUN_00026490
void FUN_00026490()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_0029e5d0;
    FUN_00a69880(&g_unk_0114c428, &pair);
}

// src: FUN_00029270
void FUN_00029270()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_002f8a40;
    FUN_00a69880(&g_unk_0114ce18, &pair);
}

// src: FUN_000292d0
void FUN_000292d0()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_002fa040;
    FUN_00a69880(&g_unk_0114cf78, &pair);
}

// src: FUN_00029330
void FUN_00029330()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_002fabd0;
    FUN_00a69880(&g_unk_0114d348, &pair);
}

// src: FUN_00029390
void FUN_00029390()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_002fb210;
    FUN_00a69880(&g_unk_0114d568, &pair);
}

// src: FUN_00029680
void FUN_00029680()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_002fca00;
    FUN_00a69880(&g_unk_0114d968, &pair);
}

// src: FUN_00029940
void FUN_00029940()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_002fdd10;
    FUN_00a69880(&g_unk_0114da98, &pair);
}

// src: FUN_00029db0
void FUN_00029db0()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_002fe850;
    FUN_00a69880(&g_unk_0114dce8, &pair);
}

// src: FUN_00029e90
void FUN_00029e90()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_002fef60;
    FUN_00a69880(&g_unk_0114dea8, &pair);
}

// src: FUN_0002ba20
void FUN_0002ba20()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00306bf0;
    FUN_00a69880(&g_unk_0114ff58, &pair);
}

// src: FUN_0002bda0
void FUN_0002bda0()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00307e10;
    FUN_00a69880(&g_unk_01150238, &pair);
}

// src: FUN_0002be30
void FUN_0002be30()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00308510;
    FUN_00a69880(&g_unk_01150368, &pair);
}

// src: FUN_0002cb90
void FUN_0002cb90()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_0030ecf0;
    FUN_00a69880(&g_unk_01151638, &pair);
}

// src: FUN_0002cea0
void FUN_0002cea0()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00310070;
    FUN_00a69880(&g_unk_01151670, &pair);
}

// src: FUN_0002cf20
void FUN_0002cf20()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00310c60;
    FUN_00a69880(&g_unk_01151698, &pair);
}

// src: FUN_0002cf90
void FUN_0002cf90()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00310e60;
    FUN_00a69880(&g_unk_011516b0, &pair);
}

// src: FUN_0002cfd0
void FUN_0002cfd0()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00311480;
    FUN_00a69880(&g_unk_011516c8, &pair);
}

// src: FUN_0002d010
void FUN_0002d010()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00311640;
    FUN_00a69880(&g_unk_011516e0, &pair);
}

// src: FUN_0002d570
void FUN_0002d570()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00313310;
    FUN_00a69880(&g_unk_01151710, &pair);
}

// src: FUN_0002d9f0
void FUN_0002d9f0()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00313d30;
    FUN_00a69880(&g_unk_01151738, &pair);
}

// src: FUN_0002da30
void FUN_0002da30()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00314090;
    FUN_00a69880(&g_unk_01151750, &pair);
}

// src: FUN_0002da70
void FUN_0002da70()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_003143f0;
    FUN_00a69880(&g_unk_01151768, &pair);
}

// src: FUN_0002dab0
void FUN_0002dab0()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00314520;
    FUN_00a69880(&g_unk_01151780, &pair);
}

// src: FUN_0003ac90
void FUN_0003ac90()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00713ed0;
    FUN_00a69880(&g_unk_01153c88, &pair);
}

// src: FUN_0003acd0
void FUN_0003acd0()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00713ff0;
    FUN_00a69880(&g_unk_01153d28, &pair);
}

// src: FUN_0003ad10
void FUN_0003ad10()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_007140f0;
    FUN_00a69880(&g_unk_01153dc8, &pair);
}

// src: FUN_0003ad50
void FUN_0003ad50()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_007141b0;
    FUN_00a69880(&g_unk_01153e68, &pair);
}

// src: FUN_0003ad90
void FUN_0003ad90()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00714240;
    FUN_00a69880(&g_unk_01153f08, &pair);
}

// src: FUN_0003add0
void FUN_0003add0()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_007142d0;
    FUN_00a69880(&g_unk_01153fa8, &pair);
}

// src: FUN_0003ae10
void FUN_0003ae10()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00714390;
    FUN_00a69880(&g_unk_01154048, &pair);
}

// src: FUN_0003ae50
void FUN_0003ae50()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00714420;
    FUN_00a69880(&g_unk_011540e8, &pair);
}

// src: FUN_0003ae90
void FUN_0003ae90()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_007144b0;
    FUN_00a69880(&g_unk_01154188, &pair);
}

// src: FUN_00061e80
void FUN_00061e80()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_0097b330;
    FUN_00a69880(&g_unk_01161928, &pair);
}

// src: FUN_00062c60
void FUN_00062c60()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00a56300;
    FUN_00a69880(&g_unk_0111afc0, &pair);
}

// src: FUN_00062ca0
void FUN_00062ca0()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00a56390;
    FUN_00a69880(&g_unk_0111b020, &pair);
}

// src: FUN_00062ce0
void FUN_00062ce0()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00a563b0;
    FUN_00a69880(&g_unk_0111afd8, &pair);
}

// src: FUN_00063730
void FUN_00063730()
{
    FUN_00a69880_Pair pair;
    pair.pfnB = FUN_000884a0;
    pair.pfnA = FUN_00a707a0;
    FUN_00a69880(&g_unk_0111b578, &pair);
}
