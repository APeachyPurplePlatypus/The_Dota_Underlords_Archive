// src: RTTI (CAnimGraphNetworkedVariables), server.dll:0x3e6290 (160 B)
#include <cstdint>

struct NetworkFieldPathIndex_3e6290 {
    int16_t m_Value;
    NetworkFieldPathIndex_3e6290() : m_Value(-1) {}
};

class CAnimGraphNetworkedVariables_3e6290 {
public:
    virtual void Slot0();  virtual void Slot1();  virtual void Slot2();  virtual void Slot3();
    virtual void Slot4();  virtual void Slot5();  virtual void Slot6();  virtual void Slot7();
    virtual void Slot8();  virtual void Slot9();  virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, NetworkFieldPathIndex_3e6290 nChainIdx); // slot 45 (+0x168)

    void SetIntVariable(int32_t nCategory, int32_t nIndex, int32_t nValue);

    uint8_t m_aHead[0x38 - 0x08];
    int32_t m_nCount38;        // +0x38
    uint32_t m_nReserved3c;    // +0x3c
    int32_t* m_pData38;        // +0x40
    uint8_t m_aMid[0xc8 - 0x48];
    int32_t m_nCountc8;        // +0xc8
    uint32_t m_nReservedcc;    // +0xcc
    int32_t* m_pDatac8;        // +0xd0
};

void CAnimGraphNetworkedVariables_3e6290::SetIntVariable(int32_t nCategory, int32_t nIndex, int32_t nValue) {
    switch (nCategory) {
    case 0:
        if (m_pData38[nIndex] != nValue) {
            NetworkStateChanged(0x38, nIndex, NetworkFieldPathIndex_3e6290());
            m_pData38[nIndex] = nValue;
        }
        break;
    case 1:
        if (m_pDatac8[nIndex] != nValue) {
            NetworkStateChanged(0xc8, nIndex, NetworkFieldPathIndex_3e6290());
            m_pDatac8[nIndex] = nValue;
        }
        break;
    }
}
