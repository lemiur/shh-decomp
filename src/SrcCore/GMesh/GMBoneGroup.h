#ifndef GMBONEGROUP_H
#define GMBONEGROUP_H

#include "../../Slayer/Standard/StdIDString.hpp"
#include "../../Slayer/Standard/StdDynArray.h"
#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"

struct TXMLPropertyFormatter;

enum TCBoneGroup {
	CBG_DUMMY = 0,
	CBG_UPPERBODY = 1,
	CBG_LOWERBODY = 2,
	CBG_LEFTARM = 3,
	CBG_RIGHTARM = 4,
	CBG_LEFTHAND = 5,
	CBG_RIGHTHAND = 6,
	CBG_FULLBODY = 7,
	CBG_FULLBODY_FACE = 8,
	CBG_UPPERBODY_FACE = 9,
	CBG_EYEBALLS = 10,
	CBG_EYEBROWS = 11,
	CBG_EYES = 12,
	CBG_MOUTH = 13,
	CBG_HEAD = 14,
	CBG_EYEBALLS_BLENDSHAPES = 15,
	CBG_EYEBROWS_BLENDSHAPES = 16,
	CBG_EYES_BLENDSHAPES = 17,
	CBG_MOUTH_BLENDSHAPES = 18,
	CBG_BOTHARMS = 19,
	CBG_ENTIREBODY = 20,
	CBG_UPPERBODY_REACTIONS = 21,
	CBG_AUX1 = 22,
	CBG_AUX2 = 23,
	CBG_AUX3 = 24,
	CBG_AUX4 = 25,
	CBG_AUX5 = 26,
	CBG_AUX6 = 27,
	CBG_AUX7 = 28,
	CBG_AUX8 = 29,
	CBG_AUX9 = 30,
	CBG_AUX10 = 31,
	CBG_PSD_DRIVERS = 32,
	CBG_MAX = 33,
}; // sizeof 0x4

namespace TBoneNameSerializer {

struct TBoneRef {
	TBoneRef() {}
	TBoneRef(const char* name) : m_name(name) {}
	void GetBone(void* skelInst, TCBoneAnimTarget& target) const; // gmbonegroup.cpp:59
	void XML_Serialize(TXMLPropertyFormatter& formatter); // gmbonegroup.cpp:54
	const TIDString& GetName() const { return m_name; }
private:
	TIDString m_name; /* +0x000 */
}; // sizeof 0xC

struct TBoneGroup {
	TBoneGroup() : m_rootRel(true) {}
	void GetBones(void* skelInst, TCBoneAnimTarget& target) const; // gmbonegroup.cpp:93
	void LinkRefGroups(const TArray<TBoneNameSerializer::TBoneGroup>& groups); // gmbonegroup.cpp:80
	void XML_Serialize(TXMLPropertyFormatter& formatter); // gmbonegroup.cpp:64
	const TIDString& GetName() const { return m_name; }
	bool m_rootRel; /* +0x000 */
	TIDString m_name; /* +0x004 */
	TArray<TBoneNameSerializer::TBoneRef> m_boneNames; /* +0x010 */
	TArray<TBoneNameSerializer::TBoneRef> m_boneGroupRefs; /* +0x030 */
	TArray<TBoneNameSerializer::TBoneGroup const *> m_groupRefs; /* +0x050 */
}; // sizeof 0x70

struct TBoneGroupList {
	void XML_Serialize(TXMLPropertyFormatter& formatter); // gmbonegroup.cpp:104
	void LinkRefGroups(); // gmbonegroup.cpp:111
	void GetBones(void* skelInst, TCBoneGroup group, TCBoneAnimTarget& target) const; // gmbonegroup.cpp:131
	TArray<TBoneNameSerializer::TBoneGroup> m_groups; /* +0x000 */
	TBoneNameSerializer::TBoneGroup* m_refList[CBG_MAX]; /* +0x020 */
}; // sizeof 0xA4

} // namespace TBoneNameSerializer

struct TGMBoneGroupFactory {
	static bool GetBoneGroup(const char* boneGroupTextFile, void* skelInst, TCBoneAnimTarget& group); // gmbonegroup.cpp:152
	static void GetBoneGroup(void* skelInst, TCBoneGroup group, TCBoneAnimTarget& out); // gmbonegroup.cpp:198
private:
	static void InitializeTree(); // gmbonegroup.cpp:137
	static TBoneNameSerializer::TBoneGroupList* m_pBoneGroupList;
	struct TBoneGroupsEntry {
		TBoneGroupsEntry(void* handle, const TArray<TCBoneAnimTarget>* groups) : m_templateHandle(handle), m_pBoneGroups(groups) {}
		void* m_templateHandle; /* +0x000 */
		const TArray<TCBoneAnimTarget>* m_pBoneGroups; /* +0x004 */
	}; // sizeof 0x8
	static TArray<TGMBoneGroupFactory::TBoneGroupsEntry> m_boneGroups;
}; // sizeof 0x1

#endif
