#ifndef FXTEMPLATE_H
#define FXTEMPLATE_H

#include "StdRTTI.h"
#include "StdString.h"

struct TArchive;
struct TOptionsList;

enum TFXType
{
	FXNONE = 0,
	FXPARTICLE = 1,
	FXMESH = 2,
	FXSTRIP = 3,
	FXTOTAL = 4
};

struct TFXTemplate : public TRTTI
{
	RTTI_DECLARE_NO_ID(TFXTemplate, TRTTI) // FUNCTION: SHH 0x1101eea0 // FUNCTION: SHH 0x1101eed0 // FUNCTION: SHH 0x1101ef00
private:
	bool m_bLoaded;
	bool m_bModified;
public:
	TFXTemplate();

	virtual void Copy(const TFXTemplate& aSource);
	TFXTemplate& operator=(const TFXTemplate& aSource);
	virtual TFXType GetType() const = 0;
	virtual const char* GetName() const = 0;
	virtual void SetName(const char*) = 0;
	virtual bool IsNamed(const char*) const = 0;
	virtual bool PreCache() = 0;
	virtual void Serialize(TArchive&) = 0;
	void SetModified(bool);
	bool IsModified() const;
	void SetLoaded(bool bLoaded);
	bool IsLoaded() const;
	virtual TString toString() const;
	static void Setup();
	virtual void GetOptionsList(TOptionsList&) {}
	virtual void GetTemplateOptions(TOptionsList&) {}
	virtual void GetEmitterOptions(TOptionsList&) {}
	virtual void GetParticleOptions(TOptionsList&) {}



};

#endif
