#ifndef TARGETFINDER_H
#define TARGETFINDER_H
#include "../IInstancePtr.hpp"
#include "GO.h"
#include "StdDynArray.hpp"
#include "StdMathMatrix.h"
#include <algorithm>
#include "VariableOperationNames.h"
struct ICharacter;
struct IObject;
struct TGTargeterTransform;

enum ETargetType
{
	GTARGETTYPE_NONE = 0,
	GTARGETTYPE_CHARACTER = 1,
	GTARGETTYPE_PICKUP = 2,
	GTARGETTYPE_TRIGGERACTIVATE = 4,
	GTARGETTYPE_BREAKABLE = 8,
};

template <class T> struct IInstancePtr;

#include "GO.h"
#include "StdDynArray.h"

struct ICharacter;
struct IObject;

struct TGTargeterTransform
{
	TVector pos;
	TMatrix3 invRotation;
};

struct TGTargetProspect
{
	int id;
	unsigned int type;
	short angle;
	float xzDistSq;
	float y;
	float score;
};

struct TTargetFinder
{
	__declspec(align(16)) int m_Search;
	void SetTarget(int target) { m_idTarget = target; }
	void FindProspects(unsigned int mode, unsigned int type);
protected:
	void FindProspects(unsigned int mode, TArray<TGTargetProspect>& dProspects, unsigned int type);
public:
	int NumProspects(unsigned int mode) const { return m_dProspects[mode].Length(); }
	void FindCharacters();
	void UpdateCharacters();
	int NumCharacters() const { return m_dCharacters.Length(); }
	int GetCharacterId(int index) const
	{
		if (index < m_dCharacters.Length())
			return m_dCharacters.At(index).id;
		else
			return 0;
	}
	int GetClosestTarget(const TVector& direction, float cosAngle, int excludeTarget);
	int GetProspectId(unsigned int mode, int index) const
	{
		if (index < m_dProspects[mode].Length())
			return m_dProspects[mode].At(index).id;
		else
			return 0;
	}
	const TGTargetProspect* GetProspect(unsigned int mode, int index) const
	{
		if (index < m_dProspects[mode].Length())
		{
			return &m_dProspects[mode].At(index);
		}
		else
			return &m_defaultProspect;
	}
	int GetTarget() const;
	ICharacter* GetCharacterTarget() const;
	virtual void Tick(float elapsed);
	TTargetFinder(ICharacter* pCharacter);

	template <class T> void SortProspects(unsigned int mode, T& comparator)
	{
		SortProspects(m_dProspects[mode], comparator);
	}
	template <class T> void SortCharacters(T& comparator) { SortProspects(m_dCharacters, comparator); }
protected:
	ICharacter* m_pMe;
	int m_idTarget;
	TGTargetProspect m_defaultProspect;
	TArray<TGTargetProspect> m_dProspects[2];
	TProximity m_proximity[2];
	TArray<IObject*> m_dObjectList;
	TArray<TGTargetProspect> m_dCharacters;
	bool AddCharacterProspect(IObject* pObject, TGTargeterTransform& transform, TArray<TGTargetProspect>& prospectList);
	bool AddBreakableProspect(IObject* pObject, TGTargeterTransform& transform, TArray<TGTargetProspect>& prospectList);
	bool AddPickupProspect(IObject* pObject, TGTargetProspect& prospect, TArray<TGTargetProspect>& prospectList);

	template <class T> void SortProspects(TArray<TGTargetProspect>& dProspects, T& comparator)
	{
		for (int i = 0; i < dProspects.Length(); ++i)
		{
			dProspects[i].score = comparator.Score(dProspects[i]);
		}
		std::sort(dProspects.Begin(), dProspects.End(), comparator);
	}
};

#endif
