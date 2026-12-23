#ifndef STDAUDIOPLAYER_H
#define STDAUDIOPLAYER_H
#include "XMLHeader.h"
#include "Lib/Common/StdAudioEmitter.h"
#include "StdAudioString.h"
#include "StdAudioError.h"
#include "StdAudioGroup.h"
#include "StdAudioPatchType.h"
#include "StdAudioLock.h"
#include "StdGlobalResource.h"

namespace StdAudio { struct StdAudioEvent; }
struct TXMLPropertyFormatter;
namespace StdAudio { struct StdAudioPlayer; }
namespace StdAudio { struct StdAudioContext; }
template <class T> struct THashMulti;
namespace StdAudio { struct StdAudioDecoder; }
namespace StdAudio { struct StdAudioSource; }
namespace StdAudio { struct StdAudioPatchByte; }
struct TStdFileHandle;

namespace StdAudio
{
struct StdAudioSource : public StdAudioEmitter
{
	StdAudioSource() : m_pParentPlayer(0) {} // FUNCTION: SHH 0x10c5c7f0
	virtual ~StdAudioSource() {} // FUNCTION: SHH 0x10c5c910
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c5c9c0
	static const char* XML_GetName() { return "StdAudioSource"; }
	StdAudioString m_FileName;
	virtual SA_ERROR Prebuffer() = 0;
	virtual SA_ERROR Prebuffer(StdAudioString) = 0;
	virtual unsigned int GetDataLength() = 0;
	virtual SA_ERROR ProcessEvent(StdAudioEvent*) = 0;
	virtual SA_ERROR Heartbeat(const double&) = 0;
	virtual void XML_Serialize(TXMLPropertyFormatter&) = 0;
	virtual SA_ERROR Attach() = 0;
	virtual SA_ERROR Detach() = 0;
	virtual SA_ERROR CreatePlugs() = 0;
	StdAudioPlayer* m_pParentPlayer;
	StdAudioSafeBool unk5C;
};

struct StdAudioSample : public StdAudioSource
{
	StdAudioSample();
	virtual ~StdAudioSample();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c5ca20
	static const char* XML_GetName() { return "StdAudioSample"; }
	virtual SA_ERROR Prebuffer();
	virtual SA_ERROR Prebuffer(StdAudioString fileName);
	virtual SA_ERROR ProcessEvent(StdAudioEvent* pCurrentEvent);
	virtual SA_ERROR Heartbeat(const double& timeToWork);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR CreatePlugs();
	virtual SA_ERROR Reset();
	virtual unsigned int GetDataLength();

protected:
	StdAudioObject* m_pBuffer;
	StdAudioPatchMinorType m_MinorType;
	unsigned int m_nReadHead;
	unsigned int m_Length;
	StdAudioPatchByte* m_pbOutput;
	char m_cFileName[512];
	TResource<StdAudioObject> m_rSampleMemory;
	SA_ERROR LoadAsStdFile();
	SA_ERROR LoadAsResource();
	void FreeBuffer();
};

struct StdAudioPlayer : public StdAudioTimeline
{
	StdAudioPlayer();
	virtual ~StdAudioPlayer();
	virtual int MoveToContext(StdAudioContext& context, THashMulti<int>& idHash);
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c50690
	static const char* XML_GetName() { return "StdAudioPlayer"; }
	int m_Source;
	int m_Patch;
	int m_Decoder;
	SA_PATCH_FORMAT_TYPE m_FormatType;
	StdAudioSafeBool unk7C;
	virtual SA_ERROR SetLoopCount(int nLoopCount);
	virtual int GetLoopCount() { return m_nLoopCount; } // FUNCTION: SHH 0x10c506b0
	virtual bool WillLoop();
	virtual void DecoderLooped();
	virtual SA_ERROR SetStreaming(bool bIsStreaming);
	virtual bool GetStreaming();
	virtual SA_ERROR SetFileName(StdAudioString);
	virtual StdAudioString GetFileName();
	virtual SA_ERROR Prebuffer();
	virtual SA_ERROR Prebuffer(StdAudioString);
	virtual unsigned int GetSourceLength();
	virtual SA_ERROR AttachTo(int idDownstreamProcess);
	virtual SA_ERROR SetFormatType(SA_PATCH_FORMAT_TYPE pfType);
	virtual SA_ERROR DeleteDependents();
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR EnqueueEvent(StdAudioEvent& theEvent);
	virtual SA_ERROR ProcessEvent(StdAudioEvent* pCurrentEvent);
	virtual bool DoesProduceSound();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void SerializeProperties(TXMLPropertyFormatter& f);
	virtual long SetProperties(const char* pProperties);
	virtual long GetProperties(char* pProperties, bool bSwapEndian) const;
	virtual SA_ERROR CreateOutputPlug();
	virtual SA_ERROR DestroyDependents();
	virtual SA_ERROR CreatePossessions();
	virtual double GetOffset();
	virtual double GetLength();
	virtual bool IsPlaying();
	virtual bool IsPrerolling();
	virtual bool IsPaused();
	virtual bool IsStopped();
protected:
	int m_nLoopCount;
	int m_nLoopsLeft;
	bool m_bIsStreaming;
	SA_ERROR DetermineFormatTypeFromFileName(StdAudioString);
	SA_ERROR CreateDecoder();
	StdAudioString m_FileName;
	char m_cFileName[512];
	StdAudioDecoder* m_pDecoder;
	StdAudioSource* m_pSource;
	StdAudioPatchByte* m_pPatch;
};

struct StdAudioStreamPlayer : public StdAudioPlayer
{
	StdAudioStreamPlayer();
	virtual ~StdAudioStreamPlayer();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c624b0
	static const char* XML_GetName() { return "StdAudioStreamPlayer"; }
};

struct StdAudioSamplePlayer : public StdAudioPlayer
{
	StdAudioSamplePlayer();
	virtual ~StdAudioSamplePlayer();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c5ce20
	static const char* XML_GetName() { return "StdAudioSamplePlayer"; }
};

struct StdAudioStream : public StdAudioSource
{
	StdAudioStream();
	virtual ~StdAudioStream();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10c623d0
	static const char* XML_GetName() { return "StdAudioStream"; }
	StdAudioSafeBool m_bIsReadPending;
	StdAudioSafeBool m_bIsOpening;
	StdAudioSafeBool m_bIsDetaching;
	StdAudioLock m_lReadIssue;
	virtual SA_ERROR Prebuffer();
	virtual SA_ERROR Prebuffer(StdAudioString);
	virtual SA_ERROR Reset();
	virtual SA_ERROR ProcessEvent(StdAudioEvent* pCurrentEvent);
	virtual SA_ERROR Heartbeat(const double& timeToWork);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual SA_ERROR Attach();
	virtual SA_ERROR Detach();
	virtual SA_ERROR CreatePlugs();
	virtual unsigned int GetDataLength();
	StdAudioPatchByte* m_pbOutput;
	char* m_pReadBuffer;
	const TStdFileHandle* m_hFile;
	int m_Length;
	StdAudioString m_sQualifiedFileAndPath;
	char m_cQualifiedFileAndPathBuffer[512];
protected:
	StdAudioPatchMinorType m_MinorType;
	unsigned int m_nReadHead;
	bool m_bIsCounted;
};
}

#endif
