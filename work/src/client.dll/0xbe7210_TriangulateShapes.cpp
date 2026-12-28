// src: guess - all names of functions and parameters; the shapes have the names of the Source 2 schema
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/mathlib/vector_inlines.h"
#include "source2/vphysics2_shape_def.h"

static const int SPHERE_RINGS = 5;            // guess: meaning
static const int SPHERE_SEGMENTS = 12;        // guess: meaning
static const int CAPSULE_SEGMENTS = 12;       // guess: meaning
static const int CAPSULE_RINGS_PER_CAP = 2;   // guess: meaning

void TriangulateSphere(const RnSphere_t& sphere, CUtlVector<Vector>* pVertices, CUtlVector<int>* pIndices, int nRings, int nSegments); // client.dll:0xbe6c60
void TriangulateCapsule(const RnCapsule_t& capsule, CUtlVector<Vector>* pVertices, CUtlVector<int>* pIndices, int nSegments, int nRingsPerCap); // client.dll:0xbe5750
void TriangulateHull(const RnHull_t& hull, CUtlVector<Vector>* pVertices, CUtlVector<int>* pIndices, float flScale); // client.dll:0xbe5e40
void TriangulateMesh(const RnMesh_t& mesh, CUtlVector<Vector>* pVertices, CUtlVector<int>* pIndices, const Vector& vecScale); // client.dll:0xbe64c0

// client.dll:0xbe7210 (348 B): adds the triangles of all shapes to the two lists
void TriangulateShapes(const VPhysics2ShapeDef_t* pShapes, CUtlVector<Vector>* pVertices, CUtlVector<int>* pIndices)
{
    for (int i = 0; i < pShapes->m_Spheres.Count(); ++i)
        TriangulateSphere(pShapes->m_Spheres[i].m_Sphere, pVertices, pIndices, SPHERE_RINGS, SPHERE_SEGMENTS);

    for (int i = 0; i < pShapes->m_Capsules.Count(); ++i)
        TriangulateCapsule(pShapes->m_Capsules[i].m_Capsule, pVertices, pIndices, CAPSULE_SEGMENTS, CAPSULE_RINGS_PER_CAP);

    for (int i = 0; i < pShapes->m_Hulls.Count(); ++i)
        TriangulateHull(pShapes->m_Hulls[i].m_Hull, pVertices, pIndices, 1.0f);

    if (pShapes->m_Meshes.Count() > 0) {
        const Vector vecMeshScale(1.0f, 1.0f, 1.0f);
        for (int i = 0; i < pShapes->m_Meshes.Count(); ++i)
            TriangulateMesh(pShapes->m_Meshes[i].m_Mesh, pVertices, pIndices, vecMeshScale);
    }
}
