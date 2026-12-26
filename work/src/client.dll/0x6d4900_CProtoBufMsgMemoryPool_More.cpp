// src: RTTI (.?AV?$CProtoBufMsgMemoryPool@VCMsgGCItemEditorReservationsRequest@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgGCItemEditorReleaseReservationResponse@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgGCToClientPollFileResponse@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgClientToGCUnlockCrate@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgGCStorePurchaseInitResponse@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgGCToClientAcquireRegionModeInfo@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgGCStorePurchaseFinalizeResponse@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgGCItemEditorReserveItemDefResponse@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgUpdateItemSchema@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgGCStorePurchaseInit@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgGCToClientPartyEvent@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgGCToClientDevMMStatus@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgConVarValue@@@GCSDK@@)
// Schema/proto provenance: work/protos/{dac_gcmessages_client,econ_gcmessages,gcsdk_gcmessages,base_gcmessages,steammessages}.proto
// Reconstructed Source 2 GCSDK::CProtoBufMsgMemoryPool<T>::Alloc() across 13 protobuf 3.5.1 layouts.
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29`)

#include <google/protobuf/stubs/once.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>

class IMemAlloc {
public:
    virtual void v0();
    virtual void* Alloc(size_t nSize); // slot 1 (+0x08)
};

__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;

extern void InitDefaults_CMsg();            // src: client.dll:0x3dffe0
extern void* fixed_address_empty_string;    // src: client.dll:0x1115c10

// The once flag and default initializer of each message with members to initialize (protobuf 3.5.1 generated names; the flag is a local static there).
extern google::protobuf::ProtobufOnceType once_InitDefaultsCMsgConVarValue;           // src: client.dll:0x118a098
extern void InitDefaultsCMsgConVarValueImpl();                                        // src: client.dll:0x32d2d0
extern google::protobuf::ProtobufOnceType once_InitDefaultsCMsgGCToClientDevMMStatus; // src: client.dll:0x118a820
extern void InitDefaultsCMsgGCToClientDevMMStatusImpl();                              // src: client.dll:0x3dff10

inline void GoogleOnceInitInline(google::protobuf::ProtobufOnceType* pOnce, void (*fn)()) {
    google::protobuf::GoogleOnceInit(pOnce, fn);
}

struct HasBits1 {
    uint32_t m_Bits[1];
    HasBits1() { ::memset(m_Bits, 0, sizeof(m_Bits)); }
};

struct ArenaStringPtr {
    void* m_pPtr;
    void UnsafeSetDefault(void* pDefault) { m_pPtr = pDefault; }
};

struct RepeatedFieldRaw {
    int32_t m_nCurrentSize;
    int32_t m_nTotalSize;
    void* m_pElements;

    RepeatedFieldRaw() : m_nCurrentSize(0), m_nTotalSize(0), m_pElements(nullptr) {}
};
static_assert(sizeof(RepeatedFieldRaw) == 0x10, "RepeatedFieldRaw size");

struct RepeatedPtrFieldRaw {
    void* m_pArena;
    int32_t m_nCurrentSize;
    int32_t m_nTotalSize;
    void* m_pRep;

    RepeatedPtrFieldRaw() : m_pArena(nullptr), m_nCurrentSize(0), m_nTotalSize(0), m_pRep(nullptr) {}
};
static_assert(sizeof(RepeatedPtrFieldRaw) == 0x18, "RepeatedPtrFieldRaw size");

class CMsgGCItemEditorReservationsRequest;
class CMsgGCItemEditorReleaseReservationResponse;
class CMsgGCToClientPollFileResponse;
class CMsgClientToGCUnlockCrate;
class CMsgGCStorePurchaseInitResponse;
class CMsgGCToClientAcquireRegionModeInfo;
class CMsgGCStorePurchaseFinalizeResponse;
class CMsgGCItemEditorReserveItemDefResponse;
class CMsgUpdateItemSchema;
class CMsgGCStorePurchaseInit;
class CMsgGCToClientPartyEvent;
class CMsgGCToClientDevMMStatus;
class CMsgConVarValue;

extern CMsgGCItemEditorReservationsRequest _CMsgGCItemEditorReservationsRequest_default_instance_;
extern CMsgGCItemEditorReleaseReservationResponse _CMsgGCItemEditorReleaseReservationResponse_default_instance_;
extern CMsgGCToClientPollFileResponse _CMsgGCToClientPollFileResponse_default_instance_;
extern CMsgClientToGCUnlockCrate _CMsgClientToGCUnlockCrate_default_instance_;
extern CMsgGCStorePurchaseInitResponse _CMsgGCStorePurchaseInitResponse_default_instance_;
extern CMsgGCToClientAcquireRegionModeInfo _CMsgGCToClientAcquireRegionModeInfo_default_instance_;
extern CMsgGCStorePurchaseFinalizeResponse _CMsgGCStorePurchaseFinalizeResponse_default_instance_;
extern CMsgGCItemEditorReserveItemDefResponse _CMsgGCItemEditorReserveItemDefResponse_default_instance_;
extern CMsgUpdateItemSchema _CMsgUpdateItemSchema_default_instance_;
extern CMsgGCStorePurchaseInit _CMsgGCStorePurchaseInit_default_instance_;
extern CMsgGCToClientPartyEvent _CMsgGCToClientPartyEvent_default_instance_;
extern CMsgGCToClientDevMMStatus _CMsgGCToClientDevMMStatus_default_instance_;
extern CMsgConVarValue _CMsgConVarValue_default_instance_;

// client.dll:0x6d4900 (86 B, 0x18)
class CMsgGCItemEditorReservationsRequest {
public:
    virtual ~CMsgGCItemEditorReservationsRequest();
    void* _internal_metadata_;
    HasBits1 _has_bits_;
    mutable int32_t _cached_size_;

    CMsgGCItemEditorReservationsRequest() : _internal_metadata_(nullptr), _has_bits_() {
        if (this != &_CMsgGCItemEditorReservationsRequest_default_instance_) {
            InitDefaults_CMsg();
        }
        _cached_size_ = 0;
    }
};
static_assert(sizeof(CMsgGCItemEditorReservationsRequest) == 0x18, "CMsgGCItemEditorReservationsRequest size");

// client.dll:0x6d4f30 (92 B, 0x20): def_index (uint32), released (bool)
class CMsgGCItemEditorReleaseReservationResponse {
public:
    virtual ~CMsgGCItemEditorReleaseReservationResponse();
    void* _internal_metadata_;
    HasBits1 _has_bits_;
    mutable int32_t _cached_size_;
    uint32_t def_index_;
    bool released_;

    CMsgGCItemEditorReleaseReservationResponse() : _internal_metadata_(nullptr), _has_bits_() {
        if (this != &_CMsgGCItemEditorReleaseReservationResponse_default_instance_) {
            InitDefaults_CMsg();
        }
        _cached_size_ = 0;
        ::memset(&def_index_, 0, offsetof(CMsgGCItemEditorReleaseReservationResponse, released_) - offsetof(CMsgGCItemEditorReleaseReservationResponse, def_index_) + sizeof(released_));
    }
};
static_assert(sizeof(CMsgGCItemEditorReleaseReservationResponse) == 0x20, "CMsgGCItemEditorReleaseReservationResponse size");

// client.dll:0x9385d0 (92 B, 0x20): poll_id (uint32), file_size (uint32)
class CMsgGCToClientPollFileResponse {
public:
    virtual ~CMsgGCToClientPollFileResponse();
    void* _internal_metadata_;
    HasBits1 _has_bits_;
    mutable int32_t _cached_size_;
    uint32_t poll_id_;
    uint32_t file_size_;

    CMsgGCToClientPollFileResponse() : _internal_metadata_(nullptr), _has_bits_() {
        if (this != &_CMsgGCToClientPollFileResponse_default_instance_) {
            InitDefaults_CMsg();
        }
        _cached_size_ = 0;
        ::memset(&poll_id_, 0, sizeof(poll_id_) + sizeof(file_size_));
    }
};
static_assert(sizeof(CMsgGCToClientPollFileResponse) == 0x20, "CMsgGCToClientPollFileResponse size");

// client.dll:0x93a190 (93 B, 0x28): crate_item_id (uint64), key_item_id (uint64)
class CMsgClientToGCUnlockCrate {
public:
    virtual ~CMsgClientToGCUnlockCrate();
    void* _internal_metadata_;
    HasBits1 _has_bits_;
    mutable int32_t _cached_size_;
    uint64_t crate_item_id_;
    uint64_t key_item_id_;

    CMsgClientToGCUnlockCrate() : _internal_metadata_(nullptr), _has_bits_() {
        if (this != &_CMsgClientToGCUnlockCrate_default_instance_) {
            InitDefaults_CMsg();
        }
        _cached_size_ = 0;
        ::memset(&crate_item_id_, 0, sizeof(crate_item_id_) + sizeof(key_item_id_));
    }
};
static_assert(sizeof(CMsgClientToGCUnlockCrate) == 0x28, "CMsgClientToGCUnlockCrate size");

// client.dll:0x121aa0 / 0x9210f0 (95 B, 0x28): txn_id (uint64), result (int32)
class CMsgGCStorePurchaseInitResponse {
public:
    virtual ~CMsgGCStorePurchaseInitResponse();
    void* _internal_metadata_;
    HasBits1 _has_bits_;
    mutable int32_t _cached_size_;
    uint64_t txn_id_;
    int32_t result_;

    CMsgGCStorePurchaseInitResponse() : _internal_metadata_(nullptr), _has_bits_() {
        if (this != &_CMsgGCStorePurchaseInitResponse_default_instance_) {
            InitDefaults_CMsg();
        }
        _cached_size_ = 0;
        ::memset(&txn_id_, 0, sizeof(txn_id_) + sizeof(result_));
    }
};
static_assert(sizeof(CMsgGCStorePurchaseInitResponse) == 0x28, "CMsgGCStorePurchaseInitResponse size");

// client.dll:0x122a40 / 0x661c80 (97 B, 0x20): password (string)
class CMsgGCToClientAcquireRegionModeInfo {
public:
    virtual ~CMsgGCToClientAcquireRegionModeInfo();
    void* _internal_metadata_;
    HasBits1 _has_bits_;
    mutable int32_t _cached_size_;
    ArenaStringPtr password_;

    CMsgGCToClientAcquireRegionModeInfo() : _internal_metadata_(nullptr), _has_bits_() {
        if (this != &_CMsgGCToClientAcquireRegionModeInfo_default_instance_) {
            InitDefaults_CMsg();
        }
        _cached_size_ = 0;
        password_.UnsafeSetDefault(&fixed_address_empty_string);
    }
};
static_assert(sizeof(CMsgGCToClientAcquireRegionModeInfo) == 0x20, "CMsgGCToClientAcquireRegionModeInfo size");

// client.dll:0x121d00 (100 B, 0x30): item_ids (repeated uint64), result (uint32)
class CMsgGCStorePurchaseFinalizeResponse {
public:
    virtual ~CMsgGCStorePurchaseFinalizeResponse();
    void* _internal_metadata_;
    HasBits1 _has_bits_;
    mutable int32_t _cached_size_;
    RepeatedFieldRaw item_ids_;
    uint32_t result_;

    CMsgGCStorePurchaseFinalizeResponse() : _internal_metadata_(nullptr), _has_bits_(), item_ids_() {
        if (this != &_CMsgGCStorePurchaseFinalizeResponse_default_instance_) {
            InitDefaults_CMsg();
        }
        _cached_size_ = 0;
        result_ = 0;
    }
};
static_assert(sizeof(CMsgGCStorePurchaseFinalizeResponse) == 0x30, "CMsgGCStorePurchaseFinalizeResponse size");

// client.dll:0x6d4cb0 / 0x938490 (103 B, 0x28): username (string), def_index (uint32), result (uint32)
class CMsgGCItemEditorReserveItemDefResponse {
public:
    virtual ~CMsgGCItemEditorReserveItemDefResponse();
    void* _internal_metadata_;
    HasBits1 _has_bits_;
    mutable int32_t _cached_size_;
    ArenaStringPtr username_;
    uint32_t def_index_;
    uint32_t result_;

    CMsgGCItemEditorReserveItemDefResponse() : _internal_metadata_(nullptr), _has_bits_() {
        if (this != &_CMsgGCItemEditorReserveItemDefResponse_default_instance_) {
            InitDefaults_CMsg();
        }
        _cached_size_ = 0;
        username_.UnsafeSetDefault(&fixed_address_empty_string);
        ::memset(&def_index_, 0, sizeof(def_index_) + sizeof(result_));
    }
};
static_assert(sizeof(CMsgGCItemEditorReserveItemDefResponse) == 0x28, "CMsgGCItemEditorReserveItemDefResponse size");

// client.dll:0x921490 (108 B, 0x30): items_game (bytes), items_game_url (string), item_schema_version (fixed32)
class CMsgUpdateItemSchema {
public:
    virtual ~CMsgUpdateItemSchema();
    void* _internal_metadata_;
    HasBits1 _has_bits_;
    mutable int32_t _cached_size_;
    ArenaStringPtr items_game_;
    ArenaStringPtr items_game_url_;
    uint32_t item_schema_version_;

    CMsgUpdateItemSchema() : _internal_metadata_(nullptr), _has_bits_() {
        if (this != &_CMsgUpdateItemSchema_default_instance_) {
            InitDefaults_CMsg();
        }
        _cached_size_ = 0;
        items_game_.UnsafeSetDefault(&fixed_address_empty_string);
        items_game_url_.UnsafeSetDefault(&fixed_address_empty_string);
        item_schema_version_ = 0;
    }
};
static_assert(sizeof(CMsgUpdateItemSchema) == 0x30, "CMsgUpdateItemSchema size");

// client.dll:0x121950 (118 B, 0x40): line_items (repeated), country (string), language (int32), currency (int32)
class CMsgGCStorePurchaseInit {
public:
    virtual ~CMsgGCStorePurchaseInit();
    void* _internal_metadata_;
    HasBits1 _has_bits_;
    mutable int32_t _cached_size_;
    RepeatedPtrFieldRaw line_items_;
    ArenaStringPtr country_;
    int32_t language_;
    int32_t currency_;

    CMsgGCStorePurchaseInit() : _internal_metadata_(nullptr), _has_bits_(), line_items_() {
        if (this != &_CMsgGCStorePurchaseInit_default_instance_) {
            InitDefaults_CMsg();
        }
        _cached_size_ = 0;
        country_.UnsafeSetDefault(&fixed_address_empty_string);
        ::memset(&language_, 0, sizeof(language_) + sizeof(currency_));
    }
};
static_assert(sizeof(CMsgGCStorePurchaseInit) == 0x40, "CMsgGCStorePurchaseInit size");

// client.dll:0x1b5d70 (121 B, 0x48): bytes_data, str_data, party_id, uint_data, initiator_account_id, target_account_id, event (default k_ePlayerKicked=1)
class CMsgGCToClientPartyEvent {
public:
    enum EEvent {
        k_ePlayerKicked = 1,
    };

    virtual ~CMsgGCToClientPartyEvent();
    void* _internal_metadata_;
    HasBits1 _has_bits_;
    mutable int32_t _cached_size_;
    ArenaStringPtr bytes_data_;
    ArenaStringPtr str_data_;
    uint64_t party_id_;
    uint64_t uint_data_;
    uint32_t initiator_account_id_;
    uint32_t target_account_id_;
    int32_t event_;

    CMsgGCToClientPartyEvent() : _internal_metadata_(nullptr), _has_bits_() {
        if (this != &_CMsgGCToClientPartyEvent_default_instance_) {
            InitDefaults_CMsg();
        }
        _cached_size_ = 0;
        bytes_data_.UnsafeSetDefault(&fixed_address_empty_string);
        str_data_.UnsafeSetDefault(&fixed_address_empty_string);
        ::memset(&party_id_, 0, offsetof(CMsgGCToClientPartyEvent, target_account_id_) - offsetof(CMsgGCToClientPartyEvent, party_id_) + sizeof(target_account_id_));
        event_ = k_ePlayerKicked;
    }
};
static_assert(sizeof(CMsgGCToClientPartyEvent) == 0x48, "CMsgGCToClientPartyEvent size");

// client.dll:0x122b80 (165 B, 0x30): parties (repeated), inlined GoogleOnceInit
class CMsgGCToClientDevMMStatus {
public:
    virtual ~CMsgGCToClientDevMMStatus();
    void* _internal_metadata_;
    HasBits1 _has_bits_;
    mutable int32_t _cached_size_;
    RepeatedPtrFieldRaw parties_;

    CMsgGCToClientDevMMStatus() : _internal_metadata_(nullptr), _has_bits_(), parties_() {
        if (this != &_CMsgGCToClientDevMMStatus_default_instance_) {
            GoogleOnceInitInline(&once_InitDefaultsCMsgGCToClientDevMMStatus, &InitDefaultsCMsgGCToClientDevMMStatusImpl);
        }
        _cached_size_ = 0;
    }
};
static_assert(sizeof(CMsgGCToClientDevMMStatus) == 0x30, "CMsgGCToClientDevMMStatus size");

// client.dll:0x938840 (165 B, 0x28): name (string), value (string), inlined GoogleOnceInit
class CMsgConVarValue {
public:
    virtual ~CMsgConVarValue();
    void* _internal_metadata_;
    HasBits1 _has_bits_;
    mutable int32_t _cached_size_;
    ArenaStringPtr name_;
    ArenaStringPtr value_;

    CMsgConVarValue() : _internal_metadata_(nullptr), _has_bits_() {
        if (this != &_CMsgConVarValue_default_instance_) {
            GoogleOnceInitInline(&once_InitDefaultsCMsgConVarValue, &InitDefaultsCMsgConVarValueImpl);
        }
        _cached_size_ = 0;
        name_.UnsafeSetDefault(&fixed_address_empty_string);
        value_.UnsafeSetDefault(&fixed_address_empty_string);
    }
};
static_assert(sizeof(CMsgConVarValue) == 0x28, "CMsgConVarValue size");

namespace GCSDK {

class CProtoBufMsgMemoryPoolBase {
public:
    virtual void* Alloc() = 0;
};

template <typename T>
class CProtoBufMsgMemoryPool : public CProtoBufMsgMemoryPoolBase {
public:
    virtual void* Alloc() override {
        void* pMem = g_pMemAlloc->Alloc(sizeof(T));
        return ::new (pMem) T();
    }
};

template class CProtoBufMsgMemoryPool<CMsgGCItemEditorReservationsRequest>;
template class CProtoBufMsgMemoryPool<CMsgGCItemEditorReleaseReservationResponse>;
template class CProtoBufMsgMemoryPool<CMsgGCToClientPollFileResponse>;
template class CProtoBufMsgMemoryPool<CMsgClientToGCUnlockCrate>;
template class CProtoBufMsgMemoryPool<CMsgGCStorePurchaseInitResponse>;
template class CProtoBufMsgMemoryPool<CMsgGCToClientAcquireRegionModeInfo>;
template class CProtoBufMsgMemoryPool<CMsgGCStorePurchaseFinalizeResponse>;
template class CProtoBufMsgMemoryPool<CMsgGCItemEditorReserveItemDefResponse>;
template class CProtoBufMsgMemoryPool<CMsgUpdateItemSchema>;
template class CProtoBufMsgMemoryPool<CMsgGCStorePurchaseInit>;
template class CProtoBufMsgMemoryPool<CMsgGCToClientPartyEvent>;
template class CProtoBufMsgMemoryPool<CMsgGCToClientDevMMStatus>;
template class CProtoBufMsgMemoryPool<CMsgConVarValue>;

} // namespace GCSDK
