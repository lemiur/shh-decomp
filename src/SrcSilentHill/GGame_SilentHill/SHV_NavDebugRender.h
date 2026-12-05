#ifndef SHV_NAVDEBUGRENDER_H
#define SHV_NAVDEBUGRENDER_H

#include "StdColor.h"
#include "StdString.h"
#include "StdMathVector.h"
#include "StdMathMatrix.h"
#include "StdDynArray.h"

struct NavDbg_Primitive
{
protected:
	TRGBA cCol; /* +0x004 */
	bool bOnTop; /* +0x014 */
	TString szName; /* +0x018 */
	bool bEnable; /* +0x01C */
	TVector NearestWorldAxis(TVector& inputvec); // shv_navdebugrender.cpp:11
	TVector NearestOtherAxis(TVector& inputvec); // shv_navdebugrender.cpp:39
public:
	NavDbg_Primitive();
	NavDbg_Primitive(const char*, TRGBA, bool);
	void Name(const char*);
	void Color(TRGBA);
	void Enable(bool bOnOff) { bEnable = bOnOff; } // shv_navdebugrender.h:130
	bool IsEnabled() { return bEnable; } // shv_navdebugrender.h:131
	virtual void Render() = 0; // vtbl slot 0
}; // sizeof 0x20

struct NavDbg_Line : public NavDbg_Primitive
{
protected:
	TVector vFrom; /* +0x020 */
	TVector vTo; /* +0x030 */
	float fThickness; /* +0x040 */
public:
	NavDbg_Line();
	NavDbg_Line(const char*, TRGBA, bool);
	NavDbg_Line(TVector&, TVector&, const char*, TRGBA, bool);
	void Update(const TVector&, const TVector&);
	void Thickness(float);
	virtual void Render(); // shv_navdebugrender.cpp:55
}; // sizeof 0x50

struct NavDbg_Axis : public NavDbg_Primitive
{
protected:
	TMatrix4 mMat; /* +0x020 */
	float fRadius; /* +0x060 */
public:
	NavDbg_Axis();
	NavDbg_Axis(float, const char*, TRGBA, bool);
	NavDbg_Axis(const TMatrix4*, float, const char*, TRGBA, bool);
	void Update(const TVector*);
	void Update(const TMatrix4*);
	void Update(const TMatrix4*, float);
	void Radius(float);
	virtual void Render(); // shv_navdebugrender.cpp:103
}; // sizeof 0x70

struct NavDbg_Sphere : public NavDbg_Axis
{
protected:
	int nLonDiv; /* +0x070 */
	int nLatDiv; /* +0x074 */
public:
	NavDbg_Sphere();
	NavDbg_Sphere(float, int, int, const char*, TRGBA, bool);
	NavDbg_Sphere(const TMatrix4*, float, int, int, const char*, TRGBA, bool);
	void Update(const TMatrix4*);
	void Update(const TMatrix4*, float);
	void Update(const TVector*, float);
	void Radius(float);
	virtual void Render(); // shv_navdebugrender.cpp:79
}; // sizeof 0x80

struct NavDbg_Point : public NavDbg_Primitive
{
protected:
	TVector vLoc; /* +0x020 */
public:
	NavDbg_Point();
	NavDbg_Point(const char*, TRGBA, bool);
	NavDbg_Point(TVector&, const char*, TRGBA, bool);
	void Update(TVector&);
	virtual void Render(); // shv_navdebugrender.cpp:128
}; // sizeof 0x30

struct NavDbg_Cylinder : public NavDbg_Sphere
{
protected:
	float fHeight; /* +0x080 */
public:
	NavDbg_Cylinder();
	NavDbg_Cylinder(float, float, int, int, const char*, TRGBA, bool);
	NavDbg_Cylinder(const TMatrix4*, float, float, int, int, const char*, TRGBA, bool);
	void Update(const TMatrix4*, float, float);
	void Update(const TVector*, float, float);
	void Update(const TVector*, const TVector*, float);
	void Update(const TVector*, const TVector*, float, float);
	void Height(float);
	virtual void Render(); // shv_navdebugrender.cpp:152
}; // sizeof 0x90

struct NavDbg_Box : public NavDbg_Axis
{
protected:
	float fLength; /* +0x070 */
	float fWidth; /* +0x074 */
	float fHeight; /* +0x078 */
	bool bAxisAlign; /* +0x07C */
public:
	NavDbg_Box();
	NavDbg_Box(float, float, float, const char*, TRGBA, bool);
	NavDbg_Box(const TMatrix4*, float, float, float, const char*, TRGBA, bool);
	void Length(float);
	void Width(float);
	void Height(float);
	void Dimensions(float, float, float);
	void SetAxisAlign(bool);
	virtual void Render(); // shv_navdebugrender.cpp:173
}; // sizeof 0x80

struct NavDbg_Group : public NavDbg_Primitive
{
protected:
	TArray<NavDbg_Primitive *> m_primatives; /* +0x020 */
	bool bRendered; /* +0x040 */
public:
	NavDbg_Group(const char*, TRGBA);
	~NavDbg_Group();
	NavDbg_Line* AddLine();
	NavDbg_Line* AddLine(NavDbg_Line*);
	NavDbg_Axis* AddAxis();
	NavDbg_Axis* AddAxis(NavDbg_Axis*);
	NavDbg_Point* AddPoint();
	NavDbg_Point* AddPoint(NavDbg_Point*);
	NavDbg_Sphere* AddSphere();
	NavDbg_Sphere* AddSphere(NavDbg_Sphere*);
	NavDbg_Cylinder* AddCylinder();
	NavDbg_Cylinder* AddCylinder(NavDbg_Cylinder*);
	NavDbg_Box* AddBox();
	NavDbg_Box* AddBox(NavDbg_Box*);
	void RenderPrimitives(); // shv_navdebugrender.cpp:209
	virtual void Render(); // shv_navdebugrender.cpp:221
	void Render(int& nNameLine); // shv_navdebugrender.cpp:227
	void Reset(); // shv_navdebugrender.cpp:252
}; // sizeof 0x44

struct NavDebugManager
{
private:
	TArray<NavDbg_Group *> m_groups; /* +0x000 */
	int n_Current; /* +0x020 */
	int nNameLine; /* +0x024 */
public:
	NavDebugManager();
	~NavDebugManager();
	NavDbg_Group* AddGroup(NavDbg_Group*);
	void SetRenderAll();
	void SetGroupEnable(int nGrp, bool bEnable); // shv_navdebugrender.cpp:262
	void Render(int GrpNum); // shv_navdebugrender.cpp:270
}; // sizeof 0x28

#endif
