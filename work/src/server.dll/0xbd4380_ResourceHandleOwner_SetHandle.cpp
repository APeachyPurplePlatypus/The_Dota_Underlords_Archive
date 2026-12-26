// src: guess - release previous managed handle at +0x148 and acquire replacement via resource manager (server.dll:0xbd4380)
struct IResourceMgr {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void ReleaseHandle(void* pHandle); // +0x70
    virtual void Slot15();
    virtual void* AcquireHandle(void* pSource); // +0x80
};

extern IResourceMgr* g_pResourceMgr; // src: server.dll:0x125e668

struct ResourceHandleOwner {
    void* m_Slots[0x148 / 8];
    void* m_pHandle;

    // src: guess - swap managed handle stored at +0x148
    void SetHandle(void* const* ppSource) {
        void* pNew = *ppSource;
        if (m_pHandle != nullptr) {
            g_pResourceMgr->ReleaseHandle(m_pHandle);
            m_pHandle = nullptr;
        }
        if (pNew != nullptr) {
            m_pHandle = g_pResourceMgr->AcquireHandle(pNew);
        }
    }
};

void ResourceHandleOwner_SetHandle(ResourceHandleOwner* pOwner, void* const* ppSource) {
    pOwner->SetHandle(ppSource);
}
