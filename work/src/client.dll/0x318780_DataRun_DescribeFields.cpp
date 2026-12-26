// src: public Source SDK datamap.h (datarun_t, typedescription_t), tier1/fmtstr.h (CFmtStr), tier1/utlstring.h (CUtlString);
//      str "%s(%d)", ", " @ client.dll:0x318780 (called from 0x31d27d, 0x31d361); guess: method name DescribeFields
#include "source2/predictioncopy.h"
#include "source2/tier1/fmtstr.h"
#include "source2/tier1/utlstring.h"

struct CDataRunDescribe : datarun_t {
    CUtlString DescribeFields(const CUtlVector<typedescription_t>& fields) const;
};

// client.dll:0x318780 (186 B, 3 chunks)
CUtlString CDataRunDescribe::DescribeFields(const CUtlVector<typedescription_t>& fields) const {
    CUtlString result;
    for (int i = m_nStartFlatField; i <= m_nEndFlatField; ++i) {
        const typedescription_t& field = fields[i];
        result += CFmtStr("%s(%d)", field.m_pszFieldName, field.m_nFieldSizeInBytes);
        result += ", ";
    }
    result.TrimRight(", ");
    return result;
}
