#ifndef RNDCAMERA_H
#define RNDCAMERA_H

struct TRndSMData
{
private:
	unsigned int m_current[4];
	void SetBits(unsigned int flag);

public:
	TRndSMData();
	TRndSMData(unsigned int flag);
	TRndSMData& operator|=(unsigned int flag);
	TRndSMData& operator|=(const TRndSMData& mask);
	unsigned int operator&(unsigned int flag) const;
	unsigned int operator&(const TRndSMData& mask) const;
	TRndSMData& operator&=(unsigned int flag);
	TRndSMData& operator&=(const TRndSMData& mask);
	bool operator==(unsigned int flag) const;
	bool operator==(const TRndSMData& mask) const;
	void SetBit(unsigned int bitNum);
};

#endif
