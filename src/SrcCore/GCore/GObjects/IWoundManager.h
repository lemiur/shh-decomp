#ifndef IWOUNDMANAGER_H
#define IWOUNDMANAGER_H
// home: c:\slayer\main\srccore\gcore\gobjects\iwoundmanager.h
#include "IEntity.h"
#include "ChunkSystem.h"
#include "StdColor.h"
#include "StdDynArray.h"
#include "StdMathHomogeneousMatrix.h"
#include "StdMathMatrix.h"
#include "StdSimple.h"
#include "StdGlobalResource.h"

struct ICharacter;
struct TRndCamera;
struct TRndDynamicTexture;
struct TRndMaterial;
struct TRndTexture;
struct TXMLPropertyFormatter;
namespace ChunkSystem { struct TChunk; }
namespace scripting { struct TScriptCharacter; }


















// Runs the wound system: what happens to a character's body, and to the world around it, when it is hit. The
// definitions come from XML (TWoundXML). Every wound effect in progress is a TInstance, which the manager ticks
// and deletes when it has ended.
struct IWoundManager : public IEntity
{
	INSTANCE_DECLARE(IWoundManager, IEntity, false) // FUNCTION: SHH 0x102e2570 // FUNCTION: SHH 0x102e25a0 // FUNCTION: SHH 0x102e2630 // FUNCTION: SHH 0x102e2660 // FUNCTION: SHH 0x102e2680
	bool m_bTest;
	TString m_strTestName;
	static TRndCamera* s_pTmpCam;
	struct TWoundXML
	{
		struct TBase : public TRTTI
		{






			// Settings shared by all wound effect definitions: the name, the orientation and offset relative to
			// the impact, and how the effect moves.
			RTTI_DECLARE_NO_ID(TBase, TRTTI) // FUNCTION: SHH 0x102df740 // FUNCTION: SHH 0x102df770 // FUNCTION: SHH 0x102df810 // FUNCTION: SHH 0x102df840
			bool m_bInited;
			TIDString m_idsName;
			bool m_bDontUpdateRelative;
			float m_startVelocity;
			float m_acceleration;
			float m_overrideDistanceFromCapsuleCenter;
			TVector m_overrideDirection;
			TMatrix4 m_offset;
			bool m_bConstantOverrideDirection;
			TIDString m_relativeTo;
			TIDString m_initalOrientation;
			TBase();
			void XML_Serialize(TXMLPropertyFormatter& f);
			virtual bool Init();
			virtual void PreCache();
		};

		struct TSeverConstraint : public TBase
		{



			// Definition of a joint to cut on the character. TSeverConstraintInstance ends without cutting
			// anything, so these settings have no effect.
			RTTI_DECLARE(TSeverConstraint, TBase) // FUNCTION: SHH 0x102df930 // FUNCTION: SHH 0x102df960 // FUNCTION: SHH 0x102df9e0 // FUNCTION: SHH 0x102dfa10
			TString m_strBoneName;
			TString m_strRigidBodyName;
			bool m_bOverridePhysics;
			float m_mass;
			float m_friction;
			float m_angularDamping;
			float m_linearDamping;
			float m_restitution;
			bool m_bUseBoneLinearVelocity;
			TVector m_linearVelocity;
			TVector m_angularVelocity;
			TSeverConstraint();
			void XML_Serialize(TXMLPropertyFormatter& f);
		};

		struct TChunk : public TBase
		{




			// Definition of body pieces that fly off: which sub-mesh, from which bone, and with which velocity.
			RTTI_DECLARE(TChunk, TBase) // FUNCTION: SHH 0x102dfad0 // FUNCTION: SHH 0x102dfb00 // FUNCTION: SHH 0x102dfb80 // FUNCTION: SHH 0x102dfbb0
			ChunkSystem::TXMLChunk m_chunkDef;
			TIDString m_idsChunkType;
			unsigned int m_subMeshIndex;
			TIDString m_idsBoneName;
			bool m_bUseBoneLinearVelocity;
			float m_velocityTime;
			TVector m_linearVelocity;
			float m_impactForce;
			float m_randomVelocityVerticalBias;
			float m_randomVelocityHorizontal;
			float m_randomVelocityHorizontalDeviation;
			int m_playerCostumeIndex;
			TChunk();
			void XML_Serialize(TXMLPropertyFormatter& f);
			virtual void PreCache();
			virtual bool Init();
			void OnMapUnload();
		};

		struct TWorldDecal : public TBase
		{







			// Definition of decals sprayed onto the world around the impact. The spread angle is passed on but
			// not used.
			RTTI_DECLARE(TWorldDecal, TBase) // FUNCTION: SHH 0x102dfeb0 // FUNCTION: SHH 0x102dfee0 // FUNCTION: SHH 0x102dff60 // FUNCTION: SHH 0x102dff90
			TIDString m_idsDecalTemplateName;
			unsigned int m_numDecals;
			float m_spreadAngle;
			float m_rayLength;
			TWorldDecal();
			void XML_Serialize(TXMLPropertyFormatter& f);
		};

		struct TLimitedLife : public TBase
		{



			// Definition of an effect with a timed life: start delay, fade in, life, delay after the life, and
			// fade out. Each time has a random variance.
			RTTI_DECLARE(TLimitedLife, TBase) // FUNCTION: SHH 0x102e05c0 // FUNCTION: SHH 0x102e05f0 // FUNCTION: SHH 0x102e0670 // FUNCTION: SHH 0x102e06a0
			float m_delayTime;
			float m_delayTimeVariance;
			float m_fadeInTime;
			float m_fadeInTimeVariance;
			float m_lifeTime;
			float m_lifeTimeVariance;
			float m_delayLifeTime;
			float m_delayLifeTimeVariance;
			float m_fadeOutTime;
			float m_fadeOutTimeVariance;
			TLimitedLife();
			void XML_Serialize(TXMLPropertyFormatter& f);
		};

		struct TSound : public TBase
		{



			// Definition of a sound cue played at the wound. The delay settings have no effect.
			// m_updatePositionTime is the time in seconds between position updates of a 3D sound.
			RTTI_DECLARE(TSound, TBase) // FUNCTION: SHH 0x102e0700 // FUNCTION: SHH 0x102e0730 // FUNCTION: SHH 0x102e07b0 // FUNCTION: SHH 0x102e07e0
			TString m_strSoundCueName;
			float m_delayTime;
			float m_delayTimeVariance;
			bool m_bIs3D;
			float m_updatePositionTime;
			TSound();
			void XML_Serialize(TXMLPropertyFormatter& f);
			virtual bool Init();
		};

		struct TSpawnGroup : public TBase
		{



			// A named list of wound effects to start together. It can be delayed, repeated, cut down to a
			// random pick, or held back until the moving wound hits a character or the world.
			RTTI_DECLARE(TSpawnGroup, TBase) // FUNCTION: SHH 0x102e0030 // FUNCTION: SHH 0x102e0060 // FUNCTION: SHH 0x102e00e0 // FUNCTION: SHH 0x102e0110
			int m_numRespawns;
			float m_respawnTime;
			float m_respawnTimeVariance;
			float m_delayTime;
			float m_delayTimeVariance;
			bool m_bSpawnOnWorldImpact;
			bool m_bSpawnOnCharacterImpact;
			bool m_bNoWorldDecalTrace;
			unsigned int m_numPickRandom;
			TArray<TIDString> m_dTurnPartOn;
			TArray<TIDString> m_dTurnPartOff;
			TArray<TIDString> m_dSeverConstraintInstance;
			TArray<TString> m_dReattachConstraint;
			TArray<TIDString> m_dWorldDecalInstance;
			TArray<TIDString> m_dSoundInstance;
			TArray<TIDString> m_dFXInstance;
			TArray<TIDString> m_dChunkInstance;
			TArray<TIDString> m_dBillboardInstance;
			TArray<TIDString> m_dCharacterDecalInstance;
			TArray<TIDString> m_dSpawnGroupInstance;
			TArray<TIDString> m_dKillGroupInstance;
			TSpawnGroup();
			void XML_Serialize(TXMLPropertyFormatter& f);
			virtual void PreCache();
			virtual bool Init();
		};

		struct TKillGroup : public TBase
		{




			// A named list of wound effects to end. By default it covers one character and the bone that was
			// hit.
			RTTI_DECLARE(TKillGroup, TBase) // FUNCTION: SHH 0x102e0320 // FUNCTION: SHH 0x102e0350 // FUNCTION: SHH 0x102e03d0 // FUNCTION: SHH 0x102e0400
			int m_numRekills;
			float m_rekillTime;
			float m_rekillTimeVariance;
			float m_delayTime;
			float m_delayTimeVariance;
			unsigned int m_numPickRandom;
			bool m_bAllCharacters;
			bool m_bAllBones;
			bool m_bAllMatches;
			TArray<TIDString> m_dSeverConstraintInstance;
			TArray<TIDString> m_dWorldDecalInstance;
			TArray<TIDString> m_dSoundInstance;
			TArray<TIDString> m_dFXInstance;
			TArray<TIDString> m_dChunkInstance;
			TArray<TIDString> m_dBillboardInstance;
			TArray<TIDString> m_dCharacterDecalInstance;
			TArray<TIDString> m_dSpawnGroupInstance;
			TArray<TIDString> m_dKillGroupInstance;
			TKillGroup();
			void XML_Serialize(TXMLPropertyFormatter& f);
		};

		struct TFX : public TLimitedLife
		{




			// Definition of a particle effect that follows the wound, with a life time and a number of
			// restarts.
			RTTI_DECLARE(TFX, TLimitedLife) // FUNCTION: SHH 0x102e0880 // FUNCTION: SHH 0x102e08b0 // FUNCTION: SHH 0x102e0930 // FUNCTION: SHH 0x102e0960
			TIDString m_idsParticleFX;
			unsigned int m_numRespawn;
			TFX();
			void XML_Serialize(TXMLPropertyFormatter& f);
			virtual void PreCache();
		};

		struct TBillboard : public TBase
		{





			// Definition of animated sprites drawn at the impact point: centre art, strips at random angles, or
			// both.
			RTTI_DECLARE(TBillboard, TBase) // FUNCTION: SHH 0x102e0a20 // FUNCTION: SHH 0x102e0a50 // FUNCTION: SHH 0x102e0ad0 // FUNCTION: SHH 0x102e0b00
			TArray<TString> m_dMaterialNames;
			TArray<TString> m_dCenterMaterialNames;
			TArray<TResource<TRndMaterial> > m_dMaterials;
			TArray<TResource<TRndMaterial> > m_dCenterMaterials;
			TColor m_color;
			int m_NumberOfStrips;
			int m_HalfHeight;
			int m_HalfWidth;
			int m_CenterHalfHeight;
			int m_CenterHalfWidth;
			float m_fUseCenterTexOrMat;
			float m_fUse360Angle;
			float m_fSquashStretchPercentage;
			float m_fCenterSpread;
			float m_fSpread;
			float m_fTimesThrough;
			bool m_bUseCenterAndRectangles;
			bool m_bCreateBillboard;
			TBillboard();
			void XML_Serialize(TXMLPropertyFormatter& f);
			virtual void PreCache();
			virtual bool Init();
		};

		struct TCharacterDecal : public TBase
		{










			// Definition of a decal painted into a character's damage texture, either projected from the impact
			// or placed in a fixed rectangle.
			RTTI_DECLARE(TCharacterDecal, TBase) // FUNCTION: SHH 0x102e0c10 // FUNCTION: SHH 0x102e0c40 // FUNCTION: SHH 0x102e0cc0 // FUNCTION: SHH 0x102e0cf0
			TArray<TIDString> m_dMeshName;
			TString m_strTextureName;
			TResource<TRndTexture> m_RndTexture;
			float m_scale;
			TIDString m_idsType;
			TRectangle m_destinationRect;
			TCharacterDecal();
			void XML_Serialize(TXMLPropertyFormatter& f);
			virtual void PreCache();
			virtual bool Init();
		};

		struct TDamageLocation
		{
			TIDString m_idsBoneName;
			TVector m_offset;
			float m_radius;
			TDamageLocation();
			void XML_Serialize(TXMLPropertyFormatter& f);
		};

		struct TDamage
		{
			TIDString m_idsType;
			IWoundManager::TWoundXML::TDamageLocation m_damageLocation;
			TArray<TIDString> m_dTurnPartOn;
			TArray<TIDString> m_dTurnPartOff;
			TArray<TIDString> m_dSeverConstraintInstance;
			TArray<TString> m_dReattachConstraint;
			TArray<TIDString> m_dWorldDecalInstance;
			TArray<TIDString> m_dSoundInstance;
			TArray<TIDString> m_dFXInstance;
			TArray<TIDString> m_dChunkInstance;
			TArray<TIDString> m_dBillboardInstance;
			TArray<TIDString> m_dCharacterDecalInstance;
			TArray<TIDString> m_dSpawnGroupInstance;
			TArray<TIDString> m_dKillGroupInstance;
			TArray<IWoundManager::TWoundXML::TDamage> m_dDamage;
			TDamage();
			void XML_Serialize(TXMLPropertyFormatter& f);
			void PreCache();
			bool Init();
		};

		struct TMeshPart
		{
			TIDString m_idsMeshName;
			TArray<IWoundManager::TWoundXML::TDamage> m_dDamage;
			TMeshPart();
			void XML_Serialize(TXMLPropertyFormatter& f);
			void PreCache();
			bool Init();
		};

		struct TDamagablePart
		{
			TArray<TIDString> dHitLocation;
			unsigned int m_hitLocation;
			TArray<IWoundManager::TWoundXML::TMeshPart> m_dMeshPart;
			TDamagablePart();
			void XML_Serialize(TXMLPropertyFormatter& f);
			void PreCache();
			bool Init();
		};

		struct TCharacter
		{
			struct TRenderTarget
			{
				TString format;
				TArray<TIDString> m_dMeshName;
				int m_renderTargetFormat;
				TRenderTarget();
				void XML_Serialize(TXMLPropertyFormatter& f);
			};

			TString m_strName;
			TArray<IWoundManager::TWoundXML::TCharacter::TRenderTarget> m_dRenderTarget;
			TArray<IWoundManager::TWoundXML::TDamagablePart> m_dDamagablePart;
			TCharacter();
			void XML_Serialize(TXMLPropertyFormatter& f);
			void PreCache();
			bool Init();
		};

		TArray<IWoundManager::TWoundXML::TWorldDecal> m_dWorldDecal;
		TArray<IWoundManager::TWoundXML::TSound> m_dSound;
		TArray<IWoundManager::TWoundXML::TFX> m_dFX;
		TArray<IWoundManager::TWoundXML::TSeverConstraint> m_dSeverConstraint;
		TArray<IWoundManager::TWoundXML::TChunk> m_dChunk;
		TArray<IWoundManager::TWoundXML::TBillboard> m_dBillboard;
		TArray<IWoundManager::TWoundXML::TCharacterDecal> m_dCharacterDecal;
		TArray<IWoundManager::TWoundXML::TSpawnGroup> m_dSpawnGroup;
		TArray<IWoundManager::TWoundXML::TKillGroup> m_dKillGroup;
		TArray<IWoundManager::TWoundXML::TCharacter> m_dCharacter;
		bool m_bLoaded;
		TWoundXML();
		bool Load();
		void XML_Serialize(TXMLPropertyFormatter& f);
		void Reset();
	};

	TWoundXML m_woundXML;
	struct TInstance : public TRTTI
	{






































		// A wound effect in progress on one character. A character ID of 0 marks it as ended.
		RTTI_DECLARE_NO_ID(TInstance, TRTTI) // FUNCTION: SHH 0x102e0e10 // FUNCTION: SHH 0x102e0e40 // FUNCTION: SHH 0x102e0ee0 // FUNCTION: SHH 0x102e0f10
		int m_charID;
		IWoundManager::TWoundXML::TBase* m_pBase;
		TMatrix4 m_matWorldImpact;
		TMatrix4 m_matBoneLocal;
		short m_boneIndex;
		float m_velocity;
		TInstance();
		virtual ~TInstance();
		virtual bool Init(ICharacter* pChar, IWoundManager::TWoundXML::TBase* pBase, const TMatrix4& matWorldImpact, short boneIndex);
		virtual void PreTick();
		virtual void Tick(float elapsed);
		virtual void Kill();
	};

	struct TChunkInstance : public TInstance
	{




		// Throws off its body pieces on the first tick and lasts until none of them is active any more.
		RTTI_DECLARE_NO_ID(TChunkInstance, TInstance) // FUNCTION: SHH 0x102e11e0 // FUNCTION: SHH 0x102e1210 // FUNCTION: SHH 0x102e1290 // FUNCTION: SHH 0x102e12c0
		bool m_bChunked;
		IWoundManager::TWoundXML::TChunk* m_pXMLChunk;
		TMatrix4 m_lastBoneWorldMatrix;
		short m_overrideBoneIndex;
		TArray<ChunkSystem::TChunk *> m_dpChunk;
		TChunkInstance();
		virtual ~TChunkInstance();
		virtual bool Init(ICharacter* pChar, TIDString, const TMatrix4&, short);
		virtual void Tick(float elapsed);
		virtual void Kill();
	};

	struct TSeverConstraintInstance : public TInstance
	{





		// Meant to cut a joint of the character, but its Tick only ends the instance.
		RTTI_DECLARE_NO_ID(TSeverConstraintInstance, TInstance) // FUNCTION: SHH 0x102e1490 // FUNCTION: SHH 0x102e14c0 // FUNCTION: SHH 0x102e1540 // FUNCTION: SHH 0x102e1570
		IWoundManager::TWoundXML::TSeverConstraint* m_pXMLSeverConstraint;
		TMatrix4 m_lastBoneWorldMatrix;
		TVector m_linearVelocity;
		TVector m_angularVelocity;
		short m_overrideBoneIndex;
		TSeverConstraintInstance();


		virtual ~TSeverConstraintInstance() {}
		virtual bool Init(ICharacter* pChar, TIDString, const TMatrix4&, short);
		virtual void Tick(float elapsed);
	};

	struct TLimitedLifeInstance : public TInstance
	{


		// Counts through the phases of a timed life (delay, fade in, life, delay, fade out) and then ends.
		RTTI_DECLARE_NO_ID(TLimitedLifeInstance, TInstance) // FUNCTION: SHH 0x102e15e0 // FUNCTION: SHH 0x102e1610 // FUNCTION: SHH 0x102e1690 // FUNCTION: SHH 0x102e16c0
		float m_delayTime;
		float m_fadeInTime;
		float m_lifeTime;
		float m_delayLifeTime;
		float m_fadeOutTime;
		float m_delayTimer;
		float m_lifeTimer;
		float m_delayLifeTimer;
		float m_fadeInTimer;
		float m_fadeOutTimer;
		TLimitedLifeInstance();


		// Nothing to release beyond the members.
		virtual ~TLimitedLifeInstance() {} // FUNCTION: SHH 0x102e1c60
		virtual bool Init(ICharacter* pChar, IWoundManager::TWoundXML::TLimitedLife* pLimitedLife, const TMatrix4& matWorldImpact, short boneIndex);
		virtual void Tick(float elapsed);
	};

	struct TSpawnGroupInstance : public TInstance
	{


		// Waits for the group's delay, its respawn time or an impact, and then starts the effects of the group.
		RTTI_DECLARE_NO_ID(TSpawnGroupInstance, TInstance) // FUNCTION: SHH 0x102e1730 // FUNCTION: SHH 0x102e1760 // FUNCTION: SHH 0x102e17e0 // FUNCTION: SHH 0x102e1810
		IWoundManager::TWoundXML::TSpawnGroup* m_pSpawnGroup;
		unsigned int m_numRespawns;
		float m_delayTime;
		float m_respawnTime;
		float m_delayTimer;
		float m_respawnTimer;
		TMatrix4 m_lastWorldMatrix;
		unsigned int m_surfaceMaterialId;
		TSpawnGroupInstance();




		virtual ~TSpawnGroupInstance() {}
		virtual bool Init(ICharacter* pChar, TIDString, const TMatrix4&, short);
		virtual void Tick(float elapsed);
		virtual void SpawnGroup();
	};

	struct TKillGroupInstance : public TInstance
	{


		// Waits for the group's delay and rekill time, and then ends the wound effects that the group names.
		RTTI_DECLARE_NO_ID(TKillGroupInstance, TInstance) // FUNCTION: SHH 0x102e1880 // FUNCTION: SHH 0x102e18b0 // FUNCTION: SHH 0x102e1930 // FUNCTION: SHH 0x102e1960
		IWoundManager::TWoundXML::TKillGroup* m_pKillGroup;
		unsigned int m_numRekills;
		float m_delayTime;
		float m_rekillTime;
		float m_delayTimer;
		float m_rekillTimer;
		TKillGroupInstance();




		virtual ~TKillGroupInstance() {}
		virtual bool Init(ICharacter* pChar, TIDString, short);
		virtual void Tick(float elapsed);
		virtual void KillGroup();
	};

	struct TSoundInstance : public TInstance
	{


		// A wound sound that is playing; it is stopped after 10 seconds.
		RTTI_DECLARE(TSoundInstance, TInstance) // FUNCTION: SHH 0x102e19d0 // FUNCTION: SHH 0x102e1a00 // FUNCTION: SHH 0x102e1a80 // FUNCTION: SHH 0x102e1ab0
		IWoundManager::TWoundXML::TSound* m_pSound;
		unsigned int m_soundHandle;
		bool m_bPlayed;
		int m_delayTime;
		float m_updatePositionTimer;
		float m_checkTimer;
		TSoundInstance();



		virtual ~TSoundInstance() {}
		virtual bool Init(ICharacter* pChar, TIDString, const TMatrix4&, short);
		virtual void Tick(float elapsed);
		virtual void Kill();
	};

	struct TFXInstance : public TLimitedLifeInstance
	{

		// A particle effect kept at the wound. It is referred to by handle ID, because the effect can end by
		// itself.
		RTTI_DECLARE(TFXInstance, TLimitedLifeInstance) // FUNCTION: SHH 0x102e1b20 // FUNCTION: SHH 0x102e1b50 // FUNCTION: SHH 0x102e1bd0 // FUNCTION: SHH 0x102e1c00
		IWoundManager::TWoundXML::TFX* m_pFX;
		float m_timer;
		unsigned int m_numTimes;
		unsigned int m_fxID;
		TFXInstance();
		virtual ~TFXInstance();
		virtual bool Init(ICharacter* pChar, TIDString, const TMatrix4&, short);
		virtual void Tick(float elapsed);
		virtual void Kill();
	};

	struct TBillboardInstance : public TInstance
	{





		// Animated sprites at one impact point, drawn every tick until their frames have run out.
		RTTI_DECLARE(TBillboardInstance, TInstance) // FUNCTION: SHH 0x102e1c90 // FUNCTION: SHH 0x102e1cc0 // FUNCTION: SHH 0x102e1d40 // FUNCTION: SHH 0x102e1d70
		IWoundManager::TWoundXML::TBillboard* m_pInitData;
		TArray<float> m_dWidth;
		TArray<float> m_dHeight;
		TArray<float> m_dRandomRotationAngles;
		int m_CenterHalfWidth;
		int m_CenterHalfHeight;
		int m_MatIndex;
		int m_CenterMatIndex;
		int m_FramesElapsed;
		int m_NumberOfFrames;
		float m_SPF;
		float m_elapsed;
		bool m_bInitialDirectionIsLeft;
		bool m_bUseCenter;
		TMatrix4 m_impactMatrix;
		TBillboardInstance();

		// Nothing to release beyond the arrays of strip sizes and angles.
		virtual ~TBillboardInstance() {} // FUNCTION: SHH 0x102e1dd0
		virtual bool Init(ICharacter* charHit, TIDString, const TMatrix4&, short);
		virtual void Tick(float elapsed);
	};

	struct TCharacterDecalInstance : public TInstance
	{




		// Paints its decal once, in Init. After that it stays alive only for the wound debug display.
		RTTI_DECLARE(TCharacterDecalInstance, TInstance) // FUNCTION: SHH 0x102e2420 // FUNCTION: SHH 0x102e2450 // FUNCTION: SHH 0x102e24d0 // FUNCTION: SHH 0x102e2500
		IWoundManager::TWoundXML::TCharacterDecal* m_pCharacterDecal;
		TMatrix4x4 m_matProjection;
		float m_timer;
		TCharacterDecalInstance();







		virtual ~TCharacterDecalInstance() {}
		virtual bool Init(ICharacter* pChar, TIDString, const TMatrix4&, short);
		virtual void Tick(float elapsed);
		virtual void Kill();
	};

	TArray<TInstance *> m_dpInstance;
	struct TDamageChoice;
	struct TPart
	{
		IWoundManager::TWoundXML::TDamagablePart* m_pDamagablePart;
		IWoundManager::TWoundXML::TMeshPart* m_pMeshPart;
		TIDString m_idsMeshName;
		TArray<IWoundManager::TWoundXML::TDamage *> m_dpDamage;
		TPart();
		void FindDamageChoices(TIDString, TArray<IWoundManager::TDamageChoice>&);
		void UseDamage(IWoundManager::TWoundXML::TDamage* pDamage);
	};

	struct TDamageChoice
	{
		IWoundManager::TPart* m_pPart;
		IWoundManager::TWoundXML::TDamage* m_pDamage;
		short m_boneIndex;
		float m_distance;
		TDamageChoice(IWoundManager::TPart* pPart, IWoundManager::TWoundXML::TDamage* pDamage);
	};

	struct TWounds
	{
		TArray<TPart> m_parts;
		TArray<IWoundManager::TWoundXML::TCharacter *> m_dpTCharacter;
		ICharacter* m_pICharacter;
		bool m_bInited;
		TWounds();
		void GetActiveParts(ICharacter* pChar, unsigned int HitLocation, TArray<TPart *>& dParts);
		IWoundManager::TPart* FindMeshPart(TIDString);
		void Reset();
		bool AddWoundCharacterWounds(ICharacter* pICharacter, TArray<IWoundManager::TWoundXML::TCharacter *>& dpTCharacter);
	};

	struct TWoundRenderTarget
	{
		int m_charID;
		TArray<TIDString> m_dMeshName;
		int m_renderTargetFormat;
		TRndDynamicTexture* m_pRenderTarget;
		TWoundRenderTarget();
	};

	TArray<TWoundRenderTarget> m_dRenderTargets;
	TRndDynamicTexture* FindRenderTarget(int CharID, TIDString, bool&);
	void DumpAllRenderTargets(int CharID);
	IWoundManager();
	virtual ~IWoundManager();
	virtual void PreCache();
	virtual bool Init();
	virtual bool Load();
	virtual bool Reload();
	virtual void PreCacheCharacterWounds(scripting::TScriptCharacter* pScriptChar);
	virtual bool InitCharacterWounds(ICharacter* pChar);
	virtual bool ResetCharacterWounds(ICharacter* pChar, bool);
	virtual void WoundCharacter(ICharacter* pChar, unsigned int hitLocation, TIDString, TIDString);
	virtual void WoundCharacter(ICharacter* pChar, unsigned int hitLocation, TIDString, const short, const TVector&, const TVector&);
	IWoundManager::TWoundXML::TCharacter* FindCharacter(const char* name);
	IWoundManager::TWoundXML::TWorldDecal* FindWorldDecal(TIDString);
	IWoundManager::TWoundXML::TSound* FindSound(TIDString);
	IWoundManager::TWoundXML::TFX* FindFX(TIDString);
	IWoundManager::TWoundXML::TSeverConstraint* FindSeverConstraint(TIDString);
	IWoundManager::TWoundXML::TChunk* FindChunk(TIDString);
	IWoundManager::TWoundXML::TBillboard* FindBillboard(TIDString);
	IWoundManager::TWoundXML::TCharacterDecal* FindCharacterDecal(TIDString);
	IWoundManager::TWoundXML::TSpawnGroup* FindSpawnGroup(TIDString);
	IWoundManager::TWoundXML::TKillGroup* FindKillGroup(TIDString);
	void EnableParts(ICharacter* pChar, TArray<TIDString>& dPartName, bool bEnable);
	void ReattachConstraint(ICharacter* pChar, TArray<TString>& dConstraintName);
	void Test(TString);
	virtual void Tick(const TGTickParams& params);
	virtual void KillAll(int CharID);
	virtual void SpawnWorldDecals(TIDString, const TVector&, const TVector&, int, float, float);
	virtual void CleanupSingleton();
};

#ifndef GCORE_API
#ifdef GCORE_IMPORT
#define GCORE_API __declspec(dllimport)
#else
#define GCORE_API
#endif
#endif

GCORE_API IWoundManager* GetWoundManager();

#endif
