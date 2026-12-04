#include "TCameraInterp.h"
#include "InstanceManager.h"
#include "StdMathTrig.h"













































float TInterpTime::Get(float elapsedTime) const // STUB: SHH 0x10870f60 // Needs the five interpolation curves and their boundary behavior.
{
	// Needs the five interpolation curves and their boundary behavior.
	return 0.0f;




















}



void TInterpTime::Prop_Serialize(TScriptDef* pScriptDef) // STUB: SHH 0x10871070 // Needs the interpolation curve, camera transform or XML binding.
{


}




void TInterpTime::XML_Serialize(TXMLPropertyFormatter& formatter) // STUB: SHH 0x108710f0 // Needs the interpolation curve, camera transform or XML binding.
{


















}

























void TCameraPRF::Interp(const TCameraPRF& to, float t, TCameraPRF& out) const // STUB: SHH 0x10871220 // Needs the interpolation curve, camera transform or XML binding.
{



}



void TCameraPRF::GetMat(TMatrix4& out) const // STUB: SHH 0x10871300 // Needs the interpolation curve, camera transform or XML binding.
{
	m_rot.MakeMatrix(out);
	out.SetTranslation(m_pos);
}






void TCameraPFF::Interp(const TCameraPFF& to, float t, TCameraPFF& out) const // STUB: SHH 0x10871340 // Needs the interpolation curve, camera transform or XML binding.
{



}



void TCameraPFF::GetMat(TMatrix4& out) const // STUB: SHH 0x10871430 // Needs the interpolation curve, camera transform or XML binding.
{










}






void TCameraPFFR::Interp(const TCameraPFFR& to, float t, TCameraPFFR& out) const // FUNCTION: SHH 0x108715f0
{
	TCameraPFF::Interp(to, t, out);
	out.m_roll = m_roll + (to.m_roll - m_roll) * t;
}



void TCameraPFFR::GetMat(TMatrix4& out) const // STUB: SHH 0x10871650 // Needs the interpolation curve, camera transform or XML binding.
{












}






void TCameraMat::Interp(const TCameraMat& to, float t, TCameraMat& out) const // STUB: SHH 0x10871950 // Needs the interpolation curve, camera transform or XML binding.
{






}
































void TCameraInterpPRF::Init(TCameraPRF& start, TCameraPRF& end, TINTERPTYPE type, float duration) // FUNCTION: SHH 0x10871a80
{
	m_elapsed = 0.0f;
	m_interp.Set(type, duration);
	m_start = start;
	m_end = end;
}


void TCameraInterpPRF::Get(TCameraPRF& out) const // FUNCTION: SHH 0x10871ae0
{
	float t = m_interp.Get(m_elapsed);
	m_start.Interp(m_end, t, out);
}


void TCameraInterpPRF::GetMat(TMatrix4& out) const // FUNCTION: SHH 0x10871b30
{
	TCameraPRF camera;
	Get(camera);
	camera.GetMat(out);
}






void TCameraInterpPFF::Init(TCameraPFF& start, TCameraPFF& end, TINTERPTYPE type, float duration) // FUNCTION: SHH 0x10871ba0
{
	m_elapsed = 0.0f;
	m_interp.Set(type, duration);
	m_start = start;
	m_end = end;
}


void TCameraInterpPFF::Get(TCameraPFF& out) const // FUNCTION: SHH 0x10871c00
{
	float t = m_interp.Get(m_elapsed);
	m_start.Interp(m_end, t, out);
}


void TCameraInterpPFF::GetMat(TMatrix4& out) const // STUB: SHH 0x10871c50 // Needs the interpolation curve, camera transform or XML binding.
{
	TCameraPFF camera;
	Get(camera);
	camera.GetMat(out);
}






void TCameraInterpPFFR::Init(TCameraPFFR& start, TCameraPFFR& end, TINTERPTYPE type, float duration) // FUNCTION: SHH 0x10871d50
{
	m_elapsed = 0.0f;
	m_interp.Set(type, duration);
	m_start = start;
	m_end = end;
}


void TCameraInterpPFFR::Get(TCameraPFFR& out) const // FUNCTION: SHH 0x10871db0
{
	float t = m_interp.Get(m_elapsed);
	m_start.Interp(m_end, t, out);
}


void TCameraInterpPFFR::GetMat(TMatrix4& out) const // STUB: SHH 0x10871e00 // Needs the interpolation curve, camera transform or XML binding.
{
	TCameraPFFR camera;
	Get(camera);
	camera.GetMat(out);
}






void TCameraInterpMat::Init(TCameraMat& start, TCameraMat& end, TINTERPTYPE type, float duration) // FUNCTION: SHH 0x10871f10
{
	m_elapsed = 0.0f;
	m_interp.Set(type, duration);
	m_start = start;
	m_end = end;
}


void TCameraInterpMat::Get(TCameraMat& out) const // FUNCTION: SHH 0x10871f70
{
	float t = m_interp.Get(m_elapsed);
	m_start.Interp(m_end, t, out);
}


void TCameraInterpMat::GetMat(TMatrix4& out) const // FUNCTION: SHH 0x10871fc0
{
	TCameraMat camera;
	Get(camera);
	camera.GetMat(out);
}
// FUNCTION: SHH 0x10872750 ??1TCameraPRF@@QAE@XZ
// FUNCTION: SHH 0x10872760 ??1TCameraPFF@@QAE@XZ
// FUNCTION: SHH 0x10872770 ??1TCameraPFFR@@QAE@XZ
// FUNCTION: SHH 0x10872780 ??1TCameraMat@@QAE@XZ

// STUB: SHH 0x108725f0 ??0TCameraPRF@@QAE@XZ // Needs the interpolation curve, camera transform or XML binding.
