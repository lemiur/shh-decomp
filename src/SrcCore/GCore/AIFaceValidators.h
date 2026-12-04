#ifndef AIFACEVALIDATORS_H
#define AIFACEVALIDATORS_H

struct TAI;
struct TVector;
struct TNMFaceLocater;

struct TAIFaceValidator_Safe
{
	static bool Validate(TAI* pAI, const TVector& vFrom, const TVector& vTo, float& fPenaltyCostMultiplier);
};

struct TAIFaceValidator_NotBlocked
{
	static bool ValidateSimple(TAI* pAI, const TNMFaceLocater& sharedFace, float fMinMass, bool bAllowIfCurrentFace);
	static bool ValidateWithCollision(TAI* pAI, const TVector& vFrom, const TVector& vTo, const TNMFaceLocater& sharedFace, float fRadius, float fMinMass, bool bAllowIfCurrentFace);
};

struct TAIFaceValidator_ValidForPathing
{
	static bool Validate(TAI* pAI, const TNMFaceLocater& face, bool bIgnoreDisabled);
};

struct TAIFaceValidator_ValidForStraightPathing
{
	static bool Validate(TAI* pAI, const TNMFaceLocater& face, const TVector& vStart, const TVector& vEnd);
};

struct TAIFaceValidator {};
struct TAIFaceValidator_MustBeOnPoly : public TAIFaceValidator
{
	static bool Validate(TAI* pAI, TNMFaceLocater faceLocator);
};

struct TAIFaceValidator_NotDisabled
{
	static bool Validate(TAI* pAI, const TNMFaceLocater& face, bool bAllowIfCurrentFace);
};

#endif
