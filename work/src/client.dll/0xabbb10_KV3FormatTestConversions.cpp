// src: str "C:\buildworker\dac_rel_win64\build\src\kv3lib\kv3format_manager.cpp" (kv3lib),
//      str "_test_conversion_counter", "G->B", "A->B", "B->C", "C->D", "C->E"
// kv3lib format-manager self-test conversions (KV3FormatConversionFn_t). Each one bumps the shared
// test counter on the root and stamps the conversion edge it ran with the new count. They sit in the
// static conversion table at client.dll .data 0x102eb50 (src fmt, dst fmt, fn). Real names unknown:
// FUN_<client.dll rva>. Member-name hashes are the compile-time lower-case MurmurHash2 tokens
// (seed 0x31415926) the shipped code stores as immediates.
// Canonical recipe: area=tier1 (14.29.30037, --profile valve, /fp:fast).
#define TIER1_PLACEMENT_NEW
#include "../../include/source2/tier1/utlmemory.h"
#include "../../include/source2/tier1/kv3.h"

int FUN_00abbb10(CKV3FormatConversionContext* pCtx) { // src: str "G->B"
    int nNewCount = pCtx->m_pRoot->GetMemberInt(CKV3MemberName(0x55ce1bdcu, "_test_conversion_counter"), 0) + 1;
    pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0x20eb2584u, "G->B"), nNewCount);
    pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0x55ce1bdcu, "_test_conversion_counter"), nNewCount);
    return 1;
}

int FUN_00abbbb0(CKV3FormatConversionContext* pCtx) { // src: str "A->B"
    int nNewCount = pCtx->m_pRoot->GetMemberInt(CKV3MemberName(0x55ce1bdcu, "_test_conversion_counter"), 0) + 1;
    pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0xebd52d50u, "A->B"), nNewCount);
    pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0x55ce1bdcu, "_test_conversion_counter"), nNewCount);
    return 1;
}

int FUN_00abbc50(CKV3FormatConversionContext* pCtx) { // src: str "B->C"
    int nNewCount = pCtx->m_pRoot->GetMemberInt(CKV3MemberName(0x55ce1bdcu, "_test_conversion_counter"), 0) + 1;
    pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0xcac92af1u, "B->C"), nNewCount);
    pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0x55ce1bdcu, "_test_conversion_counter"), nNewCount);
    return 1;
}

int FUN_00abbcf0(CKV3FormatConversionContext* pCtx) { // src: str "C->D"
    int nNewCount = pCtx->m_pRoot->GetMemberInt(CKV3MemberName(0x55ce1bdcu, "_test_conversion_counter"), 0) + 1;
    pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0xb0f39023u, "C->D"), nNewCount);
    pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0x55ce1bdcu, "_test_conversion_counter"), nNewCount);
    return 1;
}

int FUN_00abbd90(CKV3FormatConversionContext* pCtx) { // src: str "C->E"
    int nNewCount = pCtx->m_pRoot->GetMemberInt(CKV3MemberName(0x55ce1bdcu, "_test_conversion_counter"), 0) + 1;
    pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0xafcc8181u, "C->E"), nNewCount);
    pCtx->m_pRoot->SetMemberInt(CKV3MemberName(0x55ce1bdcu, "_test_conversion_counter"), nNewCount);
    return 1;
}
