#ifndef AIDEBUGCOMMANDS_H
#define AIDEBUGCOMMANDS_H

#include "../../Slayer/StdGlobal/EGlobalConsoleInterface.h"
// The console command "aidebugcmd": draws debug shapes, moves the camera and triggers AI hints.
struct TConsoleCommandAIDebug : public TConsoleCommand
{
	typedef bool (*AIDebugCommandHandler)(const TArray<TString>&);
	struct TAIDebugCommandHandlerDef
	{
		const char* szCmd;
		bool (*pfnHandler)(const TArray<TString>&);
	};
	virtual const char* GetDescription() const { return "AI-related debug features"; } // FUNCTION: SHH 0x10672970
	TConsoleCommandAIDebug();
	virtual bool Execute(const TArray<TString>& dArgs);
	static void PrintUsage(const char* szMsg);
	static bool ExecuteCommand_AddPrim(const TArray<TString>& dArgs);
	static bool ExecuteCommand_ClearPrim(const TArray<TString>& dArgs);
	static bool ExecuteCommand_WarpCam(const TArray<TString>& dArgs);
	static bool ExecuteCommand_TriggerHint(const TArray<TString>& dArgs);
	static bool UseDefaultArgValue(const TString& arg);
	static bool ParsePosition(const TString& arg, TVector& vPos, int& hAttachTo);
};

#include "StdColor.h"
#include "StdMathVector.h"
#include "StdString.h"
// Keeps up to 32 debug spheres and lines that are drawn in the world until they are removed.
struct TAIDebugCommandMgr
{
	enum EAIDebugPrimType { INVALID = -1, Sphere = 0, Line = 1 };

	struct TAIDebugPrim
	{
		EAIDebugPrimType m_ePrimType;
		int m_id;
		TRGBA m_color;
		TString m_label;
		TVector m_pos;
		int m_hAttachedTo;
		// Starts as a white shape without a type or an ID, at the origin and attached to nothing.
		TAIDebugPrim() : m_ePrimType(INVALID), m_id(-1), m_hAttachedTo(0) // FUNCTION: SHH 0x10672790
		{
			m_color = TColor(TRGBA(1.0f, 1.0f, 1.0f, 1.0f));


			m_pos.Set(0.0f, 0.0f, 0.0f);
		}
		virtual void RenderIMM() = 0;
		void RenderText(const TVector& vPos, const char* szText);
	};

	struct TAIDebugPrim_Sphere : public TAIDebugPrim
	{
		float m_fRadius;
		TAIDebugPrim_Sphere() : m_fRadius(0.0f) { m_ePrimType = Sphere; }
		virtual void RenderIMM();
	};

	struct TAIDebugPrim_Line : public TAIDebugPrim
	{
		TVector m_end;
		TAIDebugPrim_Line() // FUNCTION: SHH 0x106728f0
		{
			m_ePrimType = Sphere; // R36: The retail line constructor stores the sphere type.
			m_end.Set(0.0f, 0.0f, 0.0f);
		}
		virtual void RenderIMM();
	};

	void RenderPrimitives();
	int AddPrim_Sphere(const TVector& vPos, float fRadius, TRGBA& color, const TString& label, int hAttachedTo);
	int AddPrim_Line(const TVector& vStart, const TVector& vEnd, TRGBA& color, const TString& label, int hAttachedToStart);
	void RemovePrimitive(int id);
	void ClearPrimitives();
	int GetNextAvailableID();
	static TAIDebugCommandMgr* GetInstance() { if (!s_pInstance) s_pInstance = new TAIDebugCommandMgr; return s_pInstance; }

protected:
	TAIDebugCommandMgr();
	TAIDebugPrim* m_pPrims[32];
	static TAIDebugCommandMgr* s_pInstance;
};

#endif
