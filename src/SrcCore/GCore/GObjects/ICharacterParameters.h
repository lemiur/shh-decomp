#ifndef ICHARACTERPARAMETERS_H
#define ICHARACTERPARAMETERS_H

struct ICharacterParams {
	float fHeight_Top_Cylinder;
	float fHeight_Bottom_Cylinder;
	float fHeight_Step;
	float fDefault_Step_Height;
	float fMovement_Drop_Trace_Dist;
	int nMomentum_Time_Min;
	int nMomentum_Time_Max;
	int nMomentum_Delay_Min;
	int nMomentum_Delay_Max;
	int nMomentum_Strong_Veloc;
	int nMomentum_Peak_Veloc_Time;
	float fLedge_height;
	float fLedge_depth;
	float fLedge_cosAngle;
	float fMinSlopeCosine;
	float fEnviron_Push_Epsilon;
	float fDrop_Distance;
	float fVertical_Escape_Velocity;
	float fMovement_Drop_Linetrace_Epsilon;
	ICharacterParams() // FUNCTION: SHH 0x1055d7c0
		: fHeight_Top_Cylinder(30.0f),
		  fHeight_Bottom_Cylinder(12.0f),
		  fHeight_Step(22.0f),
		  fDefault_Step_Height(15.0f),
		  fMovement_Drop_Trace_Dist(50.0f),
		  nMomentum_Time_Min(0),
		  nMomentum_Time_Max(30),
		  nMomentum_Delay_Min(0),
		  nMomentum_Delay_Max(2),
		  nMomentum_Strong_Veloc(225),
		  nMomentum_Peak_Veloc_Time(0),
		  fLedge_height(18.0f),
		  fLedge_depth(4.0f),
		  fLedge_cosAngle(0.26f),
		  fMinSlopeCosine(0.71f),
		  fEnviron_Push_Epsilon(0.01f),
		  fDrop_Distance(18.0f),
		  fVertical_Escape_Velocity(1.0f),
		  fMovement_Drop_Linetrace_Epsilon(0.01f)
	{
	}
};

#endif
