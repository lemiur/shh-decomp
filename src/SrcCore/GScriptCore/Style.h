#ifndef STYLE_H
#define STYLE_H

#include "StdDynArray.h"
#include "StdGlobalResource.h"

namespace HavokAnimationAPI { struct THavokAnimData; }
struct TAnimPlayState;
struct TString;
// TStyle: how a sequence blends its animations, for example by direction, speed or aim.
namespace scripting
{
struct TStyle
{
	enum
	{
		STYLE_MAX_CHILDREN = 8,
	};
	struct TAnimRef
	{
		TResource<HavokAnimationAPI::THavokAnimData> hAnim;
		float startTime;
		float endTime;
	};























	// Starts without animations, as a style for a single one.
	TStyle() { Reset(true); } // FUNCTION: SHH 0x111b42a0
	~TStyle();
	void Reset(bool clearrefs);
	void LoadAnimations(const char* names);
	void FreeAnimations(bool Force);
	static void AddMissingAnims(TArray<char const *>& dMissing);
	static void AddMissingAnim(const char* missing);
	static void ClearMissingAnims();
	static void ReportMissingAnims();
	void AddAnimRef(const scripting::TStyle::TAnimRef& animref);







	TResource<HavokAnimationAPI::THavokAnimData> GetAnimRef(int index) { return m_animRef[index].hAnim; }
	void SetAdditive(bool);
	void SetSpeed(TAnimPlayState* playstate, float speed);
	void SetSyncToDriver(TAnimPlayState* playstate, bool sync);
	float GetLength();
	void SetTime(TAnimPlayState* playstate, float time);
	float GetTime(TAnimPlayState* playstate);
	TResource<HavokAnimationAPI::THavokAnimData> GetMainAnimHandle();
	static void GenerateNames(const char* name, TArray<TString>& outnames);
	void InitializeStyle();
protected:
	void InitializeStyle1AnimAnd1Additive();
	void InitializeStyle2Anim();
	void InitializeStyle3Anim();
	void InitializeStyle4Anim();
	void InitializeStyle4AnimAndCenter();
	void InitializeStyle4AnimAndCenterAdditive();
	void InitializeStyleNAnim();
	void InitializeStyle5Anim();
	void InitializeStyle8Anim();
	void InitializeStyle8AnimAndCenter();
	void InitializeStyle8AnimAndCenterAdditive();
	void InitializeStyle15Anim();
	void InitializeStyle20Anim();
	void InitializeStyle20AnimAndCenter();
	void InitializeStyle40AnimAndCenter();
public:
	void InitializeMesh(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping);
protected:
	void InitializeMesh1Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping);
	void InitializeMesh1Additive(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping);
	void InitializeMesh1AnimAnd1Additive(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping);
	void InitializeMesh2Pose(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping);
	void InitializeMesh2Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping);
	void InitializeMesh3Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping);
	void InitializeMesh4Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping);
	void InitializeMesh4AnimAndCenter(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping);
	void InitializeMesh4AnimAndCenterAdditive(TAnimPlayState*, float, float, float, float, bool);
	void InitializeMesh5Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping);
	void InitializeMeshNAnim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping);
	void InitializeMesh8Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping);
	void InitializeMesh8AnimAndCenter(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping);
	void InitializeMesh8AnimAndCenterAdditive(TAnimPlayState*, float, float, float, float, bool);
	void InitializeMesh15Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping);
	void InitializeMesh20Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping);
	void InitializeMesh20AnimAndCenter(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping);
	void InitializeMesh40AnimAndCenter(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping);
public:
	void UpdateWeight(TAnimPlayState* playstate, float styleweight);
protected:
	void UpdateWeight1Anim(TAnimPlayState* playstate, float styleweight);
	void UpdateWeight1AnimAnd1Additive(TAnimPlayState* playstate, float styleweight);
	void UpdateWeight2Pose(TAnimPlayState* playstate, float styleweight);
	void UpdateWeight2Anim(TAnimPlayState* playstate, float styleweight);
	void UpdateWeight3Anim(TAnimPlayState* playstate, float styleweight);
	void UpdateWeight4Anim(TAnimPlayState* playstate, float styleweight);
	void UpdateWeight4AnimAndCenter(TAnimPlayState* playstate, float styleweight);
	void UpdateWeight5Anim(TAnimPlayState* playstate, float styleweight);
	void UpdateWeightNAnim(TAnimPlayState* playstate, float styleweight);
	void UpdateWeight15AnimAndCenter(TAnimPlayState*, float);
	void UpdateWeight40AnimAndCenter(TAnimPlayState*, float);
public:
	static void SetParams2Anim(float x);
	static void SetParams1AnimAnd1Additive(float x);
	static float x_2Anim;
	static void SetParams3Anim(float x);
	static void SetParams2Pose(float x);
	static float x_3Anim;
	static void SetParams4Anim(float angle);
	static float angle_4Anim;
	static void SetParams4AnimAndCenter(float x, float y);
	static float x_4AnimAndCenter;
	static float y_4AnimAndCenter;
	static void SetParams5Anim(float x, float y);
	static float x_5Anim;
	static float y_5Anim;
	void SetNumberOfPoseFrames(int top, int right, int bottom, int left);
	int PosesCounts[4];
	static void SetParamsNAnim(float x, float y);
	static void SetParams8Anim(float angle, float throttle);
	static void SetParams8AnimAndCenter(float x, float y, float throttle);
	static void SetParams15Anim(float x, float aimX, float aimY);
	static void SetParams20Anim(float angle, float x, float y);
	static void SetParams20AnimAndCenter(float movex, float movey, float aimx, float aimy);
	static void SetParams40AnimAndCenter(float throttle, float movex, float movey, float aimx, float aimy);










































	void SetType(int t) { m_type = t; }
	int GetType();
	int m_type;
	bool m_additive;
	bool m_initialized;
	TArray<scripting::TStyle::TAnimRef> m_animRef;
	TArray<scripting::TStyle> m_children;
	int m_animIndex;
};
}

enum
{
	SEQ_STYLE_NONE = 0,
	SEQ_STYLE_1ADDITIVE = 1,
	SEQ_STYLE_2POSE = 2,
	SEQ_STYLE_1ANIM_AND_1ADDITIVE = 3,
	SEQ_STYLE_2ANIM = 4,
	SEQ_STYLE_3ANIM = 5,
	SEQ_STYLE_4ANIM = 6,
	SEQ_STYLE_4ANIM_AND_CENTER = 7,
	SEQ_STYLE_4ANIM_AND_CENTER_ADDITIVE = 8,
	SEQ_STYLE_5ANIM = 9,
	SEQ_STYLE_N_ANIM = 10,
	SEQ_STYLE_8ANIM = 11,
	SEQ_STYLE_8ANIM_AND_CENTER = 12,
	SEQ_STYLE_8ANIM_AND_CENTER_ADDITIVE = 13,
	SEQ_STYLE_15ANIM = 14,
	SEQ_STYLE_20ANIM = 15,
	SEQ_STYLE_20ANIM_AND_CENTER = 16,
	SEQ_STYLE_40ANIM_AND_CENTER = 17,
};

#endif
