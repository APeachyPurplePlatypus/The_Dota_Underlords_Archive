// src: RTTI (CAnimGraphNetworkedVariables), server.dll:0x3e63c0 (190 B)
#include <cstdint>
#include <cstring>

struct NetworkFieldPathIndex_3e63c0 {
    int16_t m_Value;
    NetworkFieldPathIndex_3e63c0() : m_Value(-1) {}
};

struct AnimVec3_3e63c0 {
    float x;
    float y;
    float z;

    AnimVec3_3e63c0& operator=(const AnimVec3_3e63c0& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

class CAnimGraphNetworkedVariables_3e63c0 {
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
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, NetworkFieldPathIndex_3e63c0 nChainIdx); // slot 45 (+0x168)

    void SetVectorVariable(int32_t nCategory, int32_t nIndex, const AnimVec3_3e63c0& vValue);

    uint8_t m_aHead[0x68 - 0x08];
    int32_t m_nCount68;        // +0x68
    uint32_t m_nReserved6c;    // +0x6c
    AnimVec3_3e63c0* m_pData68;// +0x70
    uint8_t m_aMid[0xf8 - 0x78];
    int32_t m_nCountf8;        // +0xf8
    uint32_t m_nReservedfc;    // +0xfc
    AnimVec3_3e63c0* m_pDataf8;// +0x100
};

void CAnimGraphNetworkedVariables_3e63c0::SetVectorVariable(int32_t nCategory, int32_t nIndex, const AnimVec3_3e63c0& vValue) {
    switch (nCategory) {
    case 0:
        if (std::memcmp(&m_pData68[nIndex], &vValue, sizeof(AnimVec3_3e63c0)) != 0) {
            NetworkStateChanged(0x68, nIndex, NetworkFieldPathIndex_3e63c0());
            m_pData68[nIndex] = vValue;
        }
        break;
    case 1:
        if (std::memcmp(&m_pDataf8[nIndex], &vValue, sizeof(AnimVec3_3e63c0)) != 0) {
            NetworkStateChanged(0xf8, nIndex, NetworkFieldPathIndex_3e63c0());
            m_pDataf8[nIndex] = vValue;
        }
        break;
    }
}
