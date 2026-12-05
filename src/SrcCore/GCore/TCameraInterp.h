#ifndef TCAMERAINTERP_H
#define TCAMERAINTERP_H
#include "StdMathVector.h"
#include "StdMathQuat.h"
enum TINTERPTYPE {
    ITP_NONE = 0,
    ITP_LINEAR = 1,
    ITP_SLOWFAST = 2,
    ITP_FASTSLOW = 3,
    ITP_SLOWFASTSLOW = 4,
}; // sizeof 0x4
struct TScriptDef;
struct TXMLPropertyFormatter;
struct TInterpTime {






























    TInterpTime() : m_type(ITP_SLOWFASTSLOW), m_duration(1.0f) {} // tcamerainterp.h:45
    ~TInterpTime() {} // tcamerainterp.h:46
    void Set(TINTERPTYPE type, float duration) { m_type = type; m_duration = duration; } // tcamerainterp.h:48
    float Get(float elapsedTime) const; // tcamerainterp.cpp:50
    TINTERPTYPE GetType() const { return m_type; } // tcamerainterp.h:50
    float GetDuration() const { return m_duration; } // tcamerainterp.h:51
    void Prop_Serialize(TScriptDef* pScriptDef); // tcamerainterp.cpp:78
    void XML_Serialize(TXMLPropertyFormatter& formatter); // tcamerainterp.cpp:87
    TINTERPTYPE m_type; /* +0x000 */
    float m_duration; /* +0x004 */
}; // sizeof 0x8
struct TMatrix4;
struct TCameraPRF {
    TCameraPRF() : m_fov(45.0f) { m_pos = TVector(0.0f, 0.0f, 0.0f); m_rot.Identity(); } // FUNCTION: SHH 0x108725f0










    ~TCameraPRF() {} // tcamerainterp.h:69
    void Set(const TVector&, const TQuat&, float);
    void Interp(const TCameraPRF& to, float t, TCameraPRF& out) const; // tcamerainterp.cpp:133
    void GetMat(TMatrix4& out) const; // tcamerainterp.cpp:142
    float GetFov() const;
    TVector m_pos; /* +0x000 */ // check alignment
    TQuat m_rot; /* +0x010 */ // check alignment
    float m_fov; /* +0x020 */
}; // sizeof 0x30
struct TMatrix4;
struct TCameraPFF {
    TCameraPFF() : m_fov(45.0f) { m_pos = TVector(0.0f, 0.0f, 0.0f); m_foc = TVector(0.0f, 0.0f, 0.0f); }






    ~TCameraPFF() {} // tcamerainterp.h:87
    void Set(const TVector& pos, const TVector& foc, float fov) { m_pos = pos; m_foc = foc; m_fov = fov; } // tcamerainterp.h:89
    void Interp(const TCameraPFF& to, float t, TCameraPFF& out) const; // tcamerainterp.cpp:153
    void GetMat(TMatrix4& out) const; // tcamerainterp.cpp:162
    float GetFov() const { return m_fov; } // tcamerainterp.h:92
    float GetLen() const;
    TVector m_pos; /* +0x000 */ // check alignment
    TVector m_foc; /* +0x010 */ // check alignment
    float m_fov; /* +0x020 */
}; // sizeof 0x30
struct TVector;
struct TMatrix4;
struct TCameraPFFR : public TCameraPFF /* +0x0 */ {
    TCameraPFFR() { m_roll = 0.0f; }





    ~TCameraPFFR() {} // tcamerainterp.h:106
    void Set(const TVector&, const TVector&, float, float);
    void Interp(const TCameraPFFR& to, float t, TCameraPFFR& out) const; // tcamerainterp.cpp:181
    void GetMat(TMatrix4& out) const; // tcamerainterp.cpp:189
    float m_roll; /* +0x030 */
}; // sizeof 0x40
struct TMatrix4;
struct TCameraInterpPRF {
    TCameraInterpPRF() {} // tcamerainterp.h:140 // FUNCTION: SHH 0x10cf3d70


























    ~TCameraInterpPRF() {} // tcamerainterp.h:141
    void Init(TCameraPRF& start, TCameraPRF& end, TINTERPTYPE type, float duration); // tcamerainterp.cpp:251
    void SetEnd(TCameraPRF&);
    void SetStart(TCameraPRF&);
    void Tick(float elapsed) { m_elapsed += elapsed; } // tcamerainterp.h:146
    float GetInterp() const; // tcamerainterp.h:147
    void Get(TCameraPRF& out) const; // tcamerainterp.cpp:260
    void GetMat(TMatrix4& out) const; // tcamerainterp.cpp:267
    TINTERPTYPE GetType() const;
    float m_elapsed; /* +0x000 */
    TInterpTime m_interp; /* +0x004 */
    TCameraPRF m_start; /* +0x010 */ // check alignment
    TCameraPRF m_end; /* +0x040 */ // check alignment
}; // sizeof 0x70
struct TMatrix4;
struct TCameraInterpPFF {
    TCameraInterpPFF() {} // tcamerainterp.h:162





    ~TCameraInterpPFF() {} // tcamerainterp.h:163
    void Init(TCameraPFF& start, TCameraPFF& end, TINTERPTYPE type, float duration); // tcamerainterp.cpp:279
    void SetEnd(TCameraPFF&);
    void SetStart(TCameraPFF&);
    void Tick(float elapsed) { m_elapsed += elapsed; } // tcamerainterp.h:168
    float GetInterp() const; // tcamerainterp.h:169
    void Get(TCameraPFF& out) const; // tcamerainterp.cpp:288
    void GetMat(TMatrix4& out) const; // tcamerainterp.cpp:295
    TINTERPTYPE GetType() const;
    float m_elapsed; /* +0x000 */
    TInterpTime m_interp; /* +0x004 */
    TCameraPFF m_start; /* +0x010 */ // check alignment
    TCameraPFF m_end; /* +0x040 */ // check alignment
}; // sizeof 0x70
struct TMatrix4;
struct TCameraInterpPFFR {
    TCameraInterpPFFR();
    ~TCameraInterpPFFR() {}
    void Init(TCameraPFFR& start, TCameraPFFR& end, TINTERPTYPE type, float duration); // tcamerainterp.cpp:307
    void SetEnd(TCameraPFFR&);
    void SetStart(TCameraPFFR&);
    void Tick(float);
    float GetInterp() const; // tcamerainterp.h:191
    void Get(TCameraPFFR& out) const; // tcamerainterp.cpp:316
    void GetMat(TMatrix4& out) const; // tcamerainterp.cpp:323
    TINTERPTYPE GetType() const;
    float m_elapsed; /* +0x000 */
    TInterpTime m_interp; /* +0x004 */
    TCameraPFFR m_start; /* +0x010 */ // check alignment
    TCameraPFFR m_end; /* +0x050 */ // check alignment
}; // sizeof 0x90
#include "StdMathMatrix.h"

struct TCameraMat
{
	TCameraMat() : m_fov(45.0f) {}
	~TCameraMat() {}
	void Set(const TMatrix4&, float);
	void Interp(const TCameraMat& to, float t, TCameraMat& out) const;
	void GetMat(TMatrix4& out) const { out = m_mat; }
	float GetFov() const;

	TMatrix4 m_mat;
	float m_fov;
};

struct TCameraInterpMat
{
	TCameraInterpMat();
	~TCameraInterpMat();
	void Init(TCameraMat& start, TCameraMat& end, TINTERPTYPE type, float duration);
	void SetEnd(TCameraMat&);
	void SetStart(TCameraMat&);
	void SetEndMat(const TMatrix4&);
	void Tick(float);
	float GetInterp() const;
	void Get(TCameraMat& out) const;
	void GetMat(TMatrix4& out) const;
	TINTERPTYPE GetType() const;

	float m_elapsed;
	TInterpTime m_interp;
	TCameraMat m_start;
	TCameraMat m_end;
};
extern const char* g_pInterpModes[];
#endif
