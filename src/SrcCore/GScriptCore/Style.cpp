#include "Style.h"
#include "StdDynArray.hpp"
#include "StdMathTrig.h"
#include "StdAssert.h"
#include "../../Slayer/StdGlobal/EGInterface.h"

float scripting::TStyle::x_5Anim = 0.0f; // GLOBAL: SHH 0x11eb3ad8


float scripting::TStyle::y_4AnimAndCenter = 0.0f; // GLOBAL: SHH 0x11eb3adc


float scripting::TStyle::x_3Anim = 0.0f; // GLOBAL: SHH 0x11eb3ae0

// GLOBAL: SHH 0x11eb36d0
float scripting::TStyle::x_4AnimAndCenter;


float scripting::TStyle::angle_4Anim = 0.0f; // GLOBAL: SHH 0x11eb3ae4


float scripting::TStyle::x_2Anim = 0.0f; // GLOBAL: SHH 0x11eb3ae8

// GLOBAL: SHH 0x11eb36d4
float scripting::TStyle::y_5Anim;
#include "StdMathInclude.h"
#include "../GMesh/GMAnimMesh.h"
#include "StdTime.h"

// Removes the child styles, so that InitializeStyle() can build them again. With clearrefs, the style also
// forgets its animations and its type, without unlocking the animations.
void scripting::TStyle::Reset(bool clearrefs) // FUNCTION: SHH 0x111ad720
{
	for (int i = 0; i < m_children.Length(); ++i)
		m_children.At(i).Reset(true);

	m_children.Reset();





	m_initialized = false;
	m_additive = false;
	m_animIndex = -1;

	if (clearrefs)
	{
		m_animRef.Clear();
		m_type = 0;
	}
}


static char missingAnims[1024];
static int missingAnimCount = 0;
// Adds one name to the list of missing animations.
void scripting::TStyle::AddMissingAnim(const char* missing) // FUNCTION: SHH 0x111ad7b0
{
	TArray<const char*> arrayOfOne;
	arrayOfOne.Add(missing);
	AddMissingAnims(arrayOfOne);
}
// Adds names to the list of missing animations, once each. The list has room for 1024 characters, unchecked.
void scripting::TStyle::AddMissingAnims(TArray<char const *>& dMissing) // FUNCTION: SHH 0x111ad810
{
	if (dMissing.Length() == 0)
		return;

	for (int i = 0; i < dMissing.Length(); ++i)
	{






		TArray<TString> tokenizedMissingAnims;
		TString missing(missingAnims);
		missing.GetDelimited(tokenizedMissingAnims, '\n', false);

		bool unique = true;
		for (int j = 0; unique && j < tokenizedMissingAnims.Length(); ++j)
			if (StrCmp(*tokenizedMissingAnims[j], dMissing[i]) == 0)
				unique = false;

		if (unique)
		{
			StrCat(missingAnims, TString("\n%s", dMissing[i]).GetBufPtr());
			++missingAnimCount;
		}
	}
}
// Empties the list of missing animations before a new round of loading.
void scripting::TStyle::ClearMissingAnims() // FUNCTION: SHH 0x111ad9b0
{
	missingAnims[0] = 0;
	missingAnimCount = 0;
}

// Aborts with the list of all missing animations. Does nothing if none are missing.
void scripting::TStyle::ReportMissingAnims() // FUNCTION: SHH 0x111ad9d0
{
	if (missingAnimCount == 0)
		return;

	TString message("You are missing %d required animations:", missingAnimCount);
	message.Append(TString(missingAnims));
	Abort(message);
}
// Unlocks the animations. The child styles hold the same animations and unlock them again.
scripting::TStyle::~TStyle() // FUNCTION: SHH 0x111adac0
{
	FreeAnimations(false);
}
// Unlocks the style's animations and forgets them. With Force, removes all locks on them, not only one.
void scripting::TStyle::FreeAnimations(bool Force) // FUNCTION: SHH 0x111adb20
{
	for (unsigned int i = 0; i < m_animRef.Length(); ++i)
	{
		TAnimRef& animRef = m_animRef.At(i);
		TResource_Base* pResource = animRef.hAnim.GetResourceBase();
		IStandard->base.pIF->Res()->Unlock(pResource, Force, false);
	}

	m_animRef.Clear();
}

// Loads and locks the animations named in a list. Missing ones are noted for ReportMissingAnims().
void scripting::TStyle::LoadAnimations(const char* names) // FUNCTION: SHH 0x111adba0
{
	TArray<TString> animNames;
	TArray<const char*> packages;
	TArray<bool> animNamesInUse;
	TArray<const char*> noMatchesOut;
	TArray<TResource<HavokAnimationAPI::THavokAnimData> > handles;

	GenerateNames(names, animNames);




	TArray<const char*> animNamePtrs;

	for (int i = 0; i < animNames.Length(); ++i)
	{
		animNamePtrs.Add(animNames[i].GetBufPtr());
	}

	if (animNames.Length() > 0)
	{
		TAnimationAPI::LoadAnimations(packages, animNamePtrs, &animNamesInUse, handles, noMatchesOut, false);
		AddMissingAnims(noMatchesOut);
	}


	m_animRef.Clear();




	for (int j = 0; j < handles.Length(); ++j)
	{
		TAnimRef newref;
		newref.hAnim = handles[j];
		newref.startTime = 0.0f;
		newref.endTime = -1.0f;

		AddAnimRef(newref);
	}

}
// Adds an animation to the style. The animation is not locked again.
void scripting::TStyle::AddAnimRef(const TAnimRef& animref) // FUNCTION: SHH 0x111adec0
{
	m_animRef.Add(animref);
}




// Sets the speed of the style's animations, including those of its child styles. In styles with aim poses, the
// poses are left out, because they must stand still.
void scripting::TStyle::SetSpeed(TAnimPlayState* playstate, float speed) // FUNCTION: SHH 0x111adee0
{
	if (m_animIndex >= 0)
	{
		playstate->m_entries[m_animIndex].m_speed = speed;
	}

	switch (m_type)
	{
	case SEQ_STYLE_5ANIM:
	case SEQ_STYLE_N_ANIM:

		m_children.At(0).SetSpeed(playstate, speed);
		break;
	default:
		for (int i = 0; i < m_children.Length(); ++i)

			m_children.At(i).SetSpeed(playstate, speed);
		break;
	}

}
// Syncs the animations to the slot's first one, or not. Aim poses never sync, centers only in additive styles.
void scripting::TStyle::SetSyncToDriver(TAnimPlayState* playstate, bool sync) // FUNCTION: SHH 0x111adf90
{
	if (m_animIndex >= 0)
	{
		playstate->m_entries[m_animIndex].m_syncToDriver = sync;
	}

	switch (m_type)
	{
	case SEQ_STYLE_1ANIM_AND_1ADDITIVE:
	case SEQ_STYLE_5ANIM:
	case SEQ_STYLE_N_ANIM:

		m_children.At(0).SetSyncToDriver(playstate, sync);
		break;
	case SEQ_STYLE_4ANIM_AND_CENTER:
	case SEQ_STYLE_20ANIM_AND_CENTER:

		for (int i = 0; i < m_children.Length() - 1; ++i)

			m_children.At(i).SetSyncToDriver(playstate, sync);

		m_children.At(m_children.Length() - 1).SetSyncToDriver(playstate, false);
		break;
	default:
		for (int i = 0; i < m_children.Length(); ++i)

			m_children.At(i).SetSyncToDriver(playstate, sync);
		break;
	}

}


// Returns the length in seconds of the style's first animation. Returns -1 if the style is not playing and has
// no child styles.
float scripting::TStyle::GetLength() // FUNCTION: SHH 0x111ae0e0
{
	if (m_animIndex >= 0)
		return TAnimationAPI::Anim_GetLength(m_animRef[0].hAnim);
	else if (m_children.Length() > 0)
		return m_children[0].GetLength();

	return -1.0f;
}

// Sets the time in seconds of all animations in the style, limited to the length of each one. A time outside an
// animation also asserts.
void scripting::TStyle::SetTime(TAnimPlayState* playstate, float time) // FUNCTION: SHH 0x111ae150
{
	if (m_animIndex >= 0)
	{
		ASSERT(time >= 0.0f && time <= GetLength());
		float clampedTime = MathRange(time, 0.0f, GetLength());
		playstate->m_entries[m_animIndex].m_time = clampedTime;
	}

	for (int i = 0; i < m_children.Length(); ++i)

		m_children.At(i).SetTime(playstate, time);

}

// Returns the current time in seconds of the style's first animation.
float scripting::TStyle::GetTime(TAnimPlayState* playstate) // FUNCTION: SHH 0x111ae280
{
	if (m_animIndex >= 0)
		return playstate->m_entries[m_animIndex].m_time;

	return m_children[0].GetTime(playstate);
}




// Returns the first of the style's animations. The length test is always true, so a style without animations
// asserts here instead of asking its children.
TResource<HavokAnimationAPI::THavokAnimData> scripting::TStyle::GetMainAnimHandle() // FUNCTION: SHH 0x111ae2d0
{
	if (m_animRef.Length() >= 0) // NOTE: always true as written; the original tests >= 0.
		return m_animRef[0].hAnim;
	else if (m_children.Length() > 0)
		return m_children.At(0).GetMainAnimHandle();

	return TResource<HavokAnimationAPI::THavokAnimData>();
}




// Splits a list of animation names at commas, spaces and tabs, and appends the names to outnames.
void scripting::TStyle::GenerateNames(const char* name, TArray<TString>& outnames) // FUNCTION: SHH 0x111ae350
{
	TString stringNames(name);

	stringNames.GetMultiDelimited(outnames, 3, ", \t", false);
}



// Splits the style into simpler child styles, each with its share of the animations. Every style needs a fixed
// number of animations in a fixed order. Does nothing if the children exist already.
void scripting::TStyle::InitializeStyle() // FUNCTION: SHH 0x111ae3b0
{

	if (m_initialized)
		return;

	switch (m_type)
	{
	case SEQ_STYLE_NONE:
	case SEQ_STYLE_1ADDITIVE:
	case SEQ_STYLE_2POSE:
		break;




	case SEQ_STYLE_1ANIM_AND_1ADDITIVE:
		InitializeStyle1AnimAnd1Additive();
		break;
	case SEQ_STYLE_2ANIM:
		InitializeStyle2Anim();
		break;
	case SEQ_STYLE_3ANIM:
		InitializeStyle3Anim();
		break;
	case SEQ_STYLE_4ANIM:
		InitializeStyle4Anim();
		break;
	case SEQ_STYLE_4ANIM_AND_CENTER:
		InitializeStyle4AnimAndCenter();
		break;
	case SEQ_STYLE_4ANIM_AND_CENTER_ADDITIVE:
		InitializeStyle4AnimAndCenterAdditive();
		break;
	case SEQ_STYLE_5ANIM:
		InitializeStyle5Anim();
		break;
	case SEQ_STYLE_N_ANIM:
		InitializeStyleNAnim();
		break;


	case SEQ_STYLE_8ANIM:
		InitializeStyle8Anim();
		break;
	case SEQ_STYLE_8ANIM_AND_CENTER:
		InitializeStyle8AnimAndCenter();
		break;
	case SEQ_STYLE_8ANIM_AND_CENTER_ADDITIVE:
		InitializeStyle8AnimAndCenterAdditive();
		break;
	case SEQ_STYLE_15ANIM:
		InitializeStyle15Anim();
		break;
	case SEQ_STYLE_20ANIM:
		InitializeStyle20Anim();
		break;
	case SEQ_STYLE_20ANIM_AND_CENTER:
		InitializeStyle20AnimAndCenter();
		break;
	case SEQ_STYLE_40ANIM_AND_CENTER:
		InitializeStyle40AnimAndCenter();
		break;
	default:

		ASSERTMSG(0, "Unknown style type");
		break;
	}

	m_initialized = true;
}

// Needs two animations: first the one that is added on top, then the base animation.
void scripting::TStyle::InitializeStyle1AnimAnd1Additive() // FUNCTION: SHH 0x111ae590
{
	ASSERT(m_animRef.Length() == 2);
	m_children.Reserve(2);

	m_children.Add(TStyle());
	m_children[m_children.Length() - 1].AddAnimRef(m_animRef[0]);
	m_children[m_children.Length() - 1].SetType(SEQ_STYLE_1ADDITIVE);
	m_children[m_children.Length() - 1].InitializeStyle();

	m_children.Add(TStyle());
	m_children[m_children.Length() - 1].AddAnimRef(m_animRef[1]);
	m_children[m_children.Length() - 1].SetType(SEQ_STYLE_NONE);
	m_children[m_children.Length() - 1].InitializeStyle();

}

// Needs two animations to blend between.
void scripting::TStyle::InitializeStyle2Anim() // FUNCTION: SHH 0x111ae840
{
	ASSERT(m_animRef.Length() == 2);
	m_children.Reserve(2);

	for (int i = 0; i < 2; ++i)
	{
		m_children.Add(TStyle());
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i]);
		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_NONE);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}
}
// Needs three animations, in the order center, left, right.
void scripting::TStyle::InitializeStyle3Anim() // FUNCTION: SHH 0x111ae9f0
{
	ASSERT(m_animRef.Length() == 3);
	m_children.Reserve(3);

	for (int i = 0; i < 3; ++i)
	{
		m_children.Add(TStyle());
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i]);
		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_NONE);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}
}

// Needs four animations, for the directions 0, 90, 180 and -90 degrees.
void scripting::TStyle::InitializeStyle4Anim() // FUNCTION: SHH 0x111aeba0
{
	ASSERT(m_animRef.Length() == 4);
	m_children.Reserve(4);

	for (int i = 0; i < 4; ++i)
	{
		m_children.Add(TStyle());
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i]);
		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_NONE);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}
}

// Needs five animations, in the order +y, +x, -y, -x, center.
void scripting::TStyle::InitializeStyle4AnimAndCenter() // FUNCTION: SHH 0x111aed50
{
	ASSERT(m_animRef.Length() == 5);
	m_children.Reserve(5);

	for (int i = 0; i < 5; ++i)
	{
		m_children.Add(TStyle());
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i]);
		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_NONE);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}
}

// Needs the same five animations as above, but all of them are added on top of other animations.
void scripting::TStyle::InitializeStyle4AnimAndCenterAdditive() // FUNCTION: SHH 0x111aef00
{
	ASSERT(m_animRef.Length() == 5);
	m_children.Reserve(5);

	for (int i = 0; i < 5; ++i)
	{
		m_children.Add(TStyle());
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i]);
		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_1ADDITIVE);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}
}

// Needs a base animation and one whose first frames hold the aim poses, which are added on top.
void scripting::TStyle::InitializeStyle5Anim() // FUNCTION: SHH 0x111af0b0
{
	ASSERT(m_animRef.Length() == 2);
	m_children.Reserve(2);


	m_children.Add(TStyle());
	m_children[m_children.Length() - 1].AddAnimRef(m_animRef[0]);
	m_children[m_children.Length() - 1].SetType(SEQ_STYLE_NONE);
	m_children[m_children.Length() - 1].InitializeStyle();

	m_children.Add(TStyle());
	m_children[m_children.Length() - 1].AddAnimRef(m_animRef[1]);
	m_children[m_children.Length() - 1].SetType(SEQ_STYLE_1ADDITIVE);
	m_children[m_children.Length() - 1].InitializeStyle();

	ASSERT(m_children.Length() == 2);
}

// Same as for five animations. Only the number of aim poses can differ.
void scripting::TStyle::InitializeStyleNAnim() // FUNCTION: SHH 0x111af3a0
{
	InitializeStyle5Anim();
}


// Needs two sets of four directional animations. The throttle blends between the sets.
void scripting::TStyle::InitializeStyle8Anim() // FUNCTION: SHH 0x111af3c0
{
	ASSERT(m_animRef.Length() == 8);
	m_children.Reserve(2);

	for (int i = 0; i < 2; ++i)
	{
		m_children.Add(TStyle());

		for (int j = 0; j < 4; ++j)
			m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i * 4 + j]);

		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_4ANIM);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}

}

// Needs two sets of five animations, each with four directions and a center. The throttle blends between the
// sets.
void scripting::TStyle::InitializeStyle8AnimAndCenter() // FUNCTION: SHH 0x111af590
{
	ASSERT(m_animRef.Length() == 10);
	m_children.Reserve(2);

	for (int i = 0; i < 2; ++i)
	{
		m_children.Add(TStyle());

		for (int j = 0; j < 5; ++j)
			m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i * 5 + j]);

		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_4ANIM_AND_CENTER);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}
}


// Same as above, but all animations are added on top of other ones.
void scripting::TStyle::InitializeStyle8AnimAndCenterAdditive() // FUNCTION: SHH 0x111af760
{
	ASSERT(m_animRef.Length() == 10);
	m_children.Reserve(2);

	for (int i = 0; i < 2; ++i)
	{
		m_children.Add(TStyle());

		for (int j = 0; j < 5; ++j)
			m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i * 5 + j]);

		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_4ANIM_AND_CENTER_ADDITIVE);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}
}


// Needs the center, left and right animation, followed by the aim poses for each of them in the same order.
void scripting::TStyle::InitializeStyle15Anim() // FUNCTION: SHH 0x111af930
{
	ASSERT(m_animRef.Length() == 6);
	m_children.Reserve(3);

	for (int i = 0; i < 3; ++i)
	{
		m_children.Add(TStyle());
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i]);
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i + 3]);
		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_5ANIM);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}

}


// Needs four directional animations, followed by the aim poses for each of them in the same order.
void scripting::TStyle::InitializeStyle20Anim() // FUNCTION: SHH 0x111afb20
{
	ASSERT(m_animRef.Length() == 8);
	m_children.Reserve(4);

	for (int i = 0; i < 4; ++i)
	{
		m_children.Add(TStyle());
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i]);
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i + 4]);
		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_5ANIM);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}

}

// Needs four directional animations and a center, followed by the aim poses for each of the five in the same
// order.
void scripting::TStyle::InitializeStyle20AnimAndCenter() // FUNCTION: SHH 0x111afd10
{
	ASSERT(m_animRef.Length() == 10);
	m_children.Reserve(5);


	for (int i = 0; i < 5; ++i)
	{
		m_children.Add(TStyle());
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i]);
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i + 5]);
		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_5ANIM);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}
}


// Needs two sets of ten animations, each as for the style above. The throttle blends between the sets.
void scripting::TStyle::InitializeStyle40AnimAndCenter() // FUNCTION: SHH 0x111aff00
{
	ASSERT(m_animRef.Length() == 20);
	m_children.Reserve(2);

	for (int i = 0; i < 2; ++i)
	{
		m_children.Add(TStyle());
		for (int j = 0; j < 10; ++j)
			m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i * 10 + j]);
		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_20ANIM_AND_CENTER);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}
}

// Adds the style's animations to a slot that starts to play. UpdateWeight() then sets how they blend. Most
// styles with several animations play them from start to end and ignore startTime and endTime. tweenTicks and
// looping have no effect here.
void scripting::TStyle::InitializeMesh(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b00d0
{
	ASSERT(playstate->m_numAnimations < MAX_SLOT_ANIM);
	ASSERT(playstate->m_numAnimations >= 0);

	switch (m_type)
	{

	case SEQ_STYLE_NONE:
		InitializeMesh1Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;



	case SEQ_STYLE_1ADDITIVE:
		InitializeMesh1Additive(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_2POSE:
		InitializeMesh2Pose(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;


	case SEQ_STYLE_1ANIM_AND_1ADDITIVE:
		InitializeMesh2Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;



	case SEQ_STYLE_2ANIM:
		InitializeMesh2Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_3ANIM:
		InitializeMesh3Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_4ANIM:
		InitializeMesh4Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_4ANIM_AND_CENTER:
	case SEQ_STYLE_4ANIM_AND_CENTER_ADDITIVE:
		InitializeMesh4AnimAndCenter(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_5ANIM:
		InitializeMesh5Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_N_ANIM:
		InitializeMeshNAnim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_8ANIM:
		InitializeMesh8Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_8ANIM_AND_CENTER:
	case SEQ_STYLE_8ANIM_AND_CENTER_ADDITIVE:
		InitializeMesh8AnimAndCenter(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_15ANIM:
		InitializeMesh15Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_20ANIM:
		InitializeMesh20Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_20ANIM_AND_CENTER:
		InitializeMesh20AnimAndCenter(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_40ANIM_AND_CENTER:
		InitializeMesh40AnimAndCenter(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	default:
		ASSERTMSG(0, "Unknown style type");
		break;
	}

	ASSERT(playstate->m_numAnimations < MAX_SLOT_ANIM);
	ASSERT(playstate->m_numAnimations >= 0);
}

// Adds a single animation and remembers its place in the slot, to change its weight later.
void scripting::TStyle::InitializeMesh1Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b05a0
{
	ASSERT(m_animRef.Length() == 1);

	m_animIndex = TGMAnimMesh::AddAnimation(*playstate, m_animRef[0].hAnim, 1.0f, skipTicks, startTime, endTime, 1.0f);

	ASSERT(m_animIndex >= 0);
	ASSERT(m_animIndex < MAX_SLOT_ANIM);
}

// Same as above, but the animation is added on top of the others.
void scripting::TStyle::InitializeMesh1Additive(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b06a0
{
	InitializeMesh1Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
	playstate->m_entries[m_animIndex].m_additive = true;
}

// Adds an animation that holds two poses. It stands still, and its pose is added on top of the others.
void scripting::TStyle::InitializeMesh2Pose(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b06f0
{
	InitializeMesh1Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
	playstate->m_entries[m_animIndex].m_additive = true;
	playstate->m_entries[m_animIndex].m_speed = 0.0f;
}

// Adds the additive animation in the given time range and the base animation in full. Nothing calls it:
// InitializeMesh() uses the version for two animations instead.
void scripting::TStyle::InitializeMesh1AnimAnd1Additive(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b0760
{
	ASSERT(m_animRef.Length() == 2);

	m_children.At(0).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);

	startTime = 0.0f;
	endTime = -1.0f;


	m_children.At(1).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
}

// Adds both animations in full. The second one plays at a speed that makes it as long as the first.
void scripting::TStyle::InitializeMesh2Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b0840
{
	ASSERT(m_animRef.Length() == 2);

	startTime = 0.0f;
	endTime = -1.0f;




	for (int i = 0; i < 2; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);



	float mainLength = m_children[0].GetLength();
	float syncLength = m_children[1].GetLength();
	ASSERT(playstate->m_entries[0].m_speed == 1.0f);
	m_children.At(1).SetSpeed(playstate, syncLength / mainLength);
	m_children.At(1).SetSyncToDriver(playstate, true);

}
// Adds the three animations. The left and right ones follow the timing of the center.
void scripting::TStyle::InitializeMesh3Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b09c0
{
	ASSERT(m_animRef.Length() == 3);



	for (int i = 0; i < 3; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
	m_children.At(1).SetSyncToDriver(playstate, true);
	m_children.At(2).SetSyncToDriver(playstate, true);
	ASSERT(m_children.Length() == 3);
}

// Adds the four directional animations in full. The other three follow the timing of the first.
void scripting::TStyle::InitializeMesh4Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b0ad0
{
	ASSERT(m_animRef.Length() == 4);

	startTime = 0.0f;
	endTime = -1.0f;




	for (int i = 0; i < 4; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
	m_children.At(1).SetSyncToDriver(playstate, true);
	m_children.At(2).SetSyncToDriver(playstate, true);
	m_children.At(3).SetSyncToDriver(playstate, true);
	ASSERT(m_children.Length() == 4);
}

// Adds the five animations in full. The directions share one timing, and the center has its own.
void scripting::TStyle::InitializeMesh4AnimAndCenter(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b0c10
{
	ASSERT(m_animRef.Length() == 5);

	startTime = 0.0f;
	endTime = -1.0f;




	for (int i = 0; i < 5; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
	m_children.At(1).SetSyncToDriver(playstate, true);
	m_children.At(2).SetSyncToDriver(playstate, true);
	m_children.At(3).SetSyncToDriver(playstate, true);



	ASSERT(m_children.Length() == 5);
}

// Adds the base animation and its aim poses, which stand still. UpdateWeight5Anim() picks the pose.
void scripting::TStyle::InitializeMesh5Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b0d50
{

	ASSERT(m_animRef.Length() == 2);


	m_children.At(0).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);

	m_children.At(1).InitializeMesh(playstate, tweenTicks, skipTicks, 0.0f, -1.0f, looping);
	m_children.At(1).SetSpeed(playstate, 0.0f);

	ASSERT(m_children.Length() == 2);

}

// Adds the base animation and its aim poses, which stand still. UpdateWeightNAnim() picks the pose.
void scripting::TStyle::InitializeMeshNAnim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b0e60
{

	ASSERT(m_animRef.Length() == 2);


	m_children.At(0).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);

	m_children.At(1).InitializeMesh(playstate, tweenTicks, skipTicks, 0.0f, -1.0f, looping);
	m_children.At(1).SetSpeed(playstate, 0.0f);

	ASSERT(m_children.Length() == 2);

}


// Adds both sets of four animations in full. The second set follows the timing of the first.
void scripting::TStyle::InitializeMesh8Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b0f70
{
	ASSERT(m_animRef.Length() == 8);

	startTime = 0.0f;
	endTime = -1.0f;




	for (int i = 0; i < 2; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
	m_children.At(1).SetSyncToDriver(playstate, true);

}

// Adds both sets of five animations in full. The directions of the second set follow the timing of the first;
// its center does so only in the additive style.
void scripting::TStyle::InitializeMesh8AnimAndCenter(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b1040
{
	ASSERT(m_animRef.Length() == 10);

	startTime = 0.0f;
	endTime = -1.0f;




	for (int i = 0; i < 2; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
	m_children.At(1).SetSyncToDriver(playstate, true);

}


// Adds the three animations with their aim poses. The left and right ones follow the timing of the center.
void scripting::TStyle::InitializeMesh15Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b1110
{
	ASSERT(m_animRef.Length() == 6);

	startTime = 0.0f;
	endTime = -1.0f;




	for (int i = 0; i < 3; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
	m_children.At(1).SetSyncToDriver(playstate, true);
	m_children.At(2).SetSyncToDriver(playstate, true);

}

// Adds the four directional animations with their aim poses. The other three directions follow the timing of
// the first.
void scripting::TStyle::InitializeMesh20Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b1200
{
	ASSERT(m_animRef.Length() == 8);

	startTime = 0.0f;
	endTime = -1.0f;




	for (int i = 0; i < 4; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
	m_children.At(1).SetSyncToDriver(playstate, true);
	m_children.At(2).SetSyncToDriver(playstate, true);
	m_children.At(3).SetSyncToDriver(playstate, true);

}

// Adds the directional animations and the center with their aim poses. The directions share one timing, and the
// center has its own.
void scripting::TStyle::InitializeMesh20AnimAndCenter(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b1310
{

	ASSERT(m_animRef.Length() == 10);

	startTime = 0.0f;
	endTime = -1.0f;





	for (int i = 0; i < 5; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);

	m_children.At(1).SetSyncToDriver(playstate, true);
	m_children.At(2).SetSyncToDriver(playstate, true);
	m_children.At(3).SetSyncToDriver(playstate, true);



}

// Adds both sets of ten animations. The directions of the second set follow the timing of the first, and its
// speed makes it equally long.
void scripting::TStyle::InitializeMesh40AnimAndCenter(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b1420
{

	ASSERT(m_animRef.Length() == 20);

	startTime = 0.0f;
	endTime = -1.0f;




	for (int i = 0; i < 2; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);

	m_children.At(1).SetSyncToDriver(playstate, true);



	float mainLength = m_children[0].GetLength();
	float syncLength = m_children[1].GetLength();
	ASSERT(playstate->m_entries[0].m_speed == 1.0f);
	m_children.At(1).SetSpeed(playstate, syncLength / mainLength);
}

// Sets the weights from the blend settings, times styleweight. Skips SEQ_STYLE_1ANIM_AND_1ADDITIVE.
void scripting::TStyle::UpdateWeight(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b15a0
{
	switch (m_type)
	{
	case SEQ_STYLE_NONE:
	case SEQ_STYLE_1ADDITIVE:
		UpdateWeight1Anim(playstate, styleweight);
		break;
	case SEQ_STYLE_2POSE:
		UpdateWeight2Pose(playstate, styleweight);
		break;
	case SEQ_STYLE_2ANIM:
	case SEQ_STYLE_8ANIM:
	case SEQ_STYLE_8ANIM_AND_CENTER:
	case SEQ_STYLE_8ANIM_AND_CENTER_ADDITIVE:
	case SEQ_STYLE_40ANIM_AND_CENTER:
		UpdateWeight2Anim(playstate, styleweight);
		break;
	case SEQ_STYLE_3ANIM:
	case SEQ_STYLE_15ANIM:
		UpdateWeight3Anim(playstate, styleweight);
		break;
	case SEQ_STYLE_4ANIM:
	case SEQ_STYLE_20ANIM:
		UpdateWeight4Anim(playstate, styleweight);
		break;
	case SEQ_STYLE_4ANIM_AND_CENTER:
	case SEQ_STYLE_4ANIM_AND_CENTER_ADDITIVE:
	case SEQ_STYLE_20ANIM_AND_CENTER:
		UpdateWeight4AnimAndCenter(playstate, styleweight);
		break;
	case SEQ_STYLE_5ANIM:
		UpdateWeight5Anim(playstate, styleweight);
		break;
	case SEQ_STYLE_N_ANIM:
		UpdateWeightNAnim(playstate, styleweight);
		break;
	}
}
// Gives the style's only animation the whole of styleweight.
void scripting::TStyle::UpdateWeight1Anim(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b16c0
{
	ASSERT(m_animIndex < MAX_SLOT_ANIM);
	ASSERT(m_animIndex >= 0);

	playstate->m_entries[m_animIndex].m_weight = styleweight;
}
// Sets the blend between two animations or two sets: 0 is only the first, 1 is only the second.
void scripting::TStyle::SetParams2Anim(float x) // FUNCTION: SHH 0x111b1750
{
	x_2Anim = MClamp(x, 0.0, 1.0);
}

// Meant to set the strength of the added animation, but UpdateWeight() skips that style.
void scripting::TStyle::SetParams1AnimAnd1Additive(float x) // FUNCTION: SHH 0x111b17c0
{
	SetParams2Anim(x);
}
// Weights the added animation by the blend setting and the base fully. Nothing calls it.
void scripting::TStyle::UpdateWeight1AnimAnd1Additive(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b17e0
{
	ASSERT(m_type == SEQ_STYLE_1ANIM_AND_1ADDITIVE);

	m_children[0].UpdateWeight(playstate, x_2Anim);
	m_children.At(1).UpdateWeight(playstate, 1.0f);
}
// Shows frame 1 of the pose animation for positive settings, frame 2 for negative. Ignores styleweight.
void scripting::TStyle::UpdateWeight2Pose(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b1870
{
	ASSERT(m_type == SEQ_STYLE_2POSE);



	if (x_3Anim < 0.0f)
	{
		SetTime(playstate, TTickTime::m_tickTime * 2.0);
	}
	else
	{
		SetTime(playstate, TTickTime::m_tickTime * 1.0);
	}

	playstate->m_entries[m_animIndex].m_weight = MAbs(x_3Anim);



}
// Splits the weight between the two animations or sets.
void scripting::TStyle::UpdateWeight2Anim(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b1970
{
	ASSERT(m_type == SEQ_STYLE_2ANIM || m_type == SEQ_STYLE_8ANIM || m_type == SEQ_STYLE_8ANIM_AND_CENTER || m_type == SEQ_STYLE_8ANIM_AND_CENTER_ADDITIVE || m_type == SEQ_STYLE_40ANIM_AND_CENTER);

	float x = x_2Anim;
	float invX = 1.0 - x;


	m_children.At(0).UpdateWeight(playstate, styleweight * invX);
	m_children.At(1).UpdateWeight(playstate, styleweight * x);

}
// Sets the blend of three animations: -1 is left, 0 is the center and 1 is right.
void scripting::TStyle::SetParams3Anim(float x) // FUNCTION: SHH 0x111b1a60
{
	x_3Anim = MClamp(x, -1.0, 1.0);
}

// Picks one of the two poses by the sign of x and sets its strength, from 0 to 1, by the size of x.
void scripting::TStyle::SetParams2Pose(float x) // FUNCTION: SHH 0x111b1ad0
{
	SetParams3Anim(x);
}
// Splits the weight between the center and either the left or the right animation.
void scripting::TStyle::UpdateWeight3Anim(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b1af0
{
	ASSERT(m_type == SEQ_STYLE_3ANIM || m_type == SEQ_STYLE_15ANIM);

	float weightRight = x_3Anim;
	float weightLeft = -weightRight;
	float weightCenter;



	if (weightRight < 0.0f)
	{

		weightRight = 0.0f;


		weightCenter = 1.0 - weightLeft;
	}
	else
	{
		weightLeft = 0.0f;
		weightCenter = 1.0 - weightRight;
	}

	m_children.At(0).UpdateWeight(playstate, styleweight * weightCenter);
	m_children.At(1).UpdateWeight(playstate, styleweight * weightLeft);
	m_children.At(2).UpdateWeight(playstate, styleweight * weightRight);
}
// Sets the direction in degrees, from -180 to 180, for the styles with four directional animations.
void scripting::TStyle::SetParams4Anim(float angle) // FUNCTION: SHH 0x111b1c50
{
	ASSERT(-180.0f <= angle);
	ASSERT(angle <= 180.0f);
	angle_4Anim = angle;
}

// Splits the weight between the two directional animations on either side of the current angle.
void scripting::TStyle::UpdateWeight4Anim(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b1ce0
{
	ASSERT(m_type == SEQ_STYLE_4ANIM || m_type == SEQ_STYLE_20ANIM);







	float A = 0.0f, B = 0.0f, C = 0.0f, D = 0.0f;




	if (angle_4Anim < -90.0f)
	{
		D = (angle_4Anim + 180.0f) / 90.0f;
		C = 1.0 - D;
	}
	else if (angle_4Anim < 0.0f)
	{
		A = (angle_4Anim + 90.0f) / 90.0f;
		D = 1.0 - A;
	}
	else if (angle_4Anim < 90.0f)
	{
		B = angle_4Anim / 90.0f;
		A = 1.0 - B;
	}
	else
	{
		C = (angle_4Anim - 90.0f) / 90.0f;
		B = 1.0 - C;
	}

	ASSERT(A + B + C + D == 1.0f);

	m_children.At(0).UpdateWeight(playstate, styleweight * A);
	m_children.At(1).UpdateWeight(playstate, styleweight * B);
	m_children.At(2).UpdateWeight(playstate, styleweight * C);
	m_children.At(3).UpdateWeight(playstate, styleweight * D);
}
// Sets a position between the four directions. Both axes go from -1 to 1, with the center at (0, 0).
void scripting::TStyle::SetParams4AnimAndCenter(float x, float y) // FUNCTION: SHH 0x111b1fb0
{
	x_4AnimAndCenter = MClamp(x, -1.0, 1.0);
	y_4AnimAndCenter = MClamp(y, -1.0, 1.0);
}
// Weights the directions by the position. The center gets the rest, which can be negative in the corners.
void scripting::TStyle::UpdateWeight4AnimAndCenter(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b2090
{
	ASSERT(m_type == SEQ_STYLE_4ANIM_AND_CENTER || m_type == SEQ_STYLE_20ANIM_AND_CENTER || m_type == SEQ_STYLE_4ANIM_AND_CENTER_ADDITIVE);







	float yPos = y_4AnimAndCenter;
	float xPos = x_4AnimAndCenter;
	float yNeg = -y_4AnimAndCenter;
	float xNeg = -x_4AnimAndCenter;

	if (yPos < 0.0f)
		yPos = 0.0f;
	else
		yNeg = 0.0f;

	if (xPos < 0.0f)
		xPos = 0.0f;
	else
		xNeg = 0.0f;

	float center = 1.0 - (yPos + xPos + yNeg + xNeg);

	m_children.At(0).UpdateWeight(playstate, styleweight * yPos);
	m_children.At(1).UpdateWeight(playstate, styleweight * xPos);
	m_children.At(2).UpdateWeight(playstate, styleweight * yNeg);
	m_children.At(3).UpdateWeight(playstate, styleweight * xNeg);
	m_children.At(4).UpdateWeight(playstate, styleweight * center);
}

// Sets the aim for the styles with aim poses. Both axes go from -1 to 1, with straight ahead at (0, 0).
void scripting::TStyle::SetParams5Anim(float x, float y) // FUNCTION: SHH 0x111b22b0
{
	x_5Anim = MClamp(x, -1.0, 1.0);
	y_5Anim = MClamp(y, -1.0, 1.0);
}
// Picks the pose for the aim, from frames 1 to 5 clockwise from the top left. Its weight grows to the edge.
void scripting::TStyle::UpdateWeight5Anim(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b2390
{
	ASSERT(m_type == SEQ_STYLE_5ANIM);




















	float w = 0.0f;
	float t = 0.0f;


	float ax = MAbs(x_5Anim);
	float ay = MAbs(y_5Anim);



	if (ax == 0.0f && ay == 0.0f)
	{
	}
	else if (x_5Anim >= ay)
	{
		t = 0.5 - y_5Anim * 0.5 / ax;
		t += 2.0;
		w = ax;
	}
	else if (y_5Anim <= -ax)
	{
		t = 0.5 - x_5Anim * 0.5 / ay;
		t += 3.0;
		w = ay;
	}
	else if (x_5Anim <= -ay)
	{
		t = y_5Anim * 0.5 / ax + 0.5;
		t += 4.0;
		w = ax;
	}
	else if (y_5Anim >= ax)
	{
		t = x_5Anim * 0.5 / ay + 0.5;
		t += 1.0;
		w = ay;
	}
	// statement
	else
	{
		ASSERT(0);
	}



	t *= TTickTime::m_tickTime;
	m_children.At(0).UpdateWeight(playstate, styleweight);
	m_children.At(1).UpdateWeight(playstate, styleweight * w);
	m_children.At(1).SetTime(playstate, t);
}
// Sets how many aim poses lie on each side of the aim square. Two sides share the pose in their corner.
void scripting::TStyle::SetNumberOfPoseFrames(int top, int right, int bottom, int left) // FUNCTION: SHH 0x111b2700
{
	PosesCounts[0] = top; PosesCounts[1] = right;
	PosesCounts[2] = bottom; PosesCounts[3] = left;
}
void scripting::TStyle::SetParamsNAnim(float x, float y) // FUNCTION: SHH 0x111b2730
{
	SetParams5Anim(x, y);
}
// Same as UpdateWeight5Anim(), but with the number of poses per side from SetNumberOfPoseFrames().
void scripting::TStyle::UpdateWeightNAnim(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b2750
{
	ASSERT(m_type == SEQ_STYLE_N_ANIM);




















	float w = 0.0f;
	float t = 0.0f;


	float ax = MAbs(x_5Anim);
	float ay = MAbs(y_5Anim);



	if (ax == 0.0f && ay == 0.0f)
	{
	}









	else if (x_5Anim >= ay)
	{

		t = (PosesCounts[1] - 1) * 0.5f * (2.0f - (y_5Anim / ax + 1.0f));

		t += PosesCounts[0];


		w = ax;
	}
	else if (y_5Anim <= -ax)
	{

		t = (PosesCounts[2] - 1) * 0.5f * (2.0f - (x_5Anim / ay + 1.0f));

		t += PosesCounts[0] + PosesCounts[1] - 1;


		w = ay;
	}



	else if (x_5Anim <= -ay)
	{

		t = (PosesCounts[3] - 1) * 0.5f * (y_5Anim / ax + 1.0f);

		t += PosesCounts[0] + PosesCounts[2] + PosesCounts[1] - 2;


		w = ax;
	}



	else if (y_5Anim >= ax)
	{



		t = (PosesCounts[0] - 1) * 0.5f * (x_5Anim / ay + 1.0f);
		t += 1.0f;
		w = ay;
	}
	else
		ASSERT(0);






























	t *= TTickTime::m_tickTime;
	t = MClamp(t, 0.0, MMin(GetLength(), m_children[1].GetLength()));
	m_children.At(0).UpdateWeight(playstate, styleweight);
	m_children.At(1).UpdateWeight(playstate, styleweight * w);

	m_children.At(1).SetTime(playstate, t);
}
// Sets the direction in degrees and the blend between the two sets of animations.
void scripting::TStyle::SetParams8Anim(float angle, float throttle) // FUNCTION: SHH 0x111b2c00
{
	SetParams2Anim(throttle);
	SetParams4Anim(angle);
}
// Sets the position between the directions and the blend between the two sets of animations.
void scripting::TStyle::SetParams8AnimAndCenter(float x, float y, float throttle) // FUNCTION: SHH 0x111b2c20
{
	SetParams2Anim(throttle);
	SetParams4AnimAndCenter(x, y);
}
// Sets the blend between left, center and right, and the aim.
void scripting::TStyle::SetParams15Anim(float x, float aimX, float aimY) // FUNCTION: SHH 0x111b2c50
{
	SetParams3Anim(x);
	SetParams5Anim(aimX, aimY);
}

// Sets the direction in degrees and the aim.
void scripting::TStyle::SetParams20Anim(float angle, float x, float y) // FUNCTION: SHH 0x111b2c80
{
	SetParams4Anim(angle);
	SetParams5Anim(x, y);
}

// Sets the position between the directions and the aim.
void scripting::TStyle::SetParams20AnimAndCenter(float movex, float movey, float aimx, float aimy) // FUNCTION: SHH 0x111b2cb0
{
	SetParams4AnimAndCenter(movex, movey);
	SetParams5Anim(aimx, aimy);
}

// Sets the blend between the two sets of animations, the position between the directions, and the aim.
void scripting::TStyle::SetParams40AnimAndCenter(float throttle, float movex, float movey, float aimx, float aimy) // FUNCTION: SHH 0x111b2ce0
{
	SetParams2Anim(throttle);
	SetParams4AnimAndCenter(movex, movey);
	SetParams5Anim(aimx, aimy);
}




// FUNCTION: SHH 0x111b4820 ??0TStyle@scripting@@QAE@ABU01@@Z
// FUNCTION: SHH 0x111b5550 ??4TStyle@scripting@@QAEAAU01@ABU01@@Z

// Explicit instantiations emitted by this unit.
// FUNCTION: SHH 0x111b4320 ?Clear@?$TArray@UTAnimRef@TStyle@scripting@@@@QAEXXZ

// FUNCTION: SHH 0x111b43c0 ?Add@?$TArray@UTAnimRef@TStyle@scripting@@@@QAEHABUTAnimRef@TStyle@scripting@@@Z

// FUNCTION: SHH 0x111b4530 ?Reset@?$TArray@UTStyle@scripting@@@@QAEXXZ

// FUNCTION: SHH 0x111b45f0 ?Add@?$TArray@UTStyle@scripting@@@@QAEHABUTStyle@scripting@@@Z

// FUNCTION: SHH 0x111b4900 ??0?$TArray@UTAnimRef@TStyle@scripting@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x111b49d0 ?Expand@?$TArray@UTAnimRef@TStyle@scripting@@@@AAEXH@Z

// FUNCTION: SHH 0x111b4a70 ?MoveToNewBuffer@?$TArray@UTAnimRef@TStyle@scripting@@@@AAEXXZ

// FUNCTION: SHH 0x111b4b50 ??0?$TArray@UTStyle@scripting@@@@QAE@ABU0@@Z

// FUNCTION: SHH 0x111b4c20 ?At@?$TArray@UTStyle@scripting@@@@QAEAAUTStyle@scripting@@H@Z

// FUNCTION: SHH 0x111b4d10 ?SetAllocLength@?$TArray@UTStyle@scripting@@@@QAEXH@Z

// FUNCTION: SHH 0x111b4e80 ?Expand@?$TArray@UTStyle@scripting@@@@AAEXH@Z

// FUNCTION: SHH 0x111b4f20 ?MoveToNewBuffer@?$TArray@UTStyle@scripting@@@@AAEXXZ

// FUNCTION: SHH 0x111b4fa0 ?Add@?$TArray@UTAnimRef@TStyle@scripting@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x111b5030 ?SetAllocLength@?$TArray@UTAnimRef@TStyle@scripting@@@@QAEXH@Z

// FUNCTION: SHH 0x111b5270 ?Allocate@?$TArray@UTAnimRef@TStyle@scripting@@@@CAPAUTAnimRef@TStyle@scripting@@H@Z

// FUNCTION: SHH 0x111b52c0 ?Add@?$TArray@UTStyle@scripting@@@@QAEXABU1@@Z

// FUNCTION: SHH 0x111b5350 ?Erase@?$TArray@UTStyle@scripting@@@@QAEXPAUTStyle@scripting@@0@Z

// FUNCTION: SHH 0x111b5440 ?Allocate@?$TArray@UTStyle@scripting@@@@CAPAUTStyle@scripting@@H@Z

// FUNCTION: SHH 0x111b5610 ??4?$TArray@UTAnimRef@TStyle@scripting@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x111b56f0 ?Erase@?$TArray@UTAnimRef@TStyle@scripting@@@@QAEXPAUTAnimRef@TStyle@scripting@@0@Z

// FUNCTION: SHH 0x111b5800 ??$Add@PBUTAnimRef@TStyle@scripting@@@?$TArray@UTAnimRef@TStyle@scripting@@@@QAEXPBUTAnimRef@TStyle@scripting@@0@Z

// FUNCTION: SHH 0x111b5840 ??4?$TArray@UTStyle@scripting@@@@QAEAAU0@ABU0@@Z

// FUNCTION: SHH 0x111b5920 ??$Add@PBUTStyle@scripting@@@?$TArray@UTStyle@scripting@@@@QAEXPBUTStyle@scripting@@0@Z

// FUNCTION: SHH 0x111b5a20 ?Reset@?$TArray@UTAnimRef@TStyle@scripting@@@@QAEXXZ

// FUNCTION: SHH 0x111b5490 ??$UninitializedCopy@PAUTStyle@scripting@@PAU12@@opt@@YAXPAUTStyle@scripting@@00@Z
// FUNCTION: SHH 0x111b5960 ??$MoveOpt@PAUTStyle@scripting@@PAU12@@detail@opt@@YAXPAUTStyle@scripting@@00U?$IsPODTag@$0A@@01@@Z
