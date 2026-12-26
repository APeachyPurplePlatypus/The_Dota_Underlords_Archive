// flags: --profile valve --toolset 14.16; chained function
// src: RTTI CDACCameraParamsBlender, FUN_63d830
struct ICameraParam { virtual void v0(); virtual void Update(void* pCtx); };
class CDACCameraParamsBlender {
public:
    char unk0[8];
    int m_nParams;
    int unkc;
    ICameraParam** m_pParams;
    void UpdateAll(void* pCtx);
};
static_assert(__builtin_offsetof(CDACCameraParamsBlender, m_nParams) == 0x8, "layout");
static_assert(__builtin_offsetof(CDACCameraParamsBlender, m_pParams) == 0x10, "layout");
void CDACCameraParamsBlender::UpdateAll(void* pCtx)
{
    for (int i = 0; i < m_nParams; i++)
        m_pParams[i]->Update(pCtx);
}
