// client.dll: file-scope initializers that allocate a registration node and push it onto an intrusive singly linked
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

extern CListNode* FUN_24b260();
extern CListNode* FUN_24b4e0();
extern CListNode* FUN_24d3c0();
extern CListNode* FUN_24d670();
extern CListNode* FUN_252560();
extern CListNode* FUN_5f2b80();
extern CListNode* FUN_5fb260();
extern CListNode* FUN_5fe290();
extern CListNode* g_pHead_11819c8;
static struct Init_020bb0 { Init_020bb0() { CListNode* pNode = FUN_24b260(); pNode->pNext = g_pHead_11819c8; g_pHead_11819c8 = pNode; } } g_Init_020bb0;
static struct Init_020bd0 { Init_020bd0() { CListNode* pNode = FUN_24b4e0(); pNode->pNext = g_pHead_11819c8; g_pHead_11819c8 = pNode; } } g_Init_020bd0;
static struct Init_020e30 { Init_020e30() { CListNode* pNode = FUN_24d3c0(); pNode->pNext = g_pHead_11819c8; g_pHead_11819c8 = pNode; } } g_Init_020e30;
static struct Init_020f10 { Init_020f10() { CListNode* pNode = FUN_24d670(); pNode->pNext = g_pHead_11819c8; g_pHead_11819c8 = pNode; } } g_Init_020f10;
static struct Init_021180 { Init_021180() { CListNode* pNode = FUN_252560(); pNode->pNext = g_pHead_11819c8; g_pHead_11819c8 = pNode; } } g_Init_021180;
static struct Init_030050 { Init_030050() { CListNode* pNode = FUN_5f2b80(); pNode->pNext = g_pHead_11819c8; g_pHead_11819c8 = pNode; } } g_Init_030050;
static struct Init_030950 { Init_030950() { CListNode* pNode = FUN_5fb260(); pNode->pNext = g_pHead_11819c8; g_pHead_11819c8 = pNode; } } g_Init_030950;
static struct Init_030c60 { Init_030c60() { CListNode* pNode = FUN_5fe290(); pNode->pNext = g_pHead_11819c8; g_pHead_11819c8 = pNode; } } g_Init_030c60;
