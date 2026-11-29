#ifndef RNDTEXTUREPROCEDUREMANAGER_H
#define RNDTEXTUREPROCEDUREMANAGER_H

class TRndTextureProcedure;

class TRndTextureProcedureManager
{
	public: static void RegisterTextureProcedure(TRndTextureProcedure* pProcedure);

public:
	static void Update() { GetInstance().UpdateInternal(); }

private:
	static TRndTextureProcedureManager& GetInstance();
	void UpdateInternal();
};

#endif
