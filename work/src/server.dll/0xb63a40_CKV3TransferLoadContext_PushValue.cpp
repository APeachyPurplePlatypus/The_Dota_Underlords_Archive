// src: guess - server.dll:0xb63a40 sets the root and pushes it onto the load stack.
#include "source2/kv3_transfer_load_context.h"

void CKV3TransferLoadContext::PushValue(CDAC_KV3Value* pValue) {
    m_pRoot = pValue;
    m_Stack.Push(pValue);
}
