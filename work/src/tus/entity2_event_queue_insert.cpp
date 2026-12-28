// src: entity2/entitysystem.cpp line 0xbb7 (2999): CEntitySystemEventQueue::AddEvent(EventQueuePrioritizedEvent_t*)
//      client.dll:0xa4be00 / server.dll:0xb1da40 (633 B x2, 4 CHAININFO chunks).

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN

#include "source2/entity_event_queue.h"
#include "source2/mathlib/vector4d.h"
#include "source2/mathlib_types.h"

#define ENTITYSYSTEM_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\entity2\\entitysystem.cpp"

void CEntitySystemEventQueue::AddEvent(EventQueuePrioritizedEvent_t* pEvent) {
    m_EventQueueMutex.Lock(ENTITYSYSTEM_FILE, 0xbb7);

    EventQueuePrioritizedEvent_t* pe = &m_Events;
    while (pe->m_pNext) {
        if (pEvent->m_flFireTime < pe->m_pNext->m_flFireTime) {
            break;
        }
        pe = pe->m_pNext;
    }

    pEvent->m_pNext = pe->m_pNext;
    pEvent->m_pPrev = pe;
    pe->m_pNext = pEvent;

    if (!(pEvent->m_VariantValue.m_flags & 1)) {
        switch (pEvent->m_VariantValue.m_type) {
        case FIELD_CSTRING: {
            const char* psz = pEvent->m_VariantValue.m_pszString;
            pEvent->m_VariantValue.m_u64 = 0;
            pEvent->m_VariantValue.m_type = FIELD_CSTRING;
            if (psz) {
                int nLength = static_cast<int>(strlen(psz)) + 1;
                pEvent->m_VariantValue.m_pszString =
                    static_cast<const char*>(CVariantDefaultAllocator::Allocate(nLength));
                memcpy(pEvent->m_VariantValue.m_pData, psz, nLength);
                pEvent->m_VariantValue.m_flags |= 1;
            }
            break;
        }
        case FIELD_VECTOR2D: {
            const Vector2D* p = static_cast<const Vector2D*>(pEvent->m_VariantValue.m_pData);
            pEvent->m_VariantValue.m_u64 = 0;
            pEvent->m_VariantValue.m_type = FIELD_VECTOR2D;
            Vector2D* pDst = static_cast<Vector2D*>(CVariantDefaultAllocator::Allocate(sizeof(Vector2D)));
            pEvent->m_VariantValue.m_pData = pDst;
            pDst->x = p->x;
            pDst->y = p->y;
            pEvent->m_VariantValue.m_flags |= 1;
            break;
        }
        case FIELD_VECTOR: {
            const Vector* p = static_cast<const Vector*>(pEvent->m_VariantValue.m_pData);
            pEvent->m_VariantValue.m_u64 = 0;
            pEvent->m_VariantValue.m_type = FIELD_VECTOR;
            pEvent->m_VariantValue.m_pData = CVariantDefaultAllocator::Allocate(sizeof(Vector));
            *static_cast<Vector*>(pEvent->m_VariantValue.m_pData) = *p;
            pEvent->m_VariantValue.m_flags |= 1;
            break;
        }
        case FIELD_VECTOR4D: {
            const Vector4D* p = static_cast<const Vector4D*>(pEvent->m_VariantValue.m_pData);
            pEvent->m_VariantValue.m_u64 = 0;
            pEvent->m_VariantValue.m_type = FIELD_VECTOR4D;
            pEvent->m_VariantValue.m_pData = CVariantDefaultAllocator::Allocate(sizeof(Vector4D));
            *static_cast<Vector4D*>(pEvent->m_VariantValue.m_pData) = *p;
            pEvent->m_VariantValue.m_flags |= 1;
            break;
        }
        case FIELD_QANGLE: {
            const QAngle* p = static_cast<const QAngle*>(pEvent->m_VariantValue.m_pData);
            pEvent->m_VariantValue.m_u64 = 0;
            pEvent->m_VariantValue.m_type = FIELD_QANGLE;
            pEvent->m_VariantValue.m_pData = CVariantDefaultAllocator::Allocate(sizeof(QAngle));
            *static_cast<QAngle*>(pEvent->m_VariantValue.m_pData) = *p;
            pEvent->m_VariantValue.m_flags |= 1;
            break;
        }
        case FIELD_QUATERNION: {
            const Quaternion* p = static_cast<const Quaternion*>(pEvent->m_VariantValue.m_pData);
            pEvent->m_VariantValue.m_u64 = 0;
            pEvent->m_VariantValue.m_type = FIELD_QUATERNION;
            pEvent->m_VariantValue.m_pData = CVariantDefaultAllocator::Allocate(sizeof(Quaternion));
            *static_cast<Quaternion*>(pEvent->m_VariantValue.m_pData) = *p;
            pEvent->m_VariantValue.m_flags |= 1;
            break;
        }
        default:
            break;
        }
    }

    if (pEvent->m_pNext) {
        pEvent->m_pNext->m_pPrev = pEvent;
    }

    m_EventQueueMutex.Unlock();
}
