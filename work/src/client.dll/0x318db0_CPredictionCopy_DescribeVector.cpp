// src: str "vec[] differs (1st diff) (net %g %g %g - pred %g %g %g) delta(%g %g %g)\n", "vector", "quaternion[] differs ...", "quaternion"; public Source SDK
//      game/client/prediction.cpp CPredictionCopy::DescribeVector (here with the field and its path as arguments)
#include "source2/predictioncopy.h"
#include "source2/mathlib/vector_inlines.h"

// client.dll:0x318db0 (355 B)
void CPredictionCopy::DescribeVector(const CFieldPath* pPath, const PredictionFieldDesc_t* pField, difftype_t dt, const Vector& outValue, const Vector& inValue) {
    if (dt == DIFFERS) {
        Vector delta = outValue - inValue;
        ReportFieldsDiffer(pField, "vec[] differs (1st diff) (net %g %g %g - pred %g %g %g) delta(%g %g %g)\n",
            inValue.x, inValue.y, inValue.z, outValue.x, outValue.y, outValue.z, delta.x, delta.y, delta.z);
    }
    DescribeFields(pPath, pField, dt, "vector", "%g %g %g", outValue.x, outValue.y, outValue.z);
}

// client.dll:0x318f20 (470 B)
void CPredictionCopy::DescribeQuaternion(const CFieldPath* pPath, const PredictionFieldDesc_t* pField, difftype_t dt, const Quaternion& outValue, const Quaternion& inValue) {
    if (dt == DIFFERS) {
        Quaternion delta;
        delta.x = outValue.x - inValue.x;
        delta.y = outValue.y - inValue.y;
        delta.z = outValue.z - inValue.z;
        delta.w = outValue.w - inValue.w;
        ReportFieldsDiffer(pField, "quaternion[] differs (1st diff) (net %g %g %g %g - pred %g %g %g %g) delta(%g %g %g %g)\n",
            inValue.x, inValue.y, inValue.z, inValue.w, outValue.x, outValue.y, outValue.z, outValue.w,
            delta.x, delta.y, delta.z, delta.w);
    }
    DescribeFields(pPath, pField, dt, "quaternion", "%g %g %g %g", outValue.x, outValue.y, outValue.z, outValue.w);
}

// client.dll:0x3193a0 (443 B)
void CPredictionCopy::DescribeVector(const CFieldPath* pPath, const PredictionFieldDesc_t* pField, difftype_t dt, const CNetworkOriginCellCoordQuantizedVector& outValue, const CNetworkOriginCellCoordQuantizedVector& inValue) {
    Vector outVector = outValue.m_vecValue;
    Vector inVector = inValue.m_vecValue;
    if (dt == DIFFERS) {
        Vector delta = outVector - inVector;
        ReportFieldsDiffer(pField, "vec[] differs (1st diff) (net %g %g %g - pred %g %g %g) delta(%g %g %g)\n",
            inVector.x, inVector.y, inVector.z, outVector.x, outVector.y, outVector.z, delta.x, delta.y, delta.z);
    }
    DescribeFields(pPath, pField, dt, "vector", "%g %g %g", outVector.x, outVector.y, outVector.z);
}
