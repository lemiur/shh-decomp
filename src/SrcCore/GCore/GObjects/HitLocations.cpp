#include "HitLocations.h"
#include "StdHashString.h"
#include "StdString.h"
#include "StdIDString.hpp"
#include <exception>
enum
{
	HIT_LOCATION_STATE_MASK = 0x07,
	HIT_LOCATION_HEIGHT_MASK = 0xF0,
	HIT_LOCATION_DIRECTION_MASK = 0x880F00,
	HIT_LOCATION_BODY_MASK = 0x7777F000
};
bool THitLocations::MatchTableFlags(unsigned int hitFlags, unsigned int tableFlags) // FUNCTION: SHH 0x10703770
{





	for (int n = 0; m_hitLocationGroups[n]; ++n)
	{
		unsigned int group = m_hitLocationGroups[n];
		if (tableFlags != ~0U && (tableFlags & group))
		{
			if (!(hitFlags & group & tableFlags))
				return false;
		}
	}
	return true;
}
// Returns the flags for a hit location name such as "LEG" or "fhigh", or 0 if the name is unknown.
unsigned int THitLocations::NameToFlag(const char* pName) // FUNCTION: SHH 0x107037d0
{
	if (!*pName)
		return 0;

	if (!g_hLocation)
	{
		int n = 0;
		for (int i = 0; m_hitLocationCombo[i].pDesc; ++i)
			++n;
		for (int i = 0; m_hitLocationMember[i].pDesc; ++i)
			++n;

		g_hLocation = new THashString<unsigned int, 77>(false, n);

		for (int i = 0; m_hitLocationCombo[i].pDesc; ++i)
			g_hLocation->Insert(m_hitLocationCombo[i].pDesc, m_hitLocationCombo[i].flags);

		for (int i = 0; m_hitLocationMember[i].pDesc; ++i)
			g_hLocation->Insert(m_hitLocationMember[i].pDesc, m_hitLocationMember[i].flags);
	}

	unsigned int flags;
	if (g_hLocation->Find(flags, pName))
		return flags;

	return 0;
}

// Returns the name that stands for exactly these flags, or null if there is none. Plain locations take
// precedence over combined ones.
const char* THitLocations::FlagToName(unsigned int location) // FUNCTION: SHH 0x10703980
{
	for (int i = 0; m_hitLocationMember[i].pDesc; ++i)
	{
		if (m_hitLocationMember[i].flags == location)
			return m_hitLocationMember[i].pDesc;
	}

	for (int i = 0; m_hitLocationCombo[i].pDesc; ++i)
	{
		if (m_hitLocationCombo[i].flags == location)
			return m_hitLocationCombo[i].pDesc;
	}
	return 0;
}

// Lists the plain hit locations that share a flag with the given ones, each name followed by a space.
TString THitLocations::FlagToNames(unsigned int location) // FUNCTION: SHH 0x10703a10
{
	TString names;
	for (int i = 0; m_hitLocationMember[i].pDesc; ++i)
	{
		if (m_hitLocationMember[i].flags & location)
		{
			names.Append(TString(m_hitLocationMember[i].pDesc));
			names.Append(" ");
		}
	}

	return names;
}


THashString<unsigned int, 77>* g_hLocation; // GLOBAL: SHH 0x11a9fc68

// GLOBAL: SHH 0x118e82bc
unsigned int THitLocations::m_hitLocationGroups[] =
{
	HIT_LOCATION_STATE_MASK,
	HIT_LOCATION_HEIGHT_MASK,
	HIT_LOCATION_DIRECTION_MASK,
	HIT_LOCATION_BODY_MASK,
	0
};


// GLOBAL: SHH 0x118e82d0
THitLocations::THitLocationMember THitLocations::m_hitLocationCombo[] =
{
	{ "fhead", 0x180 },
	{ "bhead", 0x880 },
	{ "lhead", 0x280 },
	{ "rhead", 0x480 },
	{ "fhigh", 0x140 },
	{ "bhigh", 0x840 },
	{ "lhigh", 0x240 },
	{ "rhigh", 0x440 },
	{ "flow", 0x120 },
	{ "blow", 0x820 },
	{ "llow", 0x220 },
	{ "rlow", 0x420 },
	{ "fmid", 0x110 },
	{ "bmid", 0x810 },
	{ "lmid", 0x210 },
	{ "rmid", 0x410 },
	{ "bfhigh", 0x142 },
	{ "bbhigh", 0x842 },
	{ "blhigh", 0x242 },
	{ "brhigh", 0x442 },
	{ "bflow", 0x122 },
	{ "bblow", 0x822 },
	{ "bllow", 0x222 },
	{ "brlow", 0x422 },
	{ "bfmid", 0x112 },
	{ "bbmid", 0x812 },
	{ "blmid", 0x212 },
	{ "brmid", 0x412 },
	{ "afhigh", 0x144 },
	{ "abhigh", 0x844 },
	{ "aflow", 0x124 },
	{ "ablow", 0x824 },
	{ "AIR_HEAD", 0x84 },
	{ "AIR_HIGH", 0x44 },
	{ "AIR_LOW", 0x24 },
	{ "AIR_FRONT", 0x44 }, // NOTE: The original uses the same flag as AIR_HIGH.
	{ "AIR_BACK", 0x804 },
	{ "BLK_HIGH", 0x42 },
	{ "BLK_LOW", 0x22 },
	{ "BLK_MID", 0x12 },
	{ "BLK_FRONT", 0x102 },
	{ "BLK_BACK", 0x802 },
	{ "BLK_LEFT", 0x202 },
	{ "BLK_RIGHT", 0x402 },
	{ 0, 0 }
};














// GLOBAL: SHH 0x118e8438
THitLocations::THitLocationMember THitLocations::m_hitLocationMember[] =
{
	{ "FRONT", 0x100 },
	{ "BACK", 0x800 },
	{ "LEFT", 0x200 },
	{ "RIGHT", 0x400 },
	{ "FRONT180", 0x80000 },
	{ "BACK180", 0x800000 },
	{ "HEAD", 0x80 },
	{ "HIGH", 0x40 },
	{ "MID", 0x10 },
	{ "LOW", 0x20 },
	{ "AIR", 0x4 },
	{ "BLOCK", 0x2 },
	{ "RSHOULDER", 0x2000 },
	{ "LSHOULDER", 0x4000 },
	{ "ABDOMEN", 0x8000 },
	{ "CHEST", 0x1000 },
	{ "TORSO", 0xF000 },
	{ "RLEG", 0x70000 },
	{ "RTHIGH", 0x10000 },
	{ "RCALF", 0x20000 },
	{ "RFOOT", 0x40000 },
	{ "LLEG", 0x700000 },
	{ "LTHIGH", 0x100000 },
	{ "LCALF", 0x200000 },
	{ "LFOOT", 0x400000 },
	{ "LEG", 0x770000 },
	{ "RARM", 0x7000000 },
	{ "RUPPERARM", 0x2000000 },
	{ "RFOREARM", 0x1000000 },
	{ "RHAND", 0x4000000 },
	{ "LARM", 0x70000000 },
	{ "LUPPERARM", 0x20000000 },
	{ "LFOREARM", 0x10000000 },
	{ "LHAND", 0x40000000 },
	{ "ARM", 0x77000000 },
	{ 0, 0 }
};


































static const TIDString g_idsFront = TIDStringLiteral("FRONT");
static const TIDString g_idsBack = TIDStringLiteral("BACK");
static const TIDString g_idsLeft = TIDStringLiteral("LEFT");
static const TIDString g_idsRight = TIDStringLiteral("RIGHT");
static const TIDString g_idsFront180 = TIDStringLiteral("FRONT180");
static const TIDString g_idsBack180 = TIDStringLiteral("BACK180");
static const TIDString g_idsHead = TIDStringLiteral("HEAD");
static const TIDString g_idsHigh = TIDStringLiteral("HIGH");
static const TIDString g_idsMid = TIDStringLiteral("MID");
static const TIDString g_idsLow = TIDStringLiteral("LOW");
static const TIDString g_idsAir = TIDStringLiteral("AIR");
static const TIDString g_idsBlock = TIDStringLiteral("BLOCK");
static const TIDString g_idsRShoulder = TIDStringLiteral("RSHOULDER");
static const TIDString g_idsLShoulder = TIDStringLiteral("LSHOULDER");
static const TIDString g_idsAbdomen = TIDStringLiteral("ABDOMEN");
static const TIDString g_idsChest = TIDStringLiteral("CHEST");
static const TIDString g_idsTorso = TIDStringLiteral("TORSO");
static const TIDString g_idsRLeg = TIDStringLiteral("RLEG");
static const TIDString g_idsRThigh = TIDStringLiteral("RTHIGH");
static const TIDString g_idsRCalf = TIDStringLiteral("RCALF");
static const TIDString g_idsRFoot = TIDStringLiteral("RFOOT");
static const TIDString g_idsLLeg = TIDStringLiteral("LLEG");
static const TIDString g_idsLThigh = TIDStringLiteral("LTHIGH");
static const TIDString g_idsLCalf = TIDStringLiteral("LCALF");
static const TIDString g_idsLFoot = TIDStringLiteral("LFOOT");
static const TIDString g_idsLeg = TIDStringLiteral("LEG");
static const TIDString g_idsRArm = TIDStringLiteral("RARM");
static const TIDString g_idsRUpperArm = TIDStringLiteral("RUPPERARM");
static const TIDString g_idsRForeArm = TIDStringLiteral("RFOREARM");
static const TIDString g_idsRHand = TIDStringLiteral("RHAND");
static const TIDString g_idsLArm = TIDStringLiteral("LARM");
static const TIDString g_idsLUpperArm = TIDStringLiteral("LUPPERARM");
static const TIDString g_idsLForeArm = TIDStringLiteral("LFOREARM");
static const TIDString g_idsLHand = TIDStringLiteral("LHAND");
static const TIDString g_idsArm = TIDStringLiteral("ARM");
unsigned int THitLocations::NameToFlag(const TIDString& name) // FUNCTION: SHH 0x10703b10
{
	if (name == g_idsFront) return 0x100;
	if (name == g_idsBack) return 0x800;
	if (name == g_idsLeft) return 0x200;
	if (name == g_idsRight) return 0x400;
	if (name == g_idsFront180) return 0x80000;
	if (name == g_idsBack180) return 0x800000;
	if (name == g_idsHead) return 0x80;
	if (name == g_idsHigh) return 0x40;
	if (name == g_idsMid) return 0x10;
	if (name == g_idsLow) return 0x20;
	if (name == g_idsAir) return 0x4;
	if (name == g_idsBlock) return 0x2;
	if (name == g_idsRShoulder) return 0x2000;
	if (name == g_idsLShoulder) return 0x4000;
	if (name == g_idsAbdomen) return 0x8000;
	if (name == g_idsChest) return 0x1000;
	if (name == g_idsTorso) return 0xF000;
	if (name == g_idsRLeg) return 0x70000;
	if (name == g_idsRThigh) return 0x10000;
	if (name == g_idsRCalf) return 0x20000;
	if (name == g_idsRFoot) return 0x40000;
	if (name == g_idsLLeg) return 0x700000;
	if (name == g_idsLThigh) return 0x100000;
	if (name == g_idsLCalf) return 0x200000;
	if (name == g_idsLFoot) return 0x400000;
	if (name == g_idsLeg) return 0x770000;
	if (name == g_idsRArm) return 0x7000000;
	if (name == g_idsRUpperArm) return 0x2000000;
	if (name == g_idsRForeArm) return 0x1000000;
	if (name == g_idsRHand) return 0x4000000;
	if (name == g_idsLArm) return 0x70000000;
	if (name == g_idsLUpperArm) return 0x20000000;
	if (name == g_idsLForeArm) return 0x10000000;
	if (name == g_idsLHand) return 0x40000000;
	if (name == g_idsArm) return 0x77000000;
	return 0;
}









































// FUNCTION: SHH 0x107041d0 ??0?$THashString@I$0EN@@@QAE@_NH@Z
// FUNCTION: SHH 0x10704330 ?Find@?$THashString@I$0EN@@@QBE_NAAIPBD@Z

// FUNCTION: SHH 0x107043f0 ?Insert@?$THashString@I$0EN@@@QAEXPBDI@Z
// FUNCTION: SHH 0x107048d0 ?PreAllocate@?$THashAllocator@I@@QAEXH@Z


// FUNCTION: SHH 0x107045b0 ??_G?$THashString@I$0EN@@@UAEPAXI@Z
// FUNCTION: SHH 0x107045f0 ??1?$THashString@I$0EN@@@UAE@XZ
// FUNCTION: SHH 0x107046b0 ?HashKey@?$THashString@I$0EN@@@QBEIPBD@Z
// FUNCTION: SHH 0x10704780 ?Clear@?$THashString@I$0EN@@@QAEXXZ




