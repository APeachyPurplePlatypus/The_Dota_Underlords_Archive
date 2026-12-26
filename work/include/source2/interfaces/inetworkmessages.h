#pragma once
// src: build 552 libnetworksystem.dylib CNetworkMessages (35 slots, RTTI verified) + public Source 2 SDK
//      public/networksystem/inetworkmessages.h ("NetworkMessagesVersion001").
//      __PRETTY_FUNCTION__ anchors verified in libnetworksystem.dylib:
//        slot 2  (+0x10): NetMessageHandle_t CNetworkMessages::FindOrCreateNetMessage(...)
//        slot 14 (+0x70): uint8 CNetworkMessages::FindOrCreateGroupId(const char*)
//        slot 23 (+0xb8): void CNetworkMessages::RegisterNetworkFieldChangeCallbackInternal(...)
//      Note: build 552 has 1 fewer serialization slot before GetNetMessageInfo than CS2, so slots 11..30
//      shift by -1 relative to CS2 hl2sdk (verified against slot 11 `[rsi]+0x18`, slot 14, slot 23).

#include <stdint.h>

class IProtobufBinding;
class INetworkSerializerBindingBuildFilter;
class INetworkMessageInternal;
class CNetMessage;
class CUtlAbstractDelegate; // tier1/utldelegate.h
class CUtlString;
class bf_read;
class bf_write;
struct NetMessageInfo_t;
class Color;

typedef uint32_t NetworkCategoryId_t;
typedef uint8_t NetworkGroupId_t;

class INetworkMessages {
public:
    virtual void RegisterNetworkCategory(NetworkCategoryId_t nCategoryId, const char* szDebugName) = 0;                                                        // slot 0 (+0x00)
    virtual void AssociateNetMessageWithChannelCategoryAbstract(INetworkMessageInternal* pNetMessage, NetworkCategoryId_t nCategoryId, bool bUnknown) = 0;     // slot 1 (+0x08)
    virtual INetworkMessageInternal* FindOrCreateNetMessage(int nMessageId, const IProtobufBinding* pProtoBinding, uint32_t nMessageSize,
                                                            INetworkSerializerBindingBuildFilter* pFilter, bool bCreateIfNotFound = true,
                                                            bool bAutoAssignId = false) = 0;                                                                   // slot 2 (+0x10)
    virtual bool Serialize(bf_write& pBuf, const CNetMessage* pData) = 0;                                                                                       // slot 3 (+0x18)
    virtual bool UnserializeMessageInternal(bf_read& pBuf, CNetMessage* pData) = 0;                                                                             // slot 4 (+0x20)
    virtual bool SerializeAbstract(bf_write& pBuf, INetworkMessageInternal* pNetMessage, const CNetMessage* pData) = 0;                                         // slot 5 (+0x28)
    virtual CNetMessage* UnserializeFromStream(bf_read& pBuf, CUtlString& errReason) = 0;                                                                       // slot 6 (+0x30)
    virtual CNetMessage* AllocateAndCopyConstructNetMessageAbstract(INetworkMessageInternal* pNetMessage, const CNetMessage* pFrom) = 0;                        // slot 7 (+0x38)
    virtual void DeallocateNetMessageAbstract(INetworkMessageInternal* pNetMessage, CNetMessage* pData) = 0;                                                    // slot 8 (+0x40)
    virtual void* RegisterNetworkFieldSerializer(const char* szName, int nMode, int nDataType, int nUnk, void* pSer, void* pUnSer,
                                                 void* pInfo, void* pMeta, void* pDataCB, void* pUnkCB, void* pSer2, void* pUnSer2) = 0;                       // slot 9 (+0x48)
    virtual void* RegisterNetworkArrayFieldSerializer(const char* szName, int nMode, void* pSer, void* pUnSer, void* pInfo,
                                                      void* pMeta, void* pSer2, void* pUnSer2) = 0;                                                             // slot 10 (+0x50)
    virtual NetMessageInfo_t* GetNetMessageInfo(INetworkMessageInternal* pNetMessage) = 0;                                                                      // slot 11 (+0x58)
    virtual INetworkMessageInternal* FindNetworkMessage(const char* szName) = 0;                                                                                // slot 12 (+0x60)
    virtual INetworkMessageInternal* FindNetworkMessagePartial(const char* szPartialName) = 0;                                                                  // slot 13 (+0x68)
    virtual NetworkGroupId_t FindOrCreateGroupId(const char* szGroup, bool bCreateIfNotFound = false) = 0;                                                      // slot 14 (+0x70)
    virtual int GetNetworkGroupCount() = 0;                                                                                                                     // slot 15 (+0x78)
    virtual const char* GetNetworkGroupName(NetworkGroupId_t nGroupId) = 0;                                                                                     // slot 16 (+0x80)
    virtual uint32_t GetNetworkGroupColor(NetworkGroupId_t nGroupId) = 0;                                                                                       // slot 17 (+0x88)
    virtual void AssociateNetMessageGroupIdWithChannelCategory(NetworkCategoryId_t nCategoryId, const char* szGroup) = 0;                                       // slot 18 (+0x90)
    virtual void SetNetworkSerializationContextData(const char* szContext, int nMode, void* pData) = 0;                                                         // slot 19 (+0x98)
    virtual void* GetNetworkSerializationContextData(const char* szContext) = 0;                                                                                // slot 20 (+0xa0)
    virtual void UnregisterNetworkSerializationContextData(const char* szContext) = 0;                                                                          // slot 21 (+0xa8) // src: guess - paired with slot 20 (utlsymbol.h)
    virtual void* GetNetworkSerializationContextTable(const char* szContext, int nMode) = 0;                                                                    // slot 22 (+0xb0) // src: guess - 2-arg accessor before slot 23
    // The delegate comes by value: the caller copies its two words, object first (client.dll:0x2f8b10..0x2f8b43).
    virtual void RegisterNetworkFieldChangeCallbackInternal(const char* szCallbackName, const char* szClassName, int nDelegateType,
                                                            CUtlAbstractDelegate callback, int nPerformType, int nOrder) = 0;                                   // slot 23 (+0xb8)
    virtual void AllowAdditionalMessageRegistration(bool bAllow) = 0;                                                                                           // slot 24 (+0xc0)
    virtual int GetFieldChangeCallbackOrderCount() = 0;                                                                                                         // slot 25 (+0xc8)
    virtual void GetFieldChangeCallbackPriorities(int nCount, int* pPriorities) = 0;                                                                            // slot 26 (+0xd0)
    virtual INetworkMessageInternal* FindNetworkMessageById(int nMessageId) = 0;                                                                                // slot 27 (+0xd8)
    virtual void RegisterFieldChangeCallbackPriority(int nPriority) = 0;                                                                                        // slot 28 (+0xe0)
    virtual void SetIsForServer(bool bIsForServer) = 0;                                                                                                         // slot 29 (+0xe8)
    virtual bool GetIsForServer() = 0;                                                                                                                          // slot 30 (+0xf0)
};

extern INetworkMessages* g_pNetworkMessages; // src: client.dll:0x111bdf0, server.dll:0x12544f0
