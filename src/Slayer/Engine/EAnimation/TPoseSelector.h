#ifndef TPOSESELECTOR_H
#define TPOSESELECTOR_H

struct TPoseSelector {
	TPoseSelector();
	TPoseSelector(int, int);
	TPoseSelector(int, int, int, int);
	struct TPoseResults {
		TPoseResults(); // tposeselector.h:63
		float fFrame; /* +0x000 */
		float fWeight; /* +0x004 */
		void Reset(); // tposeselector.h:67
	}; // sizeof 0x8
	typedef TPoseSelector::TPoseResults PoseSelectResult;
	struct TPoseWeights {
		TPoseWeights();
		float xWeight; /* +0x000 */
		float yWeight; /* +0x004 */
		void Reset();
	}; // sizeof 0x8
	typedef TPoseSelector::TPoseWeights PoseSelectWeights;
	void SetFPS(int);
	void SetPoseCounts_2Axis(int, int);
	void SetPoseCounts_Perimiter(int, int, int, int);
	void GetPoseSelector(TPoseSelector::TPoseResults&, TPoseSelector::TPoseWeights&);
	int GetPosesCountHoriz() const { return m_dPosesCounts[0]; } // tposeselector.h:84
	int GetPosesCountVert() const { return m_dPosesCounts[1]; } // tposeselector.h:85
	int GetPosesCountTotal() const;
private:
	float m_fFPSConversion; /* +0x000 */
	int m_dPosesCounts[4]; /* +0x004 */
}; // sizeof 0x14

inline TPoseSelector::TPoseResults::TPoseResults()
{
	Reset();
}

inline void TPoseSelector::TPoseResults::Reset()
{
	fFrame = 0.0f;
	fWeight = 0.0f;
}

#endif
