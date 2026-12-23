/* crc32.c -- table-driven CRCs for strings and memory blocks. */
#include "crc32.h"

#define ASCII_CASE_BIT 0x20

/* Reflected CRC-32 polynomial 0xedb88320. */
static unsigned int crc32_table[256] = {
	0x00000000U, 0x77073096U, 0xee0e612cU, 0x990951baU, 0x076dc419U, 0x706af48fU, 0xe963a535U, 0x9e6495a3U,
	0x0edb8832U, 0x79dcb8a4U, 0xe0d5e91eU, 0x97d2d988U, 0x09b64c2bU, 0x7eb17cbdU, 0xe7b82d07U, 0x90bf1d91U,
	0x1db71064U, 0x6ab020f2U, 0xf3b97148U, 0x84be41deU, 0x1adad47dU, 0x6ddde4ebU, 0xf4d4b551U, 0x83d385c7U,
	0x136c9856U, 0x646ba8c0U, 0xfd62f97aU, 0x8a65c9ecU, 0x14015c4fU, 0x63066cd9U, 0xfa0f3d63U, 0x8d080df5U,
	0x3b6e20c8U, 0x4c69105eU, 0xd56041e4U, 0xa2677172U, 0x3c03e4d1U, 0x4b04d447U, 0xd20d85fdU, 0xa50ab56bU,
	0x35b5a8faU, 0x42b2986cU, 0xdbbbc9d6U, 0xacbcf940U, 0x32d86ce3U, 0x45df5c75U, 0xdcd60dcfU, 0xabd13d59U,
	0x26d930acU, 0x51de003aU, 0xc8d75180U, 0xbfd06116U, 0x21b4f4b5U, 0x56b3c423U, 0xcfba9599U, 0xb8bda50fU,
	0x2802b89eU, 0x5f058808U, 0xc60cd9b2U, 0xb10be924U, 0x2f6f7c87U, 0x58684c11U, 0xc1611dabU, 0xb6662d3dU,
	0x76dc4190U, 0x01db7106U, 0x98d220bcU, 0xefd5102aU, 0x71b18589U, 0x06b6b51fU, 0x9fbfe4a5U, 0xe8b8d433U,
	0x7807c9a2U, 0x0f00f934U, 0x9609a88eU, 0xe10e9818U, 0x7f6a0dbbU, 0x086d3d2dU, 0x91646c97U, 0xe6635c01U,
	0x6b6b51f4U, 0x1c6c6162U, 0x856530d8U, 0xf262004eU, 0x6c0695edU, 0x1b01a57bU, 0x8208f4c1U, 0xf50fc457U,
	0x65b0d9c6U, 0x12b7e950U, 0x8bbeb8eaU, 0xfcb9887cU, 0x62dd1ddfU, 0x15da2d49U, 0x8cd37cf3U, 0xfbd44c65U,
	0x4db26158U, 0x3ab551ceU, 0xa3bc0074U, 0xd4bb30e2U, 0x4adfa541U, 0x3dd895d7U, 0xa4d1c46dU, 0xd3d6f4fbU,
	0x4369e96aU, 0x346ed9fcU, 0xad678846U, 0xda60b8d0U, 0x44042d73U, 0x33031de5U, 0xaa0a4c5fU, 0xdd0d7cc9U,
	0x5005713cU, 0x270241aaU, 0xbe0b1010U, 0xc90c2086U, 0x5768b525U, 0x206f85b3U, 0xb966d409U, 0xce61e49fU,
	0x5edef90eU, 0x29d9c998U, 0xb0d09822U, 0xc7d7a8b4U, 0x59b33d17U, 0x2eb40d81U, 0xb7bd5c3bU, 0xc0ba6cadU,
	0xedb88320U, 0x9abfb3b6U, 0x03b6e20cU, 0x74b1d29aU, 0xead54739U, 0x9dd277afU, 0x04db2615U, 0x73dc1683U,
	0xe3630b12U, 0x94643b84U, 0x0d6d6a3eU, 0x7a6a5aa8U, 0xe40ecf0bU, 0x9309ff9dU, 0x0a00ae27U, 0x7d079eb1U,
	0xf00f9344U, 0x8708a3d2U, 0x1e01f268U, 0x6906c2feU, 0xf762575dU, 0x806567cbU, 0x196c3671U, 0x6e6b06e7U,
	0xfed41b76U, 0x89d32be0U, 0x10da7a5aU, 0x67dd4accU, 0xf9b9df6fU, 0x8ebeeff9U, 0x17b7be43U, 0x60b08ed5U,
	0xd6d6a3e8U, 0xa1d1937eU, 0x38d8c2c4U, 0x4fdff252U, 0xd1bb67f1U, 0xa6bc5767U, 0x3fb506ddU, 0x48b2364bU,
	0xd80d2bdaU, 0xaf0a1b4cU, 0x36034af6U, 0x41047a60U, 0xdf60efc3U, 0xa867df55U, 0x316e8eefU, 0x4669be79U,
	0xcb61b38cU, 0xbc66831aU, 0x256fd2a0U, 0x5268e236U, 0xcc0c7795U, 0xbb0b4703U, 0x220216b9U, 0x5505262fU,
	0xc5ba3bbeU, 0xb2bd0b28U, 0x2bb45a92U, 0x5cb36a04U, 0xc2d7ffa7U, 0xb5d0cf31U, 0x2cd99e8bU, 0x5bdeae1dU,
	0x9b64c2b0U, 0xec63f226U, 0x756aa39cU, 0x026d930aU, 0x9c0906a9U, 0xeb0e363fU, 0x72076785U, 0x05005713U,
	0x95bf4a82U, 0xe2b87a14U, 0x7bb12baeU, 0x0cb61b38U, 0x92d28e9bU, 0xe5d5be0dU, 0x7cdcefb7U, 0x0bdbdf21U,
	0x86d3d2d4U, 0xf1d4e242U, 0x68ddb3f8U, 0x1fda836eU, 0x81be16cdU, 0xf6b9265bU, 0x6fb077e1U, 0x18b74777U,
	0x88085ae6U, 0xff0f6a70U, 0x66063bcaU, 0x11010b5cU, 0x8f659effU, 0xf862ae69U, 0x616bffd3U, 0x166ccf45U,
	0xa00ae278U, 0xd70dd2eeU, 0x4e048354U, 0x3903b3c2U, 0xa7672661U, 0xd06016f7U, 0x4969474dU, 0x3e6e77dbU,
	0xaed16a4aU, 0xd9d65adcU, 0x40df0b66U, 0x37d83bf0U, 0xa9bcae53U, 0xdebb9ec5U, 0x47b2cf7fU, 0x30b5ffe9U,
	0xbdbdf21cU, 0xcabac28aU, 0x53b39330U, 0x24b4a3a6U, 0xbad03605U, 0xcdd70693U, 0x54de5729U, 0x23d967bfU,
	0xb3667a2eU, 0xc4614ab8U, 0x5d681b02U, 0x2a6f2b94U, 0xb40bbe37U, 0xc30c8ea1U, 0x5a05df1bU, 0x2d02ef8dU,
};
unsigned int strcrc32(const char* s) // FUNCTION: SHH 0x10cb4cd0
{
	unsigned int crc = 0;
	while (*s) { crc = crc32_table[(*s ^ crc) & 0xff] ^ (crc >> 8); ++s; }
	return crc;
}
// Like strcrc32(), but ignores case. It clears one bit, so a few other characters also count as equal.
unsigned int stricrc32(const char* s) // FUNCTION: SHH 0x10cb4d20
{
	unsigned int crc = 0;
	while (*s) { crc = crc32_table[((*s & ~ASCII_CASE_BIT) ^ crc) & 0xff] ^ (crc >> 8); ++s; }
	return crc;
}
// Returns a CRC-32 of a block of memory. It starts at 0 and isn't inverted, unlike the usual CRC-32.
unsigned int memcrc32(const void* p, unsigned int l) // FUNCTION: SHH 0x10cb4d70
{
	const unsigned char* b = p;
	unsigned int crc32 = 0;
	while (l--) { crc32 = crc32_table[(*b ^ crc32) & 0xff] ^ (crc32 >> 8); ++b; }
	return crc32;
}
// Like memcrc32(), but ignores the case of letters by clearing bit 5 of every byte.
unsigned int memicrc32(const void* p, unsigned int l) // FUNCTION: SHH 0x10cb4dd0
{
	const unsigned char* b = p;
	unsigned int crc32 = 0;
	while (l--) { crc32 = crc32_table[((*b & ~ASCII_CASE_BIT) ^ crc32) & 0xff] ^ (crc32 >> 8); ++b; }
	return crc32;
}

/* CRC-64 polynomial 0x42f0e1eba9ea3693. */
// GLOBAL: SHH 0x116fd088
const unsigned __int64 crc64_table[256] =
{
	0x0000000000000000ui64, 0x42f0e1eba9ea3693ui64,
	0x85e1c3d753d46d26ui64, 0xc711223cfa3e5bb5ui64,
	0x493366450e42ecdfui64, 0x0bc387aea7a8da4cui64,
	0xccd2a5925d9681f9ui64, 0x8e224479f47cb76aui64,
	0x9266cc8a1c85d9beui64, 0xd0962d61b56fef2dui64,
	0x17870f5d4f51b498ui64, 0x5577eeb6e6bb820bui64,
	0xdb55aacf12c73561ui64, 0x99a54b24bb2d03f2ui64,
	0x5eb4691841135847ui64, 0x1c4488f3e8f96ed4ui64,
	0x663d78ff90e185efui64, 0x24cd9914390bb37cui64,
	0xe3dcbb28c335e8c9ui64, 0xa12c5ac36adfde5aui64,
	0x2f0e1eba9ea36930ui64, 0x6dfeff5137495fa3ui64,
	0xaaefdd6dcd770416ui64, 0xe81f3c86649d3285ui64,
	0xf45bb4758c645c51ui64, 0xb6ab559e258e6ac2ui64,
	0x71ba77a2dfb03177ui64, 0x334a9649765a07e4ui64,
	0xbd68d2308226b08eui64, 0xff9833db2bcc861dui64,
	0x388911e7d1f2dda8ui64, 0x7a79f00c7818eb3bui64,
	0xcc7af1ff21c30bdeui64, 0x8e8a101488293d4dui64,
	0x499b3228721766f8ui64, 0x0b6bd3c3dbfd506bui64,
	0x854997ba2f81e701ui64, 0xc7b97651866bd192ui64,
	0x00a8546d7c558a27ui64, 0x4258b586d5bfbcb4ui64,
	0x5e1c3d753d46d260ui64, 0x1cecdc9e94ace4f3ui64,
	0xdbfdfea26e92bf46ui64, 0x990d1f49c77889d5ui64,
	0x172f5b3033043ebfui64, 0x55dfbadb9aee082cui64,
	0x92ce98e760d05399ui64, 0xd03e790cc93a650aui64,
	0xaa478900b1228e31ui64, 0xe8b768eb18c8b8a2ui64,
	0x2fa64ad7e2f6e317ui64, 0x6d56ab3c4b1cd584ui64,
	0xe374ef45bf6062eeui64, 0xa1840eae168a547dui64,
	0x66952c92ecb40fc8ui64, 0x2465cd79455e395bui64,
	0x3821458aada7578fui64, 0x7ad1a461044d611cui64,
	0xbdc0865dfe733aa9ui64, 0xff3067b657990c3aui64,
	0x711223cfa3e5bb50ui64, 0x33e2c2240a0f8dc3ui64,
	0xf4f3e018f031d676ui64, 0xb60301f359dbe0e5ui64,
	0xda050215ea6c212fui64, 0x98f5e3fe438617bcui64,
	0x5fe4c1c2b9b84c09ui64, 0x1d14202910527a9aui64,
	0x93366450e42ecdf0ui64, 0xd1c685bb4dc4fb63ui64,
	0x16d7a787b7faa0d6ui64, 0x5427466c1e109645ui64,
	0x4863ce9ff6e9f891ui64, 0x0a932f745f03ce02ui64,
	0xcd820d48a53d95b7ui64, 0x8f72eca30cd7a324ui64,
	0x0150a8daf8ab144eui64, 0x43a04931514122ddui64,
	0x84b16b0dab7f7968ui64, 0xc6418ae602954ffbui64,
	0xbc387aea7a8da4c0ui64, 0xfec89b01d3679253ui64,
	0x39d9b93d2959c9e6ui64, 0x7b2958d680b3ff75ui64,
	0xf50b1caf74cf481fui64, 0xb7fbfd44dd257e8cui64,
	0x70eadf78271b2539ui64, 0x321a3e938ef113aaui64,
	0x2e5eb66066087d7eui64, 0x6cae578bcfe24bedui64,
	0xabbf75b735dc1058ui64, 0xe94f945c9c3626cbui64,
	0x676dd025684a91a1ui64, 0x259d31cec1a0a732ui64,
	0xe28c13f23b9efc87ui64, 0xa07cf2199274ca14ui64,
	0x167ff3eacbaf2af1ui64, 0x548f120162451c62ui64,
	0x939e303d987b47d7ui64, 0xd16ed1d631917144ui64,
	0x5f4c95afc5edc62eui64, 0x1dbc74446c07f0bdui64,
	0xdaad56789639ab08ui64, 0x985db7933fd39d9bui64,
	0x84193f60d72af34fui64, 0xc6e9de8b7ec0c5dcui64,
	0x01f8fcb784fe9e69ui64, 0x43081d5c2d14a8faui64,
	0xcd2a5925d9681f90ui64, 0x8fdab8ce70822903ui64,
	0x48cb9af28abc72b6ui64, 0x0a3b7b1923564425ui64,
	0x70428b155b4eaf1eui64, 0x32b26afef2a4998dui64,
	0xf5a348c2089ac238ui64, 0xb753a929a170f4abui64,
	0x3971ed50550c43c1ui64, 0x7b810cbbfce67552ui64,
	0xbc902e8706d82ee7ui64, 0xfe60cf6caf321874ui64,
	0xe224479f47cb76a0ui64, 0xa0d4a674ee214033ui64,
	0x67c58448141f1b86ui64, 0x253565a3bdf52d15ui64,
	0xab1721da49899a7fui64, 0xe9e7c031e063acecui64,
	0x2ef6e20d1a5df759ui64, 0x6c0603e6b3b7c1caui64,
	0xf6fae5c07d3274cdui64, 0xb40a042bd4d8425eui64,
	0x731b26172ee619ebui64, 0x31ebc7fc870c2f78ui64,
	0xbfc9838573709812ui64, 0xfd39626eda9aae81ui64,
	0x3a28405220a4f534ui64, 0x78d8a1b9894ec3a7ui64,
	0x649c294a61b7ad73ui64, 0x266cc8a1c85d9be0ui64,
	0xe17dea9d3263c055ui64, 0xa38d0b769b89f6c6ui64,
	0x2daf4f0f6ff541acui64, 0x6f5faee4c61f773fui64,
	0xa84e8cd83c212c8aui64, 0xeabe6d3395cb1a19ui64,
	0x90c79d3fedd3f122ui64, 0xd2377cd44439c7b1ui64,
	0x15265ee8be079c04ui64, 0x57d6bf0317edaa97ui64,
	0xd9f4fb7ae3911dfdui64, 0x9b041a914a7b2b6eui64,
	0x5c1538adb04570dbui64, 0x1ee5d94619af4648ui64,
	0x02a151b5f156289cui64, 0x4051b05e58bc1e0fui64,
	0x87409262a28245baui64, 0xc5b073890b687329ui64,
	0x4b9237f0ff14c443ui64, 0x0962d61b56fef2d0ui64,
	0xce73f427acc0a965ui64, 0x8c8315cc052a9ff6ui64,
	0x3a80143f5cf17f13ui64, 0x7870f5d4f51b4980ui64,
	0xbf61d7e80f251235ui64, 0xfd913603a6cf24a6ui64,
	0x73b3727a52b393ccui64, 0x31439391fb59a55fui64,
	0xf652b1ad0167feeaui64, 0xb4a25046a88dc879ui64,
	0xa8e6d8b54074a6adui64, 0xea16395ee99e903eui64,
	0x2d071b6213a0cb8bui64, 0x6ff7fa89ba4afd18ui64,
	0xe1d5bef04e364a72ui64, 0xa3255f1be7dc7ce1ui64,
	0x64347d271de22754ui64, 0x26c49cccb40811c7ui64,
	0x5cbd6cc0cc10fafcui64, 0x1e4d8d2b65facc6fui64,
	0xd95caf179fc497daui64, 0x9bac4efc362ea149ui64,
	0x158e0a85c2521623ui64, 0x577eeb6e6bb820b0ui64,
	0x906fc95291867b05ui64, 0xd29f28b9386c4d96ui64,
	0xcedba04ad0952342ui64, 0x8c2b41a1797f15d1ui64,
	0x4b3a639d83414e64ui64, 0x09ca82762aab78f7ui64,
	0x87e8c60fded7cf9dui64, 0xc51827e4773df90eui64,
	0x020905d88d03a2bbui64, 0x40f9e43324e99428ui64,
	0x2cffe7d5975e55e2ui64, 0x6e0f063e3eb46371ui64,
	0xa91e2402c48a38c4ui64, 0xebeec5e96d600e57ui64,
	0x65cc8190991cb93dui64, 0x273c607b30f68faeui64,
	0xe02d4247cac8d41bui64, 0xa2dda3ac6322e288ui64,
	0xbe992b5f8bdb8c5cui64, 0xfc69cab42231bacfui64,
	0x3b78e888d80fe17aui64, 0x7988096371e5d7e9ui64,
	0xf7aa4d1a85996083ui64, 0xb55aacf12c735610ui64,
	0x724b8ecdd64d0da5ui64, 0x30bb6f267fa73b36ui64,
	0x4ac29f2a07bfd00dui64, 0x08327ec1ae55e69eui64,
	0xcf235cfd546bbd2bui64, 0x8dd3bd16fd818bb8ui64,
	0x03f1f96f09fd3cd2ui64, 0x41011884a0170a41ui64,
	0x86103ab85a2951f4ui64, 0xc4e0db53f3c36767ui64,
	0xd8a453a01b3a09b3ui64, 0x9a54b24bb2d03f20ui64,
	0x5d45907748ee6495ui64, 0x1fb5719ce1045206ui64,
	0x919735e51578e56cui64, 0xd367d40ebc92d3ffui64,
	0x1476f63246ac884aui64, 0x568617d9ef46bed9ui64,
	0xe085162ab69d5e3cui64, 0xa275f7c11f7768afui64,
	0x6564d5fde549331aui64, 0x279434164ca30589ui64,
	0xa9b6706fb8dfb2e3ui64, 0xeb46918411358470ui64,
	0x2c57b3b8eb0bdfc5ui64, 0x6ea7525342e1e956ui64,
	0x72e3daa0aa188782ui64, 0x30133b4b03f2b111ui64,
	0xf7021977f9cceaa4ui64, 0xb5f2f89c5026dc37ui64,
	0x3bd0bce5a45a6b5dui64, 0x79205d0e0db05dceui64,
	0xbe317f32f78e067bui64, 0xfcc19ed95e6430e8ui64,
	0x86b86ed5267cdbd3ui64, 0xc4488f3e8f96ed40ui64,
	0x0359ad0275a8b6f5ui64, 0x41a94ce9dc428066ui64,
	0xcf8b0890283e370cui64, 0x8d7be97b81d4019fui64,
	0x4a6acb477bea5a2aui64, 0x089a2aacd2006cb9ui64,
	0x14dea25f3af9026dui64, 0x562e43b4931334feui64,
	0x913f6188692d6f4bui64, 0xd3cf8063c0c759d8ui64,
	0x5dedc41a34bbeeb2ui64, 0x1f1d25f19d51d821ui64,
	0xd80c07cd676f8394ui64, 0x9afce626ce85b507ui64,
};

























// Returns a 64-bit CRC of a string, starting at 0. The terminating zero is not included.
unsigned __int64 strcrc64(const char* s) // FUNCTION: SHH 0x10cb4e30
{
	unsigned __int64 crc = 0;
	while (*s) { crc = crc64_table[((unsigned int)(crc >> 56) ^ *s) & 0xff] ^ (crc << 8); ++s; }
	return crc;
}

// Like strcrc64(), but ignores the case of letters by clearing bit 5 of every character.
unsigned __int64 stricrc64(const char* s) // FUNCTION: SHH 0x10cb4eb0
{
	unsigned __int64 crc = 0;
	while (*s) { crc = crc64_table[((unsigned int)(crc >> 56) ^ (*s & ~ASCII_CASE_BIT)) & 0xff] ^ (crc << 8); ++s; }
	return crc;
}
// Returns a 64-bit CRC of a block of memory, starting at 0.
unsigned __int64 memcrc64(const void* p, unsigned int l) // FUNCTION: SHH 0x10cb4f30
{
	const unsigned char* s = p;
	unsigned __int64 crc = 0;
	while (l--) { crc = crc64_table[((unsigned int)(crc >> 56) ^ *s) & 0xff] ^ (crc << 8); ++s; }
	return crc;
}
// Like memcrc64(), but ignores the case of letters by clearing bit 5 of every byte.
unsigned __int64 memicrc64(const void* p, unsigned int l) // FUNCTION: SHH 0x10cb4fb0
{
	const unsigned char* s = p;
	unsigned __int64 crc = 0;
	while (l--) { crc = crc64_table[((unsigned int)(crc >> 56) ^ (*s & ~ASCII_CASE_BIT)) & 0xff] ^ (crc << 8); ++s; }
	return crc;
}
