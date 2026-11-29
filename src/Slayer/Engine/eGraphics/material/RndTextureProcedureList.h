#ifndef RNDTEXTUREPROCEDURELIST_H
#define RNDTEXTUREPROCEDURELIST_H

#include "RndTextureProcedure.h"

struct TRndTextureProcedureConstructor
{
	TRndTextureProcedure* operator()(TXMLPropertyFormatter& f, const char* name) const;
};

struct TRndTextureProcedureList
{
	void AddProcedure(TRndTextureProcedure* pProcedure);
	void RemoveProcedure(TRndTextureProcedure* pProcedure);
	TRndTextureProcedure* FindProcedure(TRndTextureProcedure::ProcedureType type);
	TRndTextureProcedure* FindProcedure(const TIDString& idsName);
	void PopulateFromXML(const char* filename);
	TArray<TRndTextureProcedure*> loadedProcedures;
	void XML_Serialize(TXMLPropertyFormatter& f);
	void ClearList();

private:
	friend class TRndTextureProcedureManager;
	TRndTextureProcedureList();
	~TRndTextureProcedureList();

	int m_ReferenceCount;
	TArray<TRndTextureProcedure*> m_ProcedureList;

public:
	void SynchronizeForMultithreading();
};

#endif
