// src: CUtlRBTree<CUtlMap<const char*, CPrerequisitDescriptionHelper::Analysis_t, int>::Node_t, int>::~CUtlRBTree
//      (host.dll:0x1e4c00, server.dll:0x421a50, client.dll:0x2f7160; 270 B x 3, 3 chunks each).
// Kept in its own TU so CUtlRBTree::Purge() has a single caller and inlines into ~CUtlRBTree().
#include "source2/prerequisite_description_helper.h"
#include "source2/tier1/utldict.h"

typedef CUtlMap<const char*, CPrerequisitDescriptionHelper::Analysis_t, int> PrerequisiteAnalysisMap_t;

template PrerequisiteAnalysisMap_t::CTree::~CUtlRBTree();
