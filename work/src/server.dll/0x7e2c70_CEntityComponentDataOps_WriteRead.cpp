// Compiler: MSVC 14.16 (--toolset 14.16)
// src: RTTI ?$CEntityComponentDataOps@VCScriptComponent@@ (server.dll:0x7e2c70 / 0x7e2cb0, client.dll:0x7e39b0 / 0x7e39f0)
#include <stddef.h>
class IFieldData { public: virtual void v0(); virtual size_t GetSize(); };
class ISaveRestoreSink {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void WriteField(IFieldData* pData, size_t nSize);   // slot 4 (+0x20)
    virtual void ReadField(IFieldData* pData, size_t nSize);    // slot 5 (+0x28)
};
struct CFieldHolder { char unk0[0x30]; IFieldData* m_pData; };
static_assert(__builtin_offsetof(CFieldHolder, m_pData) == 0x30, "layout");
struct CFieldContext { void* unk0; CFieldHolder* m_pHolder; };
static_assert(__builtin_offsetof(CFieldContext, m_pHolder) == 0x8, "layout");
class CScriptComponent;
template <class T> struct CEntityComponentDataOps {
    void Write(CFieldContext* pCtx, ISaveRestoreSink* pSink) {
        IFieldData* pData = pCtx->m_pHolder->m_pData;
        size_t nSize = pData->GetSize();
        pSink->WriteField(pData, nSize);
    }
    void Read(CFieldContext* pCtx, ISaveRestoreSink* pSink) {
        IFieldData* pData = pCtx->m_pHolder->m_pData;
        size_t nSize = pData->GetSize();
        pSink->ReadField(pData, nSize);
    }
};
template struct CEntityComponentDataOps<CScriptComponent>;
