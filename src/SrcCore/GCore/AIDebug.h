#ifndef AIDEBUG_H
#define AIDEBUG_H

struct TAI;
template <class T> struct TArray;
struct TString;
struct TAIObjectBase
{
	TAIObjectBase();
	virtual ~TAIObjectBase();
	virtual void NotifyDatabaseRefreshed();
	virtual void RenderDebug(TAI* pAI) const;
	virtual void DebugText(TArray<TString>& text, TAI* pAI) const;
}; // sizeof 0x4

#endif
