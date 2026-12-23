#include "Slayer\Standard\TXMLPropertyFormatter.h"
#include "StdGlobalMeshProperties.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "../Tools/HavokTools/SurfaceOptions.h"
#include "StdSimple.h"
#include "StdMathTrig.h"
#include <limits.h>
#include <math.h>
// include: c:\slayer\PC








// Reads or writes an attachment point: its name, its bone, and its offset and rotation.
void TMeshAttachmentInfo::TAttachment::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efc590
{
	f.XML_Attr("name", m_name);
	f.XML_Attr("boneName", m_boneName);
	f.XML_Element("vector3", m_translation, "Translation", "id");
	f.XML_Element("quat", m_rotation, "Rotation", "id");
}


// Reads or writes the list of attachment points.
void TMeshAttachmentInfo::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efc610
{
	f.XML_ElementList("Attachment", m_attachmentPoints, INT_MAX);
}


// Reads or writes a capsule: its name, bone, radius, two user values and both end points.
void TMeshCapsuleInfo::TCapsule::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efc650
{
	f.XML_Attr("name", m_name);
	f.XML_Attr("boneName", m_boneName);
	f.XML_Attr("radius", m_radius);
	f.XML_Attr("opt1", m_userData1);
	f.XML_Attr("opt2", m_userData2);
	f.XML_Element("vector3", m_endPoint1, "EndPoint1", "id");
	f.XML_Element("vector3", m_endPoint2, "EndPoint2", "id");
}


// Reads or writes the list of capsules.
void TMeshCapsuleInfo::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efc700
{
	f.XML_ElementList("Capsule", m_capsules, INT_MAX);
}


// Reads or writes what all bounds share: the name and the file.
void TMeshBoundInfo::TBound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efc740 // The shared XML formatter helpers leave different inline stack reservations.
{
	f.XML_Attr("Name", m_name);
	f.XML_Attr("File", m_dstFile);
}
// Reads or writes the bound's name. The file name is not part of the binary form.
void TMeshBoundInfo::TBound::Binary_Serialize(TArchive& archive) // FUNCTION: SHH 0x10efc780
{
	archive << m_name;
}


// Reads or writes a bounding sphere: the shared data, the radius and the centre offset.
void TMeshBoundInfo::TSphere::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efc7a0
{
	TBound::XML_Serialize(f);
	f.XML_Attr("radius", m_radius);
	f.XML_Element("vector3", m_offset, "Offset", "id");
}
// Reads or writes a bounding sphere in binary form: name, radius and offset.
void TMeshBoundInfo::TSphere::Binary_Serialize(TArchive& archive) // FUNCTION: SHH 0x10efc800
{
	TBound::Binary_Serialize(archive);
	archive << m_radius;
	archive << m_offset;
}


// Reads or writes a bounding capsule: the shared data, the radius and both end points.
void TMeshBoundInfo::TCapsule::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efc840
{
	TBound::XML_Serialize(f);
	f.XML_Attr("radius", m_radius);
	f.XML_Element("vector3", m_endPoint1, "EndPoint1", "id");
	f.XML_Element("vector3", m_endPoint2, "EndPoint2", "id");
}
// Reads or writes a bounding capsule in binary form: name, radius and end points.
void TMeshBoundInfo::TCapsule::Binary_Serialize(TArchive& archive) // FUNCTION: SHH 0x10efc8d0
{
	TBound::Binary_Serialize(archive);
	archive << m_radius;
	archive << m_endPoint1;
	archive << m_endPoint2;
}


// Reads or writes a bounding cylinder: the shared data, radius, height, offset and rotation.
void TMeshBoundInfo::TCylinder::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efc930
{
	TBound::XML_Serialize(f);
	f.XML_Attr("radius", m_radius);
	f.XML_Attr("height", m_height);
	f.XML_Element("vector3", m_offset, "Offset", "id");
	f.XML_Element("quat", m_transform, "Transform", "id");
}
// Reads or writes a bounding cylinder in binary form: name, radius, height, offset and rotation.
void TMeshBoundInfo::TCylinder::Binary_Serialize(TArchive& archive) // FUNCTION: SHH 0x10efc9c0
{
	TBound::Binary_Serialize(archive);
	archive << m_radius;
	archive << m_height;
	archive << m_offset;
	archive << m_transform;
}


// Reads or writes a bounding box: the shared data, offset, full side lengths and rotation.
void TMeshBoundInfo::TBox::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efca30
{
	TBound::XML_Serialize(f);
	f.XML_Element("vector3", m_offset, "Offset", "id");
	f.XML_Element("vector3", m_dims, "Dims", "id");
	f.XML_Element("quat", m_transform, "Transform", "id");
}
// Reads or writes a bounding box in binary form: name, offset, side lengths and rotation.
void TMeshBoundInfo::TBox::Binary_Serialize(TArchive& archive) // FUNCTION: SHH 0x10efcab0
{
	TBound::Binary_Serialize(archive);
	archive << m_offset;
	archive << m_dims;
	archive << m_transform;
}


// Reads or writes only the shared data. The triangles of a collision mesh are not stored in XML.
void TMeshBoundInfo::TMesh::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efcb10
{
	TBound::XML_Serialize(f);
}
// Reads or writes a collision mesh, then removes triangles with an area below 0.5 square units.
void TMeshBoundInfo::TMesh::Binary_Serialize(TArchive& archive) // FUNCTION: SHH 0x10efcb30
{
	TBound::Binary_Serialize(archive);
	archive << m_vertices;
	archive << m_indices;

	const TVectorP* pVerts = reinterpret_cast<const TVectorP*>(m_vertices.Data());
	for (int i = m_indices.Length() - 3; i >= 0; i -= 3)
	{
		const TVectorP& v1 = pVerts[m_indices[i]];
		const TVectorP& v2 = pVerts[m_indices[i + 1]];
		const TVectorP& v3 = pVerts[m_indices[i + 2]];
		float area = TVector((v2 - v1) % (v2 - v3)).Length() / 2.0;
		if (area < 0.5f)
		{
			m_indices.Remove(i);
			m_indices.Remove(i);
			m_indices.Remove(i);
			Log(TString("Removing degenerate triangle (index %d) from mesh %s", i, archive.GetName()));
		}
	}
}







// Reads or writes only the shared data. The points of a convex hull are not stored in XML.
void TMeshBoundInfo::THull::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efcf80
{
	TBound::XML_Serialize(f);
}
// Reads or writes a convex hull in binary form: its name and its points.
void TMeshBoundInfo::THull::Binary_Serialize(TArchive& archive) // FUNCTION: SHH 0x10efcfa0
{
	TBound::Binary_Serialize(archive);
	archive << m_vertices;
}


// Reads or writes the lists of spheres, cylinders, boxes and capsules. Meshes and hulls are left out.
void TMeshBoundInfo::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efcfd0
{
	f.XML_ElementList("Sphere", m_boundingSpheres, INT_MAX);
	f.XML_ElementList("Cylinder", m_boundingCylinders, INT_MAX);
	f.XML_ElementList("Box", m_boundingBoxes, INT_MAX);
	f.XML_ElementList("Capsule", m_boundingCapsules, INT_MAX);
}
// Reads or writes the spheres, cylinders, boxes, capsules and meshes in binary form. Hulls are left out.
void TMeshBoundInfo::Binary_Serialize(TArchive& archive) // FUNCTION: SHH 0x10efd060
{
	archive << m_boundingSpheres;
	archive << m_boundingCylinders;
	archive << m_boundingBoxes;
	archive << m_boundingCapsules;
	archive << m_boundingMeshes;
}


// Returns the eight corners of the box after its own rotation and offset, and after an additional transform if
// one is given.
void TMeshBoundInfo::TBox::QueryBoundBoxPoints(TVector dst[8], const TMatrix4* pAdditionalTransform) const // FUNCTION: SHH 0x10efd0d0
{
	TVector src[8];
	TVector minv(-m_dims.x * 0.5, -m_dims.y * 0.5, -m_dims.z * 0.5);
	TVector maxv = minv + m_dims;
	src[0].Set(minv.x, minv.y, minv.z);
	src[1].Set(minv.x, minv.y, maxv.z);
	src[2].Set(minv.x, maxv.y, minv.z);
	src[3].Set(minv.x, maxv.y, maxv.z);
	src[4].Set(maxv.x, minv.y, minv.z);
	src[5].Set(maxv.x, minv.y, maxv.z);
	src[6].Set(maxv.x, maxv.y, minv.z);
	src[7].Set(maxv.x, maxv.y, maxv.z);
	TMatrix4 transform;
	m_transform.MakeMatrix(transform);
	transform.rl = m_offset;
	if (pAdditionalTransform)
	{
		TMatrix4 fullMatrix = transform * *pAdditionalTransform;
		Matrix4TransformList(dst, &fullMatrix, src, 8, sizeof(TVector));
	}
	else
		Matrix4TransformList(dst, &transform, src, 8, sizeof(TVector));
}







// Moves a sphere by a transform and scales its radius. The scale is measured along the (1, 1, 1) diagonal, so
// uneven scaling gives an approximate radius.
void TMeshBoundInfo::TSphere::Transform(TSphere& dst, const TSphere& src, const TMatrix4& transform) // FUNCTION: SHH 0x10efd6c0
{
	TVector test_in = Normal(TVector(1.0f, 1.0f, 1.0f));
	TVector test_out;
	Matrix3Transform(&test_out, transform.Get_Matrix3(), &test_in);

	dst.m_offset = transform * src.m_offset;
	dst.m_radius = test_out.Length() * src.m_radius;
}


// Fits an upright cylinder around a transformed one: the more it tilts, the wider it gets, and it is never
// lower than its radius. The probe vector is not of unit length, so the radius also grows by a factor of 1.73.
void TMeshBoundInfo::TCylinder::Transform(TCylinder& dst, const TCylinder& src, const TMatrix4& transform) // FUNCTION: SHH 0x10efd790
{
	TVector src_p1(src.m_offset);
	TVector src_p2 = src_p1 + TVector(0.0f, src.m_height, 0.0f);
	TVector dst_p1 = transform * src_p1;
	TVector dst_p2 = transform * src_p2;
	TVector scaleV;
	transform.Get_Matrix3()->RetrieveScale(&scaleV);
	float scale = pow(scaleV.x * scaleV.y * scaleV.z, 1.0f / 3.0f);
	dst.m_height = MAbs(dst_p2.y - dst_p1.y);
	dst.m_offset = (dst_p1 + dst_p2) * 0.5f - TVector(0.0f, dst.m_height * 0.5 * scale, 0.0f);
	TVector horizDelta = dst_p2 - dst_p1;
	horizDelta.y = 0.0f;
	TVector test_in(1.0f, 1.0f, 1.0f);
	TVector test_out;
	Matrix3Transform(&test_out, transform.Get_Matrix3(), &test_in);
	dst.m_radius = horizDelta.Length() * 0.5 + test_out.Length() * src.m_radius;
	if (dst.m_height < dst.m_radius)
	{
		dst.m_offset -= TVector(0.0f, (dst.m_radius - dst.m_height) * 0.5, 0.0f);
		dst.m_height += dst.m_radius - dst.m_height;
	}
}




// Transforms the eight corners of a box.
void TMeshBoundInfo::TBox::Transform(TVector* dst, const TVector* src, const TMatrix4& transform) // FUNCTION: SHH 0x10efdba0
{
	Matrix4TransformList(dst, &transform, src, 8, sizeof(TVector));
}
// Returns the index of a vertex in the list, and adds the vertex first if it is not there yet.
inline int GetIndex(const TVector& v, TArray<float>& verts) // FUNCTION: SHH 0x10efec80
{
	for (int i = 0; i < verts.Length() / 3; ++i)
	{
		float x = verts[i * 3];
		float y = verts[i * 3 + 1];
		float z = verts[i * 3 + 2];
		if (v.x == x && v.y == y && v.z == z)
			return i;
	}
	int index = verts.Add(v.x) / 3;
	verts.Add(v.y);
	verts.Add(v.z);
	return index;
}




// Builds a collision mesh from a triangle list, using only the triangles whose surface options mark them as
// collision. Equal vertices are shared, triangles without area are dropped, and each kept triangle remembers
// its physics material.
void TMeshBoundInfo::TMesh::BuildMeshBound(TMesh& output, const TArray<TVector>& input, TArray<TSurfaceOptions>& surfaceIn) // FUNCTION: SHH 0x10efdbc0
{
	TArray<float>& outputVerts = output.m_vertices;
	TArray<unsigned short>& outputIndices = output.m_indices;
	outputVerts.Clear();
	outputIndices.Clear();
	for (int i = 0; i < surfaceIn.Length(); ++i)
	{

		if (surfaceIn[i].IsCollisionMesh())
		{

			{



				TVector side1 = input[3 * i] - input[3 * i + 1];

				TVector side2 = input[3 * i] - input[3 * i + 2];

				TVector cross = side1 % side2;


				TVector side1b = input[3 * i + 1] - input[3 * i];

				TVector side2b = input[3 * i + 1] - input[3 * i + 2];

				TVector crossb = side1b % side2b;

				float area = cross.LengthSquared();
				float areab = crossb.LengthSquared();
				if (area < 1.0e-7f || areab < 1.0e-7f)
				{

					Log(TString("Removing Degenerate Triangle"));
					continue;
				}
			}


			{

				TVector Q = input[3 * i] - input[3 * i + 1];

				TVector R = input[3 * i + 2] - input[3 * i + 1];

				const float QQ = Q ^ Q;
				const float RR = R ^ R;
				const float QR = Q ^ R;

				float QQRR = QQ * RR;
				float QRQR = QR * QR;
				float Det = QQRR - QRQR;

				if (Det == 0.0f)
				{

					Log(TString("Removing Degenerate Triangle"));
					continue;
				}
			}


			outputIndices.Add(static_cast<unsigned short>(GetIndex(input[3 * i], outputVerts)));
			outputIndices.Add(static_cast<unsigned short>(GetIndex(input[3 * i + 1], outputVerts)));
			outputIndices.Add(static_cast<unsigned short>(GetIndex(input[3 * i + 2], outputVerts)));

			TFaceInformation face;
			face.m_faceHvkMaterial = surfaceIn.At(i).m_surfSelection;
			output.m_faces.Add(face);
		}
	}
}




// FUNCTION: SHH 0x10efe390 static ValidateName

// Compiler-generated in this object:
// FUNCTION: SHH 0x10efedd0 ??1TFaceInformation@TMeshBoundInfo@@QAE@XZ
// FUNCTION: SHH 0x10f00fa0 ??1TBound@TMeshBoundInfo@@QAE@XZ
// FUNCTION: SHH 0x10f011a0 ??_G?$TArray@UTFaceInformation@TMeshBoundInfo@@@@UAEPAXI@Z
// FUNCTION: SHH 0x10f012e0 ??1TSphere@TMeshBoundInfo@@QAE@XZ
// FUNCTION: SHH 0x10f01350 ??1TCylinder@TMeshBoundInfo@@QAE@XZ
// FUNCTION: SHH 0x10f013c0 ??1TBox@TMeshBoundInfo@@QAE@XZ
// FUNCTION: SHH 0x10f01430 ??1TCapsule@TMeshBoundInfo@@QAE@XZ
// FUNCTION: SHH 0x10f014a0 ??1TMesh@TMeshBoundInfo@@QAE@XZ // The generated destructor differs in cleanup or unwind code.
// FUNCTION: SHH 0x10f04380 ??0TSphere@TMeshBoundInfo@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10f044c0 ??0TCylinder@TMeshBoundInfo@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10f04610 ??0TBox@TMeshBoundInfo@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10f04780 ??0TCapsule@TMeshBoundInfo@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10f04940 ??0TMesh@TMeshBoundInfo@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10f04ae0 ??1TCapsule@TMeshCapsuleInfo@@QAE@XZ
// FUNCTION: SHH 0x10f06110 ??0TCapsule@TMeshCapsuleInfo@@QAE@ABU01@@Z
// FUNCTION: SHH 0x10f06220 ??4TSphere@TMeshBoundInfo@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x10f062d0 ??4TCylinder@TMeshBoundInfo@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x10f06390 ??4TBox@TMeshBoundInfo@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x10f06450 ??4TCapsule@TMeshBoundInfo@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x10f06550 ??4TMesh@TMeshBoundInfo@@QAEAAU01@ABU01@@Z
// FUNCTION: SHH 0x10f07fe0 ??4TCapsule@TMeshCapsuleInfo@@QAEAAU01@ABU01@@Z

// FUNCTION: SHH 0x10efee30 ?Clear@?$TArray@M@@QAEXXZ
// FUNCTION: SHH 0x10efeeb0 ?Remove@?$TArray@G@@QAE_NH@Z
// FUNCTION: SHH 0x10efef20 ?Add@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAEHABUTFaceInformation@TMeshBoundInfo@@@Z
// FUNCTION: SHH 0x10eff1b0 ??$XML_ElementList@UTAttachment@TMeshAttachmentInfo@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAttachment@TMeshAttachmentInfo@@@@H@Z // The list dispatch reserves 128 fewer stack bytes than retail for the reader branches.
// FUNCTION: SHH 0x10eff3b0 ??$XML_ElementList@UTCapsule@TMeshCapsuleInfo@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCapsule@TMeshCapsuleInfo@@@@H@Z // The list dispatch reserves 160 fewer stack bytes than retail for the reader branches.
// FUNCTION: SHH 0x10eff5b0 ??$?6G@@YAAAUTArchive@@AAU0@AAU?$TArray@G@@@Z
// FUNCTION: SHH 0x10eff6f0 ??$XML_ElementList@UTSphere@TMeshBoundInfo@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSphere@TMeshBoundInfo@@@@H@Z // The list dispatch reserves 128 fewer stack bytes than retail for the reader branches.
// FUNCTION: SHH 0x10eff8f0 ??$XML_ElementList@UTCylinder@TMeshBoundInfo@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCylinder@TMeshBoundInfo@@@@H@Z // The list dispatch reserves 128 fewer stack bytes than retail for the reader branches.
// FUNCTION: SHH 0x10effaf0 ??$XML_ElementList@UTBox@TMeshBoundInfo@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTBox@TMeshBoundInfo@@@@H@Z // The list dispatch reserves 160 fewer stack bytes than retail for the reader branches.
// FUNCTION: SHH 0x10effcf0 ??$XML_ElementList@UTCapsule@TMeshBoundInfo@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCapsule@TMeshBoundInfo@@@@H@Z // The list dispatch reserves 192 fewer stack bytes than retail for the reader branches.
// FUNCTION: SHH 0x10effef0 ??$?6UTSphere@TMeshBoundInfo@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTSphere@TMeshBoundInfo@@@@@Z
// FUNCTION: SHH 0x10f000b0 ??0TSphere@TMeshBoundInfo@@QAE@XZ
// FUNCTION: SHH 0x10f001f0 ?GetType@TSphere@TMeshBoundInfo@@UBE?AW4TBoundType@2@XZ
// FUNCTION: SHH 0x10f00200 ??$?6UTCylinder@TMeshBoundInfo@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTCylinder@TMeshBoundInfo@@@@@Z
// FUNCTION: SHH 0x10f003c0 ??0TCylinder@TMeshBoundInfo@@QAE@XZ
// FUNCTION: SHH 0x10f00520 ?GetType@TCylinder@TMeshBoundInfo@@UBE?AW4TBoundType@2@XZ
// FUNCTION: SHH 0x10f00540 ??$?6UTBox@TMeshBoundInfo@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTBox@TMeshBoundInfo@@@@@Z
// FUNCTION: SHH 0x10f00700 ??0TBox@TMeshBoundInfo@@QAE@XZ
// FUNCTION: SHH 0x10f00870 ?GetType@TBox@TMeshBoundInfo@@UBE?AW4TBoundType@2@XZ
// FUNCTION: SHH 0x10f00890 ??$?6UTCapsule@TMeshBoundInfo@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTCapsule@TMeshBoundInfo@@@@@Z
// FUNCTION: SHH 0x10f00a70 ??0TCapsule@TMeshBoundInfo@@QAE@XZ
// FUNCTION: SHH 0x10f00c40 ?GetType@TCapsule@TMeshBoundInfo@@UBE?AW4TBoundType@2@XZ
// FUNCTION: SHH 0x10f00c60 ??$?6UTMesh@TMeshBoundInfo@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTMesh@TMeshBoundInfo@@@@@Z
// FUNCTION: SHH 0x10f00e10 ??0TMesh@TMeshBoundInfo@@QAE@XZ
// FUNCTION: SHH 0x10f00f80 ?GetType@TMesh@TMeshBoundInfo@@UBE?AW4TBoundType@2@XZ
// FUNCTION: SHH 0x10f01010 ??0?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAE@XZ
// FUNCTION: SHH 0x10f01090 ?OnHeapSwitch@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10f010d0 ?OnHeapReset@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@UAEXXZ
// FUNCTION: SHH 0x10f011e0 ??1?$TArray@UTFaceInformation@TMeshBoundInfo@@@@UAE@XZ
// FUNCTION: SHH 0x10f01540 ??0?$TArray@_N@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10f01610 ?Expand@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x10f016b0 ?MoveToNewBuffer@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@AAEXXZ
// FUNCTION: SHH 0x10f01730 ??$Destroy@PAUTFaceInformation@TMeshBoundInfo@@@opt@@YAXPAUTFaceInformation@TMeshBoundInfo@@0@Z
// FUNCTION: SHH 0x10f017e0 ?SetLength@?$TArray@UTSphere@TMeshBoundInfo@@@@QAEXHABUTSphere@TMeshBoundInfo@@@Z
// FUNCTION: SHH 0x10f01920 ?SetLength@?$TArray@UTCylinder@TMeshBoundInfo@@@@QAEXHABUTCylinder@TMeshBoundInfo@@@Z
// FUNCTION: SHH 0x10f01a60 ?SetLength@?$TArray@UTBox@TMeshBoundInfo@@@@QAEXHABUTBox@TMeshBoundInfo@@@Z
// FUNCTION: SHH 0x10f01ba0 ?SetLength@?$TArray@UTCapsule@TMeshBoundInfo@@@@QAEXHABUTCapsule@TMeshBoundInfo@@@Z
// FUNCTION: SHH 0x10f01ce0 ?SetLength@?$TArray@UTMesh@TMeshBoundInfo@@@@QAEXHABUTMesh@TMeshBoundInfo@@@Z
// FUNCTION: SHH 0x10f01e30 ??$XML_ElementList@UTAttachment@TMeshAttachmentInfo@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAttachment@TMeshAttachmentInfo@@@@H@Z // The shared text reader builds a different child traversal and item temporary.
// FUNCTION: SHH 0x10f02010 ??$XML_ElementList@UTAttachment@TMeshAttachmentInfo@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAttachment@TMeshAttachmentInfo@@@@H@Z // The shared binary reader emits different list resize and loop code.
// FUNCTION: SHH 0x10f02170 ??$XML_ElementList@UTAttachment@TMeshAttachmentInfo@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAttachment@TMeshAttachmentInfo@@@@H@Z // The shared text writer emits different node creation and cleanup.
// FUNCTION: SHH 0x10f02340 ??$XML_ElementList@UTCapsule@TMeshCapsuleInfo@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCapsule@TMeshCapsuleInfo@@@@H@Z // The shared text reader builds a different child traversal and item temporary.
// FUNCTION: SHH 0x10f02540 ??0TCapsule@TMeshCapsuleInfo@@QAE@XZ
// FUNCTION: SHH 0x10f02670 ??$XML_ElementList@UTCapsule@TMeshCapsuleInfo@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCapsule@TMeshCapsuleInfo@@@@H@Z // The shared binary reader emits different list resize and loop code.
// FUNCTION: SHH 0x10f027d0 ??$XML_ElementList@UTCapsule@TMeshCapsuleInfo@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCapsule@TMeshCapsuleInfo@@@@H@Z // The shared text writer emits different node creation and cleanup.
// FUNCTION: SHH 0x10f029a0 ??$WriteArrayHeader@G@detail@@YAXAAUTArchive@@ABU?$TArray@G@@@Z
// FUNCTION: SHH 0x10f02a60 ??$XML_ElementList@UTSphere@TMeshBoundInfo@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSphere@TMeshBoundInfo@@@@H@Z // The shared text reader builds a different child traversal and item temporary.
// FUNCTION: SHH 0x10f02c50 ??$XML_ElementList@UTSphere@TMeshBoundInfo@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSphere@TMeshBoundInfo@@@@H@Z // The shared binary reader emits different list resize and loop code.
// FUNCTION: SHH 0x10f02dc0 ??$XML_ElementList@UTSphere@TMeshBoundInfo@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSphere@TMeshBoundInfo@@@@H@Z // The shared text writer emits different node creation and cleanup.
// FUNCTION: SHH 0x10f02f90 ??$XML_ElementList@UTCylinder@TMeshBoundInfo@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCylinder@TMeshBoundInfo@@@@H@Z // The shared text reader builds a different child traversal and item temporary.
// FUNCTION: SHH 0x10f03180 ??$XML_ElementList@UTCylinder@TMeshBoundInfo@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCylinder@TMeshBoundInfo@@@@H@Z // The shared binary reader emits different list resize and loop code.
// FUNCTION: SHH 0x10f032f0 ??$XML_ElementList@UTCylinder@TMeshBoundInfo@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCylinder@TMeshBoundInfo@@@@H@Z // The shared text writer emits different node creation and cleanup.
// FUNCTION: SHH 0x10f034c0 ??$XML_ElementList@UTBox@TMeshBoundInfo@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBox@TMeshBoundInfo@@@@H@Z // The shared text reader builds a different child traversal and item temporary.
// FUNCTION: SHH 0x10f036d0 ??$XML_ElementList@UTBox@TMeshBoundInfo@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBox@TMeshBoundInfo@@@@H@Z // The shared binary reader emits different list resize and loop code.
// FUNCTION: SHH 0x10f03840 ??$XML_ElementList@UTBox@TMeshBoundInfo@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBox@TMeshBoundInfo@@@@H@Z // The shared text writer emits different node creation and cleanup.
// FUNCTION: SHH 0x10f03a10 ??$XML_ElementList@UTCapsule@TMeshBoundInfo@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCapsule@TMeshBoundInfo@@@@H@Z // The shared text reader builds a different child traversal and item temporary.
// FUNCTION: SHH 0x10f03c60 ??$XML_ElementList@UTCapsule@TMeshBoundInfo@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCapsule@TMeshBoundInfo@@@@H@Z // The shared binary reader emits different list resize and loop code.
// FUNCTION: SHH 0x10f03df0 ??$XML_ElementList@UTCapsule@TMeshBoundInfo@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCapsule@TMeshBoundInfo@@@@H@Z // The shared text writer emits different node creation and cleanup.
// FUNCTION: SHH 0x10f03fc0 ??$WriteArrayHeader@UTSphere@TMeshBoundInfo@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTSphere@TMeshBoundInfo@@@@@Z
// FUNCTION: SHH 0x10f04080 ??$WriteArrayHeader@UTCylinder@TMeshBoundInfo@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTCylinder@TMeshBoundInfo@@@@@Z
// FUNCTION: SHH 0x10f04140 ??$WriteArrayHeader@UTBox@TMeshBoundInfo@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTBox@TMeshBoundInfo@@@@@Z
// FUNCTION: SHH 0x10f04200 ??$WriteArrayHeader@UTCapsule@TMeshBoundInfo@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTCapsule@TMeshBoundInfo@@@@@Z
// FUNCTION: SHH 0x10f042c0 ??$WriteArrayHeader@UTMesh@TMeshBoundInfo@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTMesh@TMeshBoundInfo@@@@@Z
// FUNCTION: SHH 0x10f04b40 ?SetLength@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAEXHABUTAttachment@TMeshAttachmentInfo@@@Z
// FUNCTION: SHH 0x10f04c80 ?SetLength@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@QAEXHABUTCapsule@TMeshCapsuleInfo@@@Z
// FUNCTION: SHH 0x10f04dc0 ??0?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAE@ABU0@@Z
// FUNCTION: SHH 0x10f04e90 ?SetAllocLength@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x10f05040 ?Allocate@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@CAPAUTFaceInformation@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x10f05090 ??$UninitializedCopy@PAUTFaceInformation@TMeshBoundInfo@@PAU12@@opt@@YAXPAUTFaceInformation@TMeshBoundInfo@@00@Z
// FUNCTION: SHH 0x10f05170 ?At@?$TArray@UTSphere@TMeshBoundInfo@@@@QAEAAUTSphere@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x10f05260 ?Erase@?$TArray@UTSphere@TMeshBoundInfo@@@@QAEXPAUTSphere@TMeshBoundInfo@@0@Z
// FUNCTION: SHH 0x10f05340 ??$Destroy@PAUTSphere@TMeshBoundInfo@@@opt@@YAXPAUTSphere@TMeshBoundInfo@@0@Z
// FUNCTION: SHH 0x10f053f0 ?Expand@?$TArray@UTSphere@TMeshBoundInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x10f05490 ?At@?$TArray@UTCylinder@TMeshBoundInfo@@@@QAEAAUTCylinder@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x10f05580 ?Erase@?$TArray@UTCylinder@TMeshBoundInfo@@@@QAEXPAUTCylinder@TMeshBoundInfo@@0@Z
// FUNCTION: SHH 0x10f05660 ??$Destroy@PAUTCylinder@TMeshBoundInfo@@@opt@@YAXPAUTCylinder@TMeshBoundInfo@@0@Z
// FUNCTION: SHH 0x10f05710 ?Expand@?$TArray@UTCylinder@TMeshBoundInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x10f057b0 ?At@?$TArray@UTBox@TMeshBoundInfo@@@@QAEAAUTBox@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x10f058a0 ?Erase@?$TArray@UTBox@TMeshBoundInfo@@@@QAEXPAUTBox@TMeshBoundInfo@@0@Z
// FUNCTION: SHH 0x10f05990 ??$Destroy@PAUTBox@TMeshBoundInfo@@@opt@@YAXPAUTBox@TMeshBoundInfo@@0@Z
// FUNCTION: SHH 0x10f05a40 ?Expand@?$TArray@UTBox@TMeshBoundInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x10f05ae0 ?At@?$TArray@UTCapsule@TMeshBoundInfo@@@@QAEAAUTCapsule@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x10f05bd0 ?Erase@?$TArray@UTCapsule@TMeshBoundInfo@@@@QAEXPAUTCapsule@TMeshBoundInfo@@0@Z
// FUNCTION: SHH 0x10f05cc0 ??$Destroy@PAUTCapsule@TMeshBoundInfo@@@opt@@YAXPAUTCapsule@TMeshBoundInfo@@0@Z
// FUNCTION: SHH 0x10f05d70 ?Expand@?$TArray@UTCapsule@TMeshBoundInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x10f05e10 ?At@?$TArray@UTMesh@TMeshBoundInfo@@@@QAEAAUTMesh@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x10f05f10 ?Erase@?$TArray@UTMesh@TMeshBoundInfo@@@@QAEXPAUTMesh@TMeshBoundInfo@@0@Z // The shared removal differs in iterator and erase code.
// FUNCTION: SHH 0x10f06010 ??$Destroy@PAUTMesh@TMeshBoundInfo@@@opt@@YAXPAUTMesh@TMeshBoundInfo@@0@Z // The shared sequence optimizer emits a different copy or destruction loop.
// FUNCTION: SHH 0x10f06070 ?Expand@?$TArray@UTMesh@TMeshBoundInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x10f06640 ?Add@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@QAEHABUTCapsule@TMeshCapsuleInfo@@@Z
// FUNCTION: SHH 0x10f068b0 ?Erase@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@QAEXPAUTCapsule@TMeshCapsuleInfo@@0@Z
// FUNCTION: SHH 0x10f069a0 ?SetAllocLength@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@QAEXH@Z // The shared reallocation differs in its frame and copy path.
// FUNCTION: SHH 0x10f06b10 ?Expand@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@AAEXH@Z
// FUNCTION: SHH 0x10f06bb0 ??4?$TArray@M@@QAEAAU0@ABU0@@Z // The assignment differs in its array copy and temporary expansion.
// FUNCTION: SHH 0x10f06c90 ??4?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAEAAU0@ABU0@@Z // The assignment differs in its array copy and temporary expansion.
// FUNCTION: SHH 0x10f06d70 ?Add@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAEXABU1@@Z // The shared insertion differs in its copy and expansion path.
// FUNCTION: SHH 0x10f06e00 ?Erase@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAEXPAUTFaceInformation@TMeshBoundInfo@@0@Z
// FUNCTION: SHH 0x10f06f00 ?Add@?$TArray@UTSphere@TMeshBoundInfo@@@@QAEHABUTSphere@TMeshBoundInfo@@@Z
// FUNCTION: SHH 0x10f07150 ?SetAllocLength@?$TArray@UTSphere@TMeshBoundInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x10f072c0 ?Add@?$TArray@UTCylinder@TMeshBoundInfo@@@@QAEHABUTCylinder@TMeshBoundInfo@@@Z
// FUNCTION: SHH 0x10f07510 ?SetAllocLength@?$TArray@UTCylinder@TMeshBoundInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x10f07680 ?Add@?$TArray@UTBox@TMeshBoundInfo@@@@QAEHABUTBox@TMeshBoundInfo@@@Z
// FUNCTION: SHH 0x10f07900 ?SetAllocLength@?$TArray@UTBox@TMeshBoundInfo@@@@QAEXH@Z // The shared reallocation differs in its frame and copy path.
// FUNCTION: SHH 0x10f07a70 ?Add@?$TArray@UTCapsule@TMeshBoundInfo@@@@QAEHABUTCapsule@TMeshBoundInfo@@@Z
// FUNCTION: SHH 0x10f07cf0 ?SetAllocLength@?$TArray@UTCapsule@TMeshBoundInfo@@@@QAEXH@Z // The shared reallocation differs in its frame and copy path.
// FUNCTION: SHH 0x10f07e60 ?SetAllocLength@?$TArray@UTMesh@TMeshBoundInfo@@@@QAEXH@Z
// FUNCTION: SHH 0x10f080a0 ?Allocate@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@CAPAUTCapsule@TMeshCapsuleInfo@@H@Z
// FUNCTION: SHH 0x10f080f0 ?MoveToNewBuffer@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@AAEXXZ
// FUNCTION: SHH 0x10f08170 ??$UninitializedCopy@PAUTCapsule@TMeshCapsuleInfo@@PAU12@@opt@@YAXPAUTCapsule@TMeshCapsuleInfo@@00@Z
// FUNCTION: SHH 0x10f08230 ?Reset@?$TArray@M@@QAEXXZ
// FUNCTION: SHH 0x10f082e0 ?Reset@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAEXXZ
// FUNCTION: SHH 0x10f083a0 ??$Add@PBUTFaceInformation@TMeshBoundInfo@@@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAEXPBUTFaceInformation@TMeshBoundInfo@@0@Z
// FUNCTION: SHH 0x10f083e0 ??$MoveOpt@PAUTFaceInformation@TMeshBoundInfo@@PAU12@@detail@opt@@YAXPAUTFaceInformation@TMeshBoundInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10f084f0 ?Allocate@?$TArray@UTSphere@TMeshBoundInfo@@@@CAPAUTSphere@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x10f08540 ?MoveToNewBuffer@?$TArray@UTSphere@TMeshBoundInfo@@@@AAEXXZ
// FUNCTION: SHH 0x10f085c0 ??$UninitializedCopy@PAUTSphere@TMeshBoundInfo@@PAU12@@opt@@YAXPAUTSphere@TMeshBoundInfo@@00@Z
// FUNCTION: SHH 0x10f08680 ?Allocate@?$TArray@UTCylinder@TMeshBoundInfo@@@@CAPAUTCylinder@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x10f086d0 ?MoveToNewBuffer@?$TArray@UTCylinder@TMeshBoundInfo@@@@AAEXXZ
// FUNCTION: SHH 0x10f08750 ??$UninitializedCopy@PAUTCylinder@TMeshBoundInfo@@PAU12@@opt@@YAXPAUTCylinder@TMeshBoundInfo@@00@Z
// FUNCTION: SHH 0x10f08810 ?Allocate@?$TArray@UTBox@TMeshBoundInfo@@@@CAPAUTBox@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x10f08860 ?MoveToNewBuffer@?$TArray@UTBox@TMeshBoundInfo@@@@AAEXXZ
// FUNCTION: SHH 0x10f088e0 ??$UninitializedCopy@PAUTBox@TMeshBoundInfo@@PAU12@@opt@@YAXPAUTBox@TMeshBoundInfo@@00@Z
// FUNCTION: SHH 0x10f089a0 ?Allocate@?$TArray@UTCapsule@TMeshBoundInfo@@@@CAPAUTCapsule@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x10f089f0 ?MoveToNewBuffer@?$TArray@UTCapsule@TMeshBoundInfo@@@@AAEXXZ
// FUNCTION: SHH 0x10f08a70 ??$UninitializedCopy@PAUTCapsule@TMeshBoundInfo@@PAU12@@opt@@YAXPAUTCapsule@TMeshBoundInfo@@00@Z
// FUNCTION: SHH 0x10f08b30 ?Allocate@?$TArray@UTMesh@TMeshBoundInfo@@@@CAPAUTMesh@TMeshBoundInfo@@H@Z
// FUNCTION: SHH 0x10f08b80 ??$UninitializedCopy@PAUTMesh@TMeshBoundInfo@@PAU12@@opt@@YAXPAUTMesh@TMeshBoundInfo@@00@Z
// FUNCTION: SHH 0x10f08c50 ??$MoveOpt@PAUTCapsule@TMeshCapsuleInfo@@PAU12@@detail@opt@@YAXPAUTCapsule@TMeshCapsuleInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10f08d40 ??$MoveOpt@PAUTSphere@TMeshBoundInfo@@PAU12@@detail@opt@@YAXPAUTSphere@TMeshBoundInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10f08e30 ??$MoveOpt@PAUTCylinder@TMeshBoundInfo@@PAU12@@detail@opt@@YAXPAUTCylinder@TMeshBoundInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10f08f20 ??$MoveOpt@PAUTBox@TMeshBoundInfo@@PAU12@@detail@opt@@YAXPAUTBox@TMeshBoundInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10f09010 ??$MoveOpt@PAUTCapsule@TMeshBoundInfo@@PAU12@@detail@opt@@YAXPAUTCapsule@TMeshBoundInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH 0x10f09100 ??$MoveOpt@PAUTMesh@TMeshBoundInfo@@PAU12@@detail@opt@@YAXPAUTMesh@TMeshBoundInfo@@00U?$IsPODTag@$0A@@01@@Z // The shared sequence optimizer emits a different copy or destruction loop.
