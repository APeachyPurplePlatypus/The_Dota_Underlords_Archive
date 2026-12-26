// src: RTTI (CAnimGraphNetworkedVariables), server.dll:0x3e5e90 (151 B)
#include <cstdint>
#include "source2/tier1/utlvector.h"

struct NetworkFieldPathIndex_3e5e90 {
    int16_t m_Value;
    NetworkFieldPathIndex_3e5e90() : m_Value(-1) {}
};

struct Vec3 { float x, y, z; };
struct Quat { float x, y, z, w; };

template <typename T, typename NetworkVarT>
class CNetworkUtlVectorBase_3e5e90 : public CUtlVector<T> {
public:
    void SetCountNonDestructively(int count) {
        CUtlVector<T>::SetCountNonDestructively(count);
        NetworkVarT::NetworkStateChanged(this);
    }
};

class CAnimGraphNetworkedVariables_3e5e90 {
public:
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, NetworkFieldPathIndex_3e5e90 nChainIdx);

    struct NV0 {
        static void NetworkStateChanged(void* p) {
            reinterpret_cast<CAnimGraphNetworkedVariables_3e5e90*>(static_cast<char*>(p) - 0x80)->NetworkStateChanged(0x80, -1, NetworkFieldPathIndex_3e5e90());
        }
    };
    struct NV1 {
        static void NetworkStateChanged(void* p) {
            reinterpret_cast<CAnimGraphNetworkedVariables_3e5e90*>(static_cast<char*>(p) - 0x110)->NetworkStateChanged(0x110, -1, NetworkFieldPathIndex_3e5e90());
        }
    };

    void SetQuatVariableCount(int32_t nCategory, int32_t nCount);

    CNetworkUtlVectorBase_3e5e90<bool, NV0> m_NetBoolVariables;
    CNetworkUtlVectorBase_3e5e90<uint8_t, NV0> m_NetByteVariables;
    CNetworkUtlVectorBase_3e5e90<int32_t, NV0> m_NetIntVariables;
    CNetworkUtlVectorBase_3e5e90<float, NV0> m_NetFloatVariables;
    CNetworkUtlVectorBase_3e5e90<Vec3, NV0> m_NetVectorVariables;
    CNetworkUtlVectorBase_3e5e90<Quat, NV0> m_NetQuaternionVariables;
    CNetworkUtlVectorBase_3e5e90<bool, NV1> m_PredNetBoolVariables;
    CNetworkUtlVectorBase_3e5e90<uint8_t, NV1> m_PredNetByteVariables;
    CNetworkUtlVectorBase_3e5e90<int32_t, NV1> m_PredNetIntVariables;
    CNetworkUtlVectorBase_3e5e90<float, NV1> m_PredNetFloatVariables;
    CNetworkUtlVectorBase_3e5e90<Vec3, NV1> m_PredNetVectorVariables;
    CNetworkUtlVectorBase_3e5e90<Quat, NV1> m_PredNetQuaternionVariables;
};

extern template int CUtlVector<Quat>::InsertMultipleBefore(int, int);

void CAnimGraphNetworkedVariables_3e5e90::SetQuatVariableCount(int32_t nCategory, int32_t nCount) {
    switch (nCategory) {
    case 0:
        m_NetQuaternionVariables.SetCountNonDestructively(nCount);
        break;
    case 1:
        m_PredNetQuaternionVariables.SetCountNonDestructively(nCount);
        break;
    }
}
