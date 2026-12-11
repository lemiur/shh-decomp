#include "../Slayer/Standard/StdOperatorNew.h"
#include "../Slayer/Tools/HavokTools/HavokSystemApi.h"
#include "../Slayer/Standard/StdString.h"
#include "../Slayer/Standard/StdFile.h"
#include "../Slayer/Standard/StdSimple.h"
#include "../Slayer/Engine/EAnimation/HavokAnimationAPI.h"
#include "../SrcCore/GHavokPhysics/HavokDebugger.h"

class hkLoader : public hkReferencedObject
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SERIALIZE);
	hkLoader() {}
	virtual ~hkLoader();
	hkRootLevelContainer* load(const char* filename);
	hkArray<hkResource*> m_loadedData;
};

// Rewrites a Havok animation file as native packfiles for the PC (MSVC), Xbox 360 and PS3 layouts.
bool HavokAnimationAPI::PostProcessHKRootLevelContainer(const char* filename, unsigned char bVerbose) // FUNCTION: SHH 0x10fceb20
{
	if (StdFile::GetReadOnly(filename))
	{
		Warning(WARNING_MiscArt, TString("%s is read only. No post-process!", filename));
		return false;
	}
	TString inExt(filename);
	inExt.Path_GetExt();
	if (inExt != ".hks" && inExt != ".hka")
	{
		Warning(WARNING_MiscArt, TString("Can't post-process data file with ext %s!", inExt.GetBufPtr()));
		return false;
	}
	hkLoader resLoader;
	hkRootLevelContainer* pLoadedRoot = resLoader.load(filename);
	if (!pLoadedRoot)
	{
		Warning(WARNING_MiscArt, TString("Failed to load %s for post-process!", filename));
		return false;
	}
	if (pLoadedRoot->m_numNamedVariants <= 1)
	{
		Warning(WARNING_MiscArt, TString("%s contains only one animData, %s. No process!", filename, pLoadedRoot->m_namedVariants[0].getName()));
		return true;
	}
	hkRootLevelContainer::NamedVariant variant;
	bool found = false;
	for (int i = 0; i < pLoadedRoot->m_numNamedVariants; i++)
	{
		if (StrICmp(pLoadedRoot->m_namedVariants[i].getName(), "Animation Container") == 0)
		{
			variant.set(pLoadedRoot->m_namedVariants[i].getName(), pLoadedRoot->m_namedVariants[i].getVariant().m_object, *pLoadedRoot->m_namedVariants[i].getVariant().m_class);
			found = true;
			break;
		}
	}
	if (!found)
	{
		Warning(WARNING_MiscArt, TString("File %s contains no animation containers!", filename));
		return false;
	}
	hkRootLevelContainer singleRoot;
	singleRoot.m_numNamedVariants = 1;
	singleRoot.m_namedVariants = &variant;
	hkPackfileWriter* packfileWriter = operator_new::Instantiate<hkBinaryPackfileWriter>();
	packfileWriter->setContents(&singleRoot, hkRootLevelContainerClass, 0);
	hkPackfileWriter::Options opts;
	opts.m_writeMetaInfo = false;
	TString basePath(filename);
	basePath.Path_StripExt();
	hkOstream winStream(filename);
	opts.m_layout = hkStructureLayout::MsvcWin32LayoutRules;
	hkResult retVal = packfileWriter->save(winStream.getStreamWriter(), opts);
	if (retVal == HK_FAILURE)
		return retVal == HK_SUCCESS ? true : false;
	TString platformFile(basePath);
	if (inExt == ".hks")
		platformFile += ".x2_hks";
	else if (inExt == ".hka")
		platformFile += ".x2_hka";
	if (StdFile::GetReadOnly(platformFile.GetBufPtr()))
	{
		Warning(WARNING_MiscArt, TString("%s is read only. No post-process!", platformFile.GetBufPtr()));
		return false;
	}
	else
	{
		hkOstream xenonStream(platformFile.GetBufPtr());
		opts.m_layout = hkStructureLayout::Xbox360LayoutRules;
		retVal = packfileWriter->save(xenonStream.getStreamWriter(), opts);
		if (retVal == HK_FAILURE)
			return retVal == HK_SUCCESS ? true : false;
	}
	platformFile = basePath;
	if (inExt == ".hks")
		platformFile += ".ps3_hks";
	else if (inExt == ".hka")
		platformFile += ".ps3_hka";
	if (StdFile::GetReadOnly(platformFile.GetBufPtr()))
	{
		Warning(WARNING_MiscArt, TString("%s is read only. No post-process!", platformFile.GetBufPtr()));
		return false;
	}
	else
	{
		hkOstream ps3Out(platformFile.GetBufPtr());
		hkStructureLayout::LayoutRules ps3Rules;
		ps3Rules.m_bytesInPointer = 4;
		ps3Rules.m_littleEndian = 0;
		ps3Rules.m_reusePaddingOptimization = 1;
		ps3Rules.m_emptyBaseClassOptimization = 1;
		opts.m_layout = ps3Rules;
		retVal = packfileWriter->save(ps3Out.getStreamWriter(), opts);
	}
	if (packfileWriter)
	{
		packfileWriter->removeReference();
		packfileWriter = 0;
	}
	return retVal == HK_SUCCESS ? true : false;
}

// FUNCTION: SHH 0x10fcfbb0 ??_GhkLoader@@UAEPAXI@Z
// FUNCTION: SHH 0x10fcfbf0 ??3hkLoader@@SAXPAX@Z

// FUNCTION: SHH 0x10fcfc40 ??$Instantiate@VhkBinaryPackfileWriter@@@operator_new@@YAPAVhkBinaryPackfileWriter@@XZ
template hkBinaryPackfileWriter* operator_new::Instantiate<hkBinaryPackfileWriter>();
// FUNCTION: SHH 0x10fcfcf0 ??3hkPackfileWriter@@SAXPAX@Z
