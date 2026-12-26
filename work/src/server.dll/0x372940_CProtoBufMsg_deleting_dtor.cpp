// src: RTTI GCSDK::CProtoBufMsg<CMsgGCToServerUpdateConsoleCommands> (scalar deleting destructor)
// callees: 0xb53260 = pool free (FUN_b53260), 0xb52a60 = CProtoBufMsgBase::~CProtoBufMsgBase (FUN_b52a60)
#include "dac_gcmessages_server.pb.h"

namespace GCSDK {

class CProtoBufMsgBase
{
public:
	CProtoBufMsgBase();
	virtual ~CProtoBufMsgBase();
	void *m_pHdr;
	void *m_pHdrRef;
	void *m_pReserved;
};

// Pool for protobuf bodies, owns the free-list used when a message dies.
template <typename PB_OBJECT_TYPE>
class CProtoBufMsgMemoryPool
{
public:
	void Free( PB_OBJECT_TYPE *pObj );
};

template <typename PB_OBJECT_TYPE>
class CProtoBufMsg : public CProtoBufMsgBase
{
public:
	CProtoBufMsg();
	virtual ~CProtoBufMsg();
	PB_OBJECT_TYPE *m_pBody;
	static CProtoBufMsgMemoryPool<PB_OBJECT_TYPE> *s_pPool;
};

template <typename PB_OBJECT_TYPE>
CProtoBufMsg<PB_OBJECT_TYPE>::~CProtoBufMsg()
{
	if ( m_pBody )
	{
		s_pPool->Free( m_pBody );
		m_pBody = NULL;
	}
}

template class CProtoBufMsg<CMsgGCToServerUpdateConsoleCommands>;

} // namespace GCSDK
