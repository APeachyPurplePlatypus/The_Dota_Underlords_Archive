// server.dll: file-scope initializers that allocate a registration node and push it onto an intrusive singly linked
// list: node = FUN_<alloc>(); node->pNext = g_pHead; g_pHead = node. The next-pointer sits at offset 0x20.
// src: FUN_0a4de0
#include <stddef.h>
struct CListNode {
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    CListNode* pNext;
};
static_assert(offsetof(CListNode, pNext) == 0x20, "CListNode::pNext");

extern CListNode* FUN_0a4de0();
extern CListNode* FUN_0a5060();
extern CListNode* FUN_0a52e0();
extern CListNode* FUN_0a7070();
extern CListNode* FUN_0a7320();
extern CListNode* FUN_0ada30();
extern CListNode* FUN_6f9e90();
extern CListNode* FUN_700050();
extern CListNode* FUN_7034a0();
extern CListNode* FUN_814b90();
extern CListNode* FUN_866c50();
extern CListNode* g_pHead_1298e88;
static struct Init_002080 { Init_002080() { CListNode* pNode = FUN_0a4de0(); pNode->pNext = g_pHead_1298e88; g_pHead_1298e88 = pNode; } } g_Init_002080;
static struct Init_0020a0 { Init_0020a0() { CListNode* pNode = FUN_0a5060(); pNode->pNext = g_pHead_1298e88; g_pHead_1298e88 = pNode; } } g_Init_0020a0;
static struct Init_0020c0 { Init_0020c0() { CListNode* pNode = FUN_0a52e0(); pNode->pNext = g_pHead_1298e88; g_pHead_1298e88 = pNode; } } g_Init_0020c0;
static struct Init_002260 { Init_002260() { CListNode* pNode = FUN_0a7070(); pNode->pNext = g_pHead_1298e88; g_pHead_1298e88 = pNode; } } g_Init_002260;
static struct Init_002340 { Init_002340() { CListNode* pNode = FUN_0a7320(); pNode->pNext = g_pHead_1298e88; g_pHead_1298e88 = pNode; } } g_Init_002340;
static struct Init_002770 { Init_002770() { CListNode* pNode = FUN_0ada30(); pNode->pNext = g_pHead_1298e88; g_pHead_1298e88 = pNode; } } g_Init_002770;
static struct Init_0613f0 { Init_0613f0() { CListNode* pNode = FUN_6f9e90(); pNode->pNext = g_pHead_1298e88; g_pHead_1298e88 = pNode; } } g_Init_0613f0;
static struct Init_061a90 { Init_061a90() { CListNode* pNode = FUN_700050(); pNode->pNext = g_pHead_1298e88; g_pHead_1298e88 = pNode; } } g_Init_061a90;
static struct Init_061bc0 { Init_061bc0() { CListNode* pNode = FUN_7034a0(); pNode->pNext = g_pHead_1298e88; g_pHead_1298e88 = pNode; } } g_Init_061bc0;
static struct Init_06a920 { Init_06a920() { CListNode* pNode = FUN_814b90(); pNode->pNext = g_pHead_1298e88; g_pHead_1298e88 = pNode; } } g_Init_06a920;
static struct Init_070140 { Init_070140() { CListNode* pNode = FUN_866c50(); pNode->pNext = g_pHead_1298e88; g_pHead_1298e88 = pNode; } } g_Init_070140;
