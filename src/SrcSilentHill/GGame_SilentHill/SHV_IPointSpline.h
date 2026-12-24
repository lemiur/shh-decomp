#ifndef SHV_IPOINTSPLINE_H
#define SHV_IPOINTSPLINE_H

#include "StdMathVector.h"
#include "StdMathMatrix.h"
#include "StdDynArray.hpp"
#include "../../SrcCore/GCore/GObjects/IPoint.h"

struct TScriptDef;
struct TArchive;
struct TSplineCR;
struct TStrippedIPointSpline;
struct TControlPoint;
struct TSplineCRQueryParams;
// The result of a query for a point on a spline.
struct TSplineCRQueryParams {
	TVector m_nearestSplinePoint; /* +0x000 */
	float m_nearestSplinePointTime; /* +0x010 */
	TVector m_velocity; /* +0x020 */
	TVector m_acceleration; /* +0x030 */
	float m_distanceToSpline; /* +0x040 */
	int m_nearestKeyframeIdx; /* +0x044 */
	float m_dbgSegmentMin; /* +0x048 */
}; // sizeof 0x50
// A point of a spline with its settings and the measured length of the segment that starts there.
struct TControlPoint {
	TControlPoint(); // shv_ipointspline.cpp:724
	TControlPoint(const TVector& position, const TVector& up, bool bLinear, float DeviationUp, float DeviationDown, float DeviationRight, float DeviationLeft); // shv_ipointspline.cpp:737
	TVector m_position; /* +0x000 */
	TVector m_up; /* +0x010 */
	bool m_bLinear; /* +0x020 */
	float m_deviationLeft; /* +0x024 */
	float m_deviationRight; /* +0x028 */
	float m_deviationUp; /* +0x02C */
	float m_deviationDown; /* +0x030 */
	void SetPosition(TVector& x) { m_position = x; }
	void SetUp(TVector& x) { m_up = x; }
	void SetLinear(bool x) { m_bLinear = x; }
	void SetDeviationLeft(float x) { m_deviationLeft = x; }
	void SetDeviationRight(float x) { m_deviationRight = x; }
	void SetDeviationUp(float x) { m_deviationUp = x; }
	void SetDeviationDown(float x) { m_deviationDown = x; }
	TVector Position() { return m_position; }
	TVector Up() { return m_up; }
	bool IsLinear() { return m_bLinear; }
	float DeviationLeft() { return m_deviationLeft; }
	float DeviationRight() { return m_deviationRight; }
	float DeviationUp() { return m_deviationUp; }
	float DeviationDown() { return m_deviationDown; }
	float m_distanceToNextPoint; /* +0x034 */
	float m_firstEighthDistance; /* +0x038 */
	float m_secondEighthDistance; /* +0x03C */
	float m_thirdEighthDistance; /* +0x040 */
	float m_fourthEighthDistance; /* +0x044 */
	float m_fifthEighthDistance; /* +0x048 */
	float m_sixthEighthDistance; /* +0x04C */
	float m_seventhEighthDistance; /* +0x050 */
	float m_eighthEighthDistance; /* +0x054 */
	void SetDistanceToNextPoint(float x) { m_distanceToNextPoint = x; } // shv_ipointspline.h:119
	void SetFirstEighthDistance(float x) { m_firstEighthDistance = x; } // shv_ipointspline.h:120
	void SetSecondEighthDistance(float x) { m_secondEighthDistance = x; } // shv_ipointspline.h:121
	void SetThirdEighthDistance(float x) { m_thirdEighthDistance = x; } // shv_ipointspline.h:122
	void SetFourthEighthDistance(float x) { m_fourthEighthDistance = x; } // shv_ipointspline.h:123
	void SetFifthEighthDistance(float x) { m_fifthEighthDistance = x; } // shv_ipointspline.h:124
	void SetSixthEighthDistance(float x) { m_sixthEighthDistance = x; } // shv_ipointspline.h:125
	void SetSeventhEighthDistance(float x) { m_seventhEighthDistance = x; } // shv_ipointspline.h:126
	void SetEighthEighthDistance(float x) { m_eighthEighthDistance = x; } // shv_ipointspline.h:127
	float DistanceToNextPoint() { return m_distanceToNextPoint; } // shv_ipointspline.h:129
	float FirstEighthDistance() { return m_firstEighthDistance; } // shv_ipointspline.h:130
	float SecondEighthDistance() { return m_secondEighthDistance; } // shv_ipointspline.h:131
	float ThirdEighthDistance() { return m_thirdEighthDistance; } // shv_ipointspline.h:132
	float FourthEighthDistance() { return m_fourthEighthDistance; } // shv_ipointspline.h:133
	float FifthEighthDistance() { return m_fifthEighthDistance; } // shv_ipointspline.h:134
	float SixthEighthDistance() { return m_sixthEighthDistance; } // shv_ipointspline.h:135
	float SeventhEighthDistance() { return m_seventhEighthDistance; } // shv_ipointspline.h:136
	float EighthEighthDistance() { return m_eighthEighthDistance; } // shv_ipointspline.h:137
	// The sums of consecutive eighths, from the front (the first eighth on) or from the back (the eighth
	// before the last on): the addends in the order the original summed them (shv_ipointspline.h:139-181).
	float FrontFirstOneEighthsDistance(); // shv_ipointspline.h:139
	float FrontFirstTwoEighthsDistance() { return FirstEighthDistance() + SecondEighthDistance(); } // shv_ipointspline.h:140
	float FrontFirstThreeEighthsDistance() { return FirstEighthDistance() + SecondEighthDistance() + ThirdEighthDistance(); } // shv_ipointspline.h:141
	float FrontFirstFourEighthsDistance() { return FirstEighthDistance() + SecondEighthDistance() + ThirdEighthDistance() + FourthEighthDistance(); } // FUNCTION: SHH 0x10ebc350 // shv_ipointspline.h:142
	float FrontFirstFiveEighthsDistance() { return FirstEighthDistance() + SecondEighthDistance() + ThirdEighthDistance() + FourthEighthDistance() + FifthEighthDistance(); } // FUNCTION: SHH 0x10ebc3c0 // shv_ipointspline.h:143
	float FrontFirstSixEighthsDistance() { return FirstEighthDistance() + SecondEighthDistance() + ThirdEighthDistance() + FourthEighthDistance() + FifthEighthDistance() + SixthEighthDistance(); } // FUNCTION: SHH 0x10ebc440 // shv_ipointspline.h:144
	float FrontFirstSevenEighthsDistance() { return FirstEighthDistance() + SecondEighthDistance() + ThirdEighthDistance() + FourthEighthDistance() + FifthEighthDistance() + SixthEighthDistance() + SeventhEighthDistance(); } // FUNCTION: SHH 0x10ebc4d0 // shv_ipointspline.h:145
	float FrontFirstEightEighthsDistance() { return FirstEighthDistance() + SecondEighthDistance() + ThirdEighthDistance() + FourthEighthDistance() + FifthEighthDistance() + SixthEighthDistance() + SeventhEighthDistance() + EighthEighthDistance(); } // FUNCTION: SHH 0x10ebb1b0 // shv_ipointspline.h:146
	float FrontSecondOneEighthsDistance(); // shv_ipointspline.h:148
	float FrontSecondTwoEighthsDistance() { return SecondEighthDistance() + ThirdEighthDistance(); } // shv_ipointspline.h:149
	float FrontSecondThreeEighthsDistance() { return SecondEighthDistance() + ThirdEighthDistance() + FourthEighthDistance(); } // shv_ipointspline.h:150
	float FrontSecondFourEighthsDistance() { return SecondEighthDistance() + ThirdEighthDistance() + FourthEighthDistance() + FifthEighthDistance(); } // FUNCTION: SHH 0x10ebc580 // shv_ipointspline.h:151
	float FrontSecondFiveEighthsDistance() { return SecondEighthDistance() + ThirdEighthDistance() + FourthEighthDistance() + FifthEighthDistance() + SixthEighthDistance(); } // FUNCTION: SHH 0x10ebc5f0 // shv_ipointspline.h:152
	float FrontSecondSixEighthsDistance() { return SecondEighthDistance() + ThirdEighthDistance() + FourthEighthDistance() + FifthEighthDistance() + SixthEighthDistance() + SeventhEighthDistance(); } // FUNCTION: SHH 0x10ebc670 // shv_ipointspline.h:153
	float FrontSecondSevenEighthsDistance() { return SecondEighthDistance() + ThirdEighthDistance() + FourthEighthDistance() + FifthEighthDistance() + SixthEighthDistance() + SeventhEighthDistance() + EighthEighthDistance(); } // FUNCTION: SHH 0x10ebc700 // shv_ipointspline.h:154
	float FrontThirdOneEighthsDistance(); // shv_ipointspline.h:156
	float FrontThirdTwoEighthsDistance() { return ThirdEighthDistance() + FourthEighthDistance(); } // shv_ipointspline.h:157
	float FrontThirdThreeEighthsDistance() { return ThirdEighthDistance() + FourthEighthDistance() + FifthEighthDistance(); } // shv_ipointspline.h:158
	float FrontThirdFourEighthsDistance() { return ThirdEighthDistance() + FourthEighthDistance() + FifthEighthDistance() + SixthEighthDistance(); } // FUNCTION: SHH 0x10ebc7b0 // shv_ipointspline.h:159
	float FrontThirdFiveEighthsDistance() { return ThirdEighthDistance() + FourthEighthDistance() + FifthEighthDistance() + SixthEighthDistance() + SeventhEighthDistance(); } // FUNCTION: SHH 0x10ebc820 // shv_ipointspline.h:160
	float FrontThirdSixEighthsDistance() { return ThirdEighthDistance() + FourthEighthDistance() + FifthEighthDistance() + SixthEighthDistance() + SeventhEighthDistance() + EighthEighthDistance(); } // FUNCTION: SHH 0x10ebc8a0 // shv_ipointspline.h:161
	float FrontFourthOneEighthsDistance(); // shv_ipointspline.h:163
	float FrontFourthTwoEighthsDistance() { return FourthEighthDistance() + FifthEighthDistance(); } // shv_ipointspline.h:164
	float FrontFourthThreeEighthsDistance() { return FourthEighthDistance() + FifthEighthDistance() + SixthEighthDistance(); } // shv_ipointspline.h:165
	float FrontFourthFourEighthsDistance() { return FourthEighthDistance() + FifthEighthDistance() + SixthEighthDistance() + SeventhEighthDistance(); } // FUNCTION: SHH 0x10ebc930 // shv_ipointspline.h:166
	float FrontFourthFiveEighthsDistance() { return FourthEighthDistance() + FifthEighthDistance() + SixthEighthDistance() + SeventhEighthDistance() + EighthEighthDistance(); } // FUNCTION: SHH 0x10ebc9a0 // shv_ipointspline.h:167
	float FrontFifthOneEighthsDistance(); // shv_ipointspline.h:169
	float FrontFifthTwoEighthsDistance() { return FifthEighthDistance() + SixthEighthDistance(); } // shv_ipointspline.h:170
	float FrontFifthThreeEighthsDistance() { return FifthEighthDistance() + SixthEighthDistance() + SeventhEighthDistance(); } // shv_ipointspline.h:171
	float FrontFifthFourEighthsDistance() { return FifthEighthDistance() + SixthEighthDistance() + SeventhEighthDistance() + EighthEighthDistance(); } // FUNCTION: SHH 0x10ebca20 // shv_ipointspline.h:172
	float FrontSixthOneEighthsDistance(); // shv_ipointspline.h:174
	float FrontSixthTwoEighthsDistance() { return SixthEighthDistance() + SeventhEighthDistance(); } // shv_ipointspline.h:175
	float FrontSixthThreeEighthsDistance() { return SixthEighthDistance() + SeventhEighthDistance() + EighthEighthDistance(); } // shv_ipointspline.h:176
	float FrontSeventhOneEighthsDistance(); // shv_ipointspline.h:178
	float FrontSeventhTwoEighthsDistance() { return SeventhEighthDistance() + EighthEighthDistance(); } // shv_ipointspline.h:179
	float FrontEighthOneEighthsDistance(); // shv_ipointspline.h:181
	float BackFirstOneEighthsDistance(); // shv_ipointspline.h:183
	float BackFirstTwoEighthsDistance() { return EighthEighthDistance() + SeventhEighthDistance(); } // shv_ipointspline.h:184
	float BackFirstThreeEighthsDistance() { return EighthEighthDistance() + SeventhEighthDistance() + SixthEighthDistance(); } // shv_ipointspline.h:185
	float BackFirstFourEighthsDistance() { return EighthEighthDistance() + SeventhEighthDistance() + SixthEighthDistance() + FifthEighthDistance(); } // FUNCTION: SHH 0x10ebca90 // shv_ipointspline.h:186
	float BackFirstFiveEighthsDistance() { return EighthEighthDistance() + SeventhEighthDistance() + SixthEighthDistance() + FifthEighthDistance() + FourthEighthDistance(); } // FUNCTION: SHH 0x10ebcb00 // shv_ipointspline.h:187
	float BackFirstSixEighthsDistance() { return EighthEighthDistance() + SeventhEighthDistance() + SixthEighthDistance() + FifthEighthDistance() + FourthEighthDistance() + ThirdEighthDistance(); } // FUNCTION: SHH 0x10ebcb80 // shv_ipointspline.h:188
	float BackFirstSevenEighthsDistance() { return EighthEighthDistance() + SeventhEighthDistance() + SixthEighthDistance() + FifthEighthDistance() + FourthEighthDistance() + ThirdEighthDistance() + SecondEighthDistance(); } // FUNCTION: SHH 0x10ebcc10 // shv_ipointspline.h:189
	float BackFirstEightEighthsDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float BackSecondOneEighthsDistance(); // shv_ipointspline.h:192
	float BackSecondTwoEighthsDistance() { return SeventhEighthDistance() + SixthEighthDistance(); } // shv_ipointspline.h:193
	float BackSecondThreeEighthsDistance() { return SeventhEighthDistance() + SixthEighthDistance() + FifthEighthDistance(); } // shv_ipointspline.h:194
	float BackSecondFourEighthsDistance() { return SeventhEighthDistance() + SixthEighthDistance() + FifthEighthDistance() + FourthEighthDistance(); } // FUNCTION: SHH 0x10ebccc0 // shv_ipointspline.h:195
	float BackSecondFiveEighthsDistance() { return SeventhEighthDistance() + SixthEighthDistance() + FifthEighthDistance() + FourthEighthDistance() + ThirdEighthDistance(); } // FUNCTION: SHH 0x10ebcd30 // shv_ipointspline.h:196
	float BackSecondSixEighthsDistance() { return SeventhEighthDistance() + SixthEighthDistance() + FifthEighthDistance() + FourthEighthDistance() + ThirdEighthDistance() + SecondEighthDistance(); } // FUNCTION: SHH 0x10ebcdb0 // shv_ipointspline.h:197
	float BackSecondSevenEighthsDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float BackThirdOneEighthsDistance(); // shv_ipointspline.h:200
	float BackThirdTwoEighthsDistance() { return SixthEighthDistance() + FifthEighthDistance(); } // shv_ipointspline.h:201
	float BackThirdThreeEighthsDistance() { return SixthEighthDistance() + FifthEighthDistance() + FourthEighthDistance(); } // shv_ipointspline.h:202
	float BackThirdFourEighthsDistance() { return SixthEighthDistance() + FifthEighthDistance() + FourthEighthDistance() + ThirdEighthDistance(); } // FUNCTION: SHH 0x10ebce40 // shv_ipointspline.h:203
	float BackThirdFiveEighthsDistance() { return SixthEighthDistance() + FifthEighthDistance() + FourthEighthDistance() + ThirdEighthDistance() + SecondEighthDistance(); } // FUNCTION: SHH 0x10ebceb0 // shv_ipointspline.h:204
	float BackThirdSixEighthsDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float BackFourthOneEighthsDistance(); // shv_ipointspline.h:207
	float BackFourthTwoEighthsDistance() { return FifthEighthDistance() + FourthEighthDistance(); } // shv_ipointspline.h:208
	float BackFourthThreeEighthsDistance() { return FifthEighthDistance() + FourthEighthDistance() + ThirdEighthDistance(); } // shv_ipointspline.h:209
	float BackFourthFourEighthsDistance() { return FifthEighthDistance() + FourthEighthDistance() + ThirdEighthDistance() + SecondEighthDistance(); } // FUNCTION: SHH 0x10ebcf30 // shv_ipointspline.h:210
	float BackFourthFiveEighthsDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float BackFifthOneEighthsDistance(); // shv_ipointspline.h:213
	float BackFifthTwoEighthsDistance() { return FourthEighthDistance() + ThirdEighthDistance(); } // shv_ipointspline.h:214
	float BackFifthThreeEighthsDistance() { return FourthEighthDistance() + ThirdEighthDistance() + SecondEighthDistance(); } // shv_ipointspline.h:215
	float BackFifthFourEighthsDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float BackSixthOneEighthsDistance(); // shv_ipointspline.h:218
	float BackSixthTwoEighthsDistance() { return ThirdEighthDistance() + SecondEighthDistance(); } // shv_ipointspline.h:219
	float BackSixthThreeEighthsDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float BackSeventhOneEighthsDistance(); // shv_ipointspline.h:222
	float BackSeventhTwoEighthsDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float BackEighthOneEighthsDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float FrontFirstQuarterDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float FrontSecondQuarterDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float FrontThirdQuarterDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float FrontFourthQuarterDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float BackFirstQuarterDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float BackSecondQuarterDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float BackThirdQuarterDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float BackFourthQuarterDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float FrontFirstOneQuartersDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float FrontFirstTwoQuartersDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float FrontFirstThreeQuartersDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float BackFirstOneQuartersDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float BackFirstTwoQuartersDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float BackFirstThreeQuartersDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float FrontHalfDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
	float BackHalfDistance(); // no body in the PDB (shv_ipointspline.h; body not recovered)
}; // sizeof 0x60
// A curve that runs through its control points and can continue in another spline.
struct TSplineCR {
	TSplineCR(); // shv_ipointspline.cpp:760
	TSplineCR(TArray<TVector>& dPosition, const TVector& Up, bool bLinear, float DeviationUp, float DeviationDown, float DeviationRight, float DeviationLeft); // shv_ipointspline.cpp:773
	TSplineCR(TArray<TVector>& dPosition, TArray<TVector>& dUp, bool bLinear, float DeviationUp, float DeviationDown, float DeviationRight, float DeviationLeft); // shv_ipointspline.cpp:791
	TSplineCR(TArray<TVector>& dPosition, TArray<TVector>& dUp, TArray<bool>& dbLinear, TArray<float>& dDeviationUp, TArray<float>& dDeviationDown, TArray<float>& dDeviationRight, TArray<float>& dDeviationLeft); // shv_ipointspline.cpp:809
	~TSplineCR(); // shv_ipointspline.cpp:1884
	bool Init(); // shv_ipointspline.cpp:818
	void ComputeArcLengths(); // shv_ipointspline.cpp:865
	void GetNearestPointOnSpline(TVector& inputLocation, TSplineCRQueryParams& outputParams); // shv_ipointspline.cpp:948
	void GetNearestPointByTime(float time, TSplineCRQueryParams& outputParams, bool ignoreDerivatives); // shv_ipointspline.cpp:1028
	TControlPoint* GetControlPoint(unsigned int index); // shv_ipointspline.cpp:1039
	TControlPoint* GetFirstTruControlPoint(); // shv_ipointspline.cpp:1047
	TControlPoint* GetLastTruControlPoint(); // shv_ipointspline.cpp:1052
	float GetSplineTime(); // shv_ipointspline.cpp:1060
	bool PrependControlPoint(TVector& Position, const TVector& Up, bool bLinear, float DeviationUp, float DeviationDown, float DeviationRight, float DeviationLeft); // shv_ipointspline.cpp:1072
	bool PrependControlPoint(TControlPoint* pControlPoint); // shv_ipointspline.cpp:1098
	bool AppendControlPoint(TVector& Position, const TVector& Up, bool bLinear, float DeviationUp, float DeviationDown, float DeviationRight, float DeviationLeft); // shv_ipointspline.cpp:1125
	bool AppendControlPoint(TControlPoint* pControlPoint); // shv_ipointspline.cpp:1158
	bool InsertControlPoint(int segmentIndex, TVector& Position, const TVector& Up, bool bLinear, float DeviationUp, float DeviationDown, float DeviationRight, float DeviationLeft); // shv_ipointspline.cpp:1181
	bool InsertControlPoint(int segmentIndex, TControlPoint* pControlPoint); // shv_ipointspline.cpp:1206
	void RemoveAll(); // shv_ipointspline.cpp:1237
	unsigned int NumControlPoints();
	unsigned int NumSegments() { return m_dpControlPoints.Length() - 3; } // shv_ipointspline.h:303
	unsigned int NumCombinedSegments() { return m_numCombinedSegments; } // shv_ipointspline.h:304
	unsigned int CalculateNumCombinedSegments(); // shv_ipointspline.cpp:1766
	bool IsSplineValid() { return m_dpControlPoints.Length() >= 4; } // shv_ipointspline.h:306
	void Deviation(float time, float& DeviationUp, float& DeviationDown, float& DeviationRight, float& DeviationLeft); // shv_ipointspline.cpp:1743
	TVector GenerateRandomPoint(float time); // shv_ipointspline.cpp:1782
	TControlPoint GenerateRandomControlPoint(float time); // shv_ipointspline.cpp:1799
	void GenerateRandomSpline(TArray<TVector>& dControlPoint, TArray<TVector>& dControlUp); // shv_ipointspline.cpp:1813
	void GenerateRandomSpline(TArray<TVector>& dControlPoint, TArray<TVector>& dControlUp, TVector& startPoint); // shv_ipointspline.cpp:1830
	TSplineCR* GenerateRandomSpline(); // shv_ipointspline.cpp:1852
	TSplineCR* GenerateRandomSpline(TVector& startPoint); // shv_ipointspline.cpp:1868
	TSplineCR* Reverse(); // shv_ipointspline.cpp:1900
	TSplineCR* Reverse(TSplineCR* pPrevSpline); // shv_ipointspline.cpp:1907
	void SetRenderSpline(bool bEnable); // shv_ipointspline.cpp:1541
	void SetRenderVolume(bool bEnable); // shv_ipointspline.cpp:1548
	void RenderSpline(float Increment, bool bWholeSpline); // shv_ipointspline.cpp:1555
	void RenderVolume(float Increment, bool bWholeSpline); // shv_ipointspline.cpp:1629
	TVector InterpVector(float time); // shv_ipointspline.cpp:1254
	TMatrix3 InterpMatrix3(float time, float& velocity); // shv_ipointspline.cpp:1276
	TMatrix4 InterpMatrix4(float time, float& velocity); // shv_ipointspline.cpp:1296
	TVector FirstDerivative(float time); // shv_ipointspline.cpp:1316
	TVector SecondDerivative(float time); // shv_ipointspline.cpp:1337
	float ArcLength() { return m_totalLength; } // shv_ipointspline.h:337
	float ArcLength(float Time1, float Time2); // shv_ipointspline.cpp:1357
	float ArcLength(float Time); // shv_ipointspline.cpp:1382
	float SegmentArcLength(unsigned int seg); // shv_ipointspline.cpp:1414
	float FindTime(float dist, float accuracy); // shv_ipointspline.cpp:1431
	int m_id; /* +0x000 */
	TArray<TControlPoint *> m_dpControlPoints; /* +0x004 */
	bool m_bInited; /* +0x024 */
	bool m_bArcLengthsCalculated; /* +0x025 */
	float m_totalLength; /* +0x028 */
	bool m_bRenderSpline; /* +0x02C */
	bool m_bRenderVolume; /* +0x02D */
	int m_nextSplineID; /* +0x030 */
	TSplineCR* m_pNextSpline; /* +0x034 */
	unsigned int m_numCombinedSegments; /* +0x038 */
}; // sizeof 0x3C
// A spline point's settings, copied from the level object for the spline manager.
struct TStrippedIPointSpline {
	TStrippedIPointSpline(); // shv_ipointspline.cpp:683
	int m_id; /* +0x000 */
	TVector m_position; /* +0x010 */
	TVector m_up; /* +0x020 */
	float m_deviationRight; /* +0x030 */
	float m_deviationLeft; /* +0x034 */
	float m_deviationUp; /* +0x038 */
	float m_deviationDown; /* +0x03C */
	bool m_bLinear; /* +0x040 */
	int m_nextPointID; /* +0x044 */
	TStrippedIPointSpline* m_pNext; /* +0x048 */
	bool m_bNextPointIsNewSpline; /* +0x04C */
	void Prop_Serialize(TScriptDef* pScriptDef); // shv_ipointspline.cpp:687
}; // sizeof 0x50
// Editor object for one control point of a spline. It links to the next point.
struct IPointSpline : public IPoint /* +0x0 */ {
	INSTANCE_DECLARE(IPointSpline, IPoint, true)
	IPointSpline();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
	virtual const char* SlayEd_QueryDrawSpriteID();
	void SlayEd_DrawSpline(TArray<TInstRenderData *>& dList);
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual int SlayEd_Tick(float elapsed);
	virtual bool SlayEd_CanBeManaged() { return true; } // FUNCTION: SHH 0x10eba790
	bool m_bLinear; /* +0x230 */
	bool unk231; /* +0x231 */
	TMatrix4 unk240; /* +0x240 */
	float m_deviationUp; /* +0x280 */
	float m_deviationDown; /* +0x284 */
	float m_deviationRight; /* +0x288 */
	float m_deviationLeft; /* +0x28C */
	IInstancePtr<IPointSpline> m_pNextPoint; /* +0x290 */
	bool m_bNextPointIsNewSpline; /* +0x294 */
	bool m_bForceDraw; /* +0x295 */
	float m_renderIncrement; /* +0x298 */
}; // sizeof 0x2A0
// Builds the splines from the points placed in a level, owns them and finds them by id.
struct ISplineManager : public IObject /* +0x0 */ {
	static ISplineManager* s_pSplineManager;
	static ISplineManager* GetSplineManager() { return s_pSplineManager; } // shv_ipointspline.h:354
	INSTANCE_DECLARE(ISplineManager, IObject, false)
	TArray<TStrippedIPointSpline> m_dSlayEdControlPoints; /* +0x220 */
	TArray<TSplineCR *> m_dpSplines; /* +0x240 */
	int m_nextID; /* +0x260 */
	ISplineManager(); // shv_ipointspline.cpp:327
	virtual ~ISplineManager(); // override, shv_ipointspline.cpp:338
	virtual bool SlayEd_BorrowData(IObject* pObj);
	virtual void Prop_Serialize(); // override, shv_ipointspline.cpp:385
	virtual bool Init(); // override, shv_ipointspline.cpp:391
	void GatherStartPoints();
	virtual void Event_Delete(); // override, shv_ipointspline.cpp:514
	TSplineCR* GetSpline(int objectID); // shv_ipointspline.cpp:538
	int AddSpline(TSplineCR* pSpline); // shv_ipointspline.cpp:549
	TSplineCR* CreateSpline(TArray<TVector>& dControlPoints, const TVector& up, bool bLinear, float DeviationRight, float DeviationLeft, float DeviationUp, float DeviationDown); // shv_ipointspline.cpp:564
	TSplineCR* CreateSpline(TArray<TVector>& dControlPoints, TArray<TVector>& dControlUp, bool bLinear, float DeviationRight, float DeviationLeft, float DeviationUp, float DeviationDown); // shv_ipointspline.cpp:583
	TSplineCR* CreateSpline(TArray<TVector>& dControlPoints, TArray<TVector>& dControlUp, TArray<bool>& dbLinear, TArray<float>& dDeviationRight, TArray<float>& dDeviationLeft, TArray<float>& dDeviationUp, TArray<float>& dDeviationDown); // shv_ipointspline.cpp:601
	TSplineCR* CreateRandomSpline(TSplineCR* pSpline); // shv_ipointspline.cpp:631
	TSplineCR* CreateRandomSpline(int id); // shv_ipointspline.cpp:619
	void ReleaseSpline(TSplineCR* pSpline); // shv_ipointspline.cpp:655
	void ReleaseSpline(int id); // shv_ipointspline.cpp:643
	virtual void Tick(const TGTickParams& params); // override, shv_ipointspline.cpp:523
}; // sizeof 0x270

float SplineCRArcLength(const float t1, const float t2, TControlPoint& ControlPoint0, TControlPoint& ControlPoint1, TControlPoint& ControlPoint2, TControlPoint& ControlPoint3, const float Increment);
// Returns the length between t1 and t2 within one segment of a list of control points.
inline float SplineCRArcLength(const float t1, const float t2, const unsigned int segment, const TArray<TControlPoint*>& dpControlPoints, const float Increment) // FUNCTION: SHH 0x10ebbe80
{
	TControlPoint& ControlPoint0 = *dpControlPoints[segment];
	TControlPoint& ControlPoint1 = *dpControlPoints[segment + 1];
	TControlPoint& ControlPoint2 = *dpControlPoints[segment + 2];
	TControlPoint& ControlPoint3 = *dpControlPoints[segment + 3];

	return SplineCRArcLength(t1, t2, ControlPoint0, ControlPoint1, ControlPoint2, ControlPoint3, Increment);
}
// Blends four numbers along the curve: gives ControlPoint1 at t = 0 and ControlPoint2 at t = 1.
inline float SplineCRInterp(const float t, const float ControlPoint0, const float ControlPoint1, const float ControlPoint2, const float ControlPoint3) // FUNCTION: SHH 0x10ebaaa0
{
	const float t2 = t * t;
	const float t3 = t2 * t;

	return (t2 - 0.5f * t - 0.5f * t3) * ControlPoint0
		+ (1.0 - t2 * 2.5 + t3 * 1.5) * ControlPoint1
		+ (t * 0.5 + 2.0f * t2 - t3 * 1.5) * ControlPoint2
		+ ((t3 - t2) * 0.5) * ControlPoint3;
}
// Returns the position on the curve, from ControlPoint1 at t = 0 to ControlPoint2 at t = 1.
inline TVector SplineCRInterp(const float t, const TVector& ControlPoint0, const TVector& ControlPoint1, const TVector& ControlPoint2, const TVector& ControlPoint3) // FUNCTION: SHH 0x10ebab80
{
	const float t2 = t * t;
	const float t3 = t2 * t;

	return ControlPoint0 * (t2 - 0.5f * t - 0.5f * t3)
		+ ControlPoint1 * (1.0 - t2 * 2.5 + t3 * 1.5)
		+ ControlPoint2 * (t * 0.5 + t2 * 2.0 - t3 * 1.5)
		+ ControlPoint3 * ((t3 - t2) * 0.5);
}
// Returns the position at t within a segment, on a straight line if the segment is marked linear.
inline TVector SplineCRInterp(const float t, const unsigned int segment, const TArray<TControlPoint*>& dpControlPoints) // FUNCTION: SHH 0x10ebb3b0
{
	if (dpControlPoints[segment + 1]->m_bLinear)
		return dpControlPoints[segment + 1]->m_position
			+ (dpControlPoints[segment + 2]->m_position - dpControlPoints[segment + 1]->m_position) * t;

	return SplineCRInterp(t, dpControlPoints[segment]->m_position, dpControlPoints[segment + 1]->m_position,
		dpControlPoints[segment + 2]->m_position, dpControlPoints[segment + 3]->m_position);
}
// Returns the position for a time counted from the start of the list, one unit per segment.
inline TVector SplineCRInterp(const float time, const TArray<TControlPoint*>& dpControlPoints)
{
	unsigned int segment = (unsigned int)time;

	float t = time - segment;
	return SplineCRInterp(t, segment, dpControlPoints);
}
// Returns the velocity on the curve at t, which is the first derivative of the position.
inline TVector SplineCRFirstDerivative(const float t, const TVector& ControlPoint0, const TVector& ControlPoint1, const TVector& ControlPoint2, const TVector& ControlPoint3) // FUNCTION: SHH 0x10ebad40
{
	const float t2 = t * t;

	return ControlPoint0 * (t * 2.0 - 0.5 - t2 * 1.5)
		+ ControlPoint1 * (t2 * 4.5 - t * 5.0)
		+ ControlPoint2 * (t * 4.0 + 0.5 - t2 * 4.5)
		+ ControlPoint3 * (t2 * 1.5 - t);
}
// Returns the velocity at t within a segment. It is constant if the segment is marked linear.
inline TVector SplineCRFirstDerivative(const float t, const unsigned int segment, const TArray<TControlPoint*>& dpControlPoints) // FUNCTION: SHH 0x10ebbb90
{
	if (dpControlPoints[segment + 1]->m_bLinear)
		return dpControlPoints[segment + 2]->m_position - dpControlPoints[segment + 1]->m_position;

	return SplineCRFirstDerivative(t, dpControlPoints[segment]->m_position, dpControlPoints[segment + 1]->m_position,
		dpControlPoints[segment + 2]->m_position, dpControlPoints[segment + 3]->m_position);
}
// Returns the velocity for a time counted from the start of the list, one unit per segment.
inline TVector SplineCRFirstDerivative(const float time, const TArray<TControlPoint*>& dpControlPoints)
{
	unsigned int segment = (unsigned int)time;

	float t = time - segment;
	return SplineCRFirstDerivative(t, segment, dpControlPoints);
}
// Returns the orientation on the curve: Z points along it, Y towards Up. Also gives the speed.
inline TMatrix3 SplineCRMatrix3(const float t, const TVector& ControlPoint0, const TVector& ControlPoint1, const TVector& ControlPoint2, const TVector& ControlPoint3, float& velocity, const TVector& Up) // FUNCTION: SHH 0x10ebb6d0
{
	TMatrix3 m;
	m.rz = SplineCRFirstDerivative(t, ControlPoint0, ControlPoint1, ControlPoint2, ControlPoint3);
	velocity = m.rz.Normalize();
	m.rx = Up % m.rz;
	m.rx.Normalize();
	m.ry = m.rz % m.rx;
	return m;
}
// Returns the orientation on the curve with an up vector blended from the four control points.
inline TMatrix3 SplineCRMatrix3(const float t, const TVector& ControlPoint0, const TVector& ControlPoint1, const TVector& ControlPoint2, const TVector& ControlPoint3, const TVector& Up0, const TVector& Up1, const TVector& Up2, const TVector& Up3, float& velocity) // FUNCTION: SHH 0x10ebaec0
{
	TVector up = SplineCRInterp(t, Up0, Up1, Up2, Up3);
	return SplineCRMatrix3(t, ControlPoint0, ControlPoint1, ControlPoint2, ControlPoint3, velocity, up);
}
// Returns the orientation at t within a segment. It follows the curve even in linear segments.
inline TMatrix3 SplineCRMatrix3(const float t, const unsigned int segment, const TArray<TControlPoint*>& dpControlPoints, float& velocity) // FUNCTION: SHH 0x10ebb520
{
	return SplineCRMatrix3(t,
		dpControlPoints[segment]->m_position, dpControlPoints[segment + 1]->m_position,
		dpControlPoints[segment + 2]->m_position, dpControlPoints[segment + 3]->m_position,
		dpControlPoints[segment]->m_up, dpControlPoints[segment + 1]->m_up,
		dpControlPoints[segment + 2]->m_up, dpControlPoints[segment + 3]->m_up,
		velocity);
}
// Returns the orientation for a time counted from the start of the list, one unit per segment.
inline TMatrix3 SplineCRMatrix3(const float time, const TArray<TControlPoint*>& dpControlPoints, float& velocity)
{
	unsigned int segment = (unsigned int)time;

	float t = time - segment;
	return SplineCRMatrix3(t, segment, dpControlPoints, velocity);
}
// Returns both position and orientation on the curve at t, and gives the speed.
inline TMatrix4 SplineCRMatrix4(const float t, const TVector& ControlPoint0, const TVector& ControlPoint1, const TVector& ControlPoint2, const TVector& ControlPoint3, const TVector& Up0, const TVector& Up1, const TVector& Up2, const TVector& Up3, float& velocity)
{
	return TMatrix4(
		SplineCRMatrix3(t, ControlPoint0, ControlPoint1, ControlPoint2, ControlPoint3, Up0, Up1, Up2, Up3, velocity),
		SplineCRInterp(t, ControlPoint0, ControlPoint1, ControlPoint2, ControlPoint3));
}
// Returns position and orientation at t within a segment, on the curve even if it is marked linear.
inline TMatrix4 SplineCRMatrix4(const float t, const unsigned int segment, const TArray<TControlPoint*>& dpControlPoints, float& velocity) // FUNCTION: SHH 0x10ebb840
{
	return TMatrix4(
		SplineCRMatrix3(t,
			dpControlPoints[segment]->m_position, dpControlPoints[segment + 1]->m_position,
			dpControlPoints[segment + 2]->m_position, dpControlPoints[segment + 3]->m_position,
			dpControlPoints[segment]->m_up, dpControlPoints[segment + 1]->m_up,
			dpControlPoints[segment + 2]->m_up, dpControlPoints[segment + 3]->m_up,
			velocity),
		SplineCRInterp(t, dpControlPoints[segment]->m_position, dpControlPoints[segment + 1]->m_position,
			dpControlPoints[segment + 2]->m_position, dpControlPoints[segment + 3]->m_position));
}
// Returns position and orientation for a time counted from the start of the list, one unit per segment.
inline TMatrix4 SplineCRMatrix4(const float time, const TArray<TControlPoint*>& dpControlPoints, float& velocity)
{
	unsigned int segment = (unsigned int)time;

	float t = time - segment;
	return SplineCRMatrix4(t, segment, dpControlPoints, velocity);
}
// Returns the acceleration on the curve at t, which is the second derivative of the position.
inline TVector SplineCRSecondDerivative(const float t, const TVector& ControlPoint0, const TVector& ControlPoint1, const TVector& ControlPoint2, const TVector& ControlPoint3) // FUNCTION: SHH 0x10ebbd50
{
	return ControlPoint0 * (2.0 - t * 3.0)
		+ ControlPoint1 * (t * 9.0 - 5.0)
		+ ControlPoint2 * (4.0 - t * 9.0)
		+ ControlPoint3 * (t * 3.0 - 1.0);
}
// Returns the acceleration at t within a segment, for the curve even if the segment is marked linear.
inline TVector SplineCRSecondDerivative(const float t, const unsigned int segment, const TArray<TControlPoint*>& dpControlPoints) // FUNCTION: SHH 0x10ebbcb0
{
	return SplineCRSecondDerivative(t, dpControlPoints[segment]->m_position, dpControlPoints[segment + 1]->m_position,
		dpControlPoints[segment + 2]->m_position, dpControlPoints[segment + 3]->m_position);
}
// Returns the acceleration for a time counted from the start of the list, one unit per segment.
inline TVector SplineCRSecondDerivative(const float time, const TArray<TControlPoint*>& dpControlPoints)
{
	unsigned int segment = (unsigned int)time;

	float t = time - segment;
	return SplineCRSecondDerivative(t, segment, dpControlPoints);
}
// Blends the allowed deviations of the control points at t within a segment.
inline void SplineCRDeviation(const float t, const unsigned int segment, const TArray<TControlPoint*>& dpControlPoints, float& DeviationUp, float& DeviationDown, float& DeviationRight, float& DeviationLeft) // FUNCTION: SHH 0x10ebbf30
{
	DeviationUp = SplineCRInterp(t, dpControlPoints[segment]->m_deviationUp, dpControlPoints[segment + 1]->m_deviationUp,
		dpControlPoints[segment + 2]->m_deviationUp, dpControlPoints[segment + 3]->m_deviationUp);
	DeviationDown = SplineCRInterp(t, dpControlPoints[segment]->m_deviationDown, dpControlPoints[segment + 1]->m_deviationDown,
		dpControlPoints[segment + 2]->m_deviationDown, dpControlPoints[segment + 3]->m_deviationDown);
	DeviationRight = SplineCRInterp(t, dpControlPoints[segment]->m_deviationRight, dpControlPoints[segment + 1]->m_deviationRight,
		dpControlPoints[segment + 2]->m_deviationRight, dpControlPoints[segment + 3]->m_deviationRight);
	DeviationLeft = SplineCRInterp(t, dpControlPoints[segment]->m_deviationLeft, dpControlPoints[segment + 1]->m_deviationLeft,
		dpControlPoints[segment + 2]->m_deviationLeft, dpControlPoints[segment + 3]->m_deviationLeft);
}
// Gives the allowed deviations for a time counted from the start of the list, one unit per segment.
inline void SplineCRDeviation(const float time, const TArray<TControlPoint*>& dpControlPoints, float& DeviationUp, float& DeviationDown, float& DeviationRight, float& DeviationLeft)
{
	unsigned int segment = (unsigned int)time;
	float t = time - segment;

	SplineCRDeviation(t, segment, dpControlPoints, DeviationUp, DeviationDown, DeviationRight, DeviationLeft);
}
// Measures the curve from t1 to t2 in straight steps of Increment. A last partial step is left out.
inline float SplineCRArcLength(const float t1, const float t2, const TVector& ControlPoint0, const TVector& ControlPoint1, const TVector& ControlPoint2, const TVector& ControlPoint3, const float Increment) // FUNCTION: SHH 0x10ebb270
{
	float length = 0.0f;
	bool first = true;
	TVector p1;
	TVector p2;
	float t = t1;
	while (t <= t2)
	{
		p1 = SplineCRInterp(t, ControlPoint0, ControlPoint1, ControlPoint2, ControlPoint3);
		if (!first)
			length += (p1 - p2).Length();
		else
			first = false;
		p2 = p1;
		t += Increment;
	}
	return length;
}

void SplineCRRender(const float Increment, const TVector& ControlPoint0, const TVector& ControlPoint1, const TVector& ControlPoint2, const TVector& ControlPoint3, const TVector& Up0, const TVector& Up1, const TVector& Up2, const TVector& Up3, const bool bRenderUp);

#endif

