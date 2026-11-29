#ifndef STDGLOBALIDSTRINGTABLE_H
#define STDGLOBALIDSTRINGTABLE_H

struct TIDString;
namespace localization { struct TText; }
template <class T> struct TArray;

struct TStringTable
{
	static void Init();
	static void Reload();

	virtual int LoadLanguageTable(const char*, int) = 0;
	virtual void UnloadLanguageTable(int) = 0;
	virtual localization::TText GetLocalText(const TIDString&, int) const = 0;
	virtual int LoadNameTable(const char*, int) = 0;
	virtual const char* GetName(const TIDString&, int) const = 0;
	virtual void GetNameIDList(TArray<TIDString>&, int) const = 0;
	virtual void GetNameTableNames(TArray<const char*>&) const = 0;

protected:
	~TStringTable();
};

#endif
