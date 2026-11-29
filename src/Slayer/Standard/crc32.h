#ifndef CRC32_H
#define CRC32_H

#ifdef __cplusplus
extern "C" {
#endif

extern const unsigned __int64 crc64_table[256];

unsigned int strcrc32(const char* s);
unsigned int stricrc32(const char* s);
unsigned int memcrc32(const void* p, unsigned int l);
unsigned int memicrc32(const void* p, unsigned int l);
unsigned __int64 strcrc64(const char* s);
unsigned __int64 stricrc64(const char* s);
unsigned __int64 memcrc64(const void* p, unsigned int l);
unsigned __int64 memicrc64(const void* p, unsigned int l);

#ifdef __cplusplus
}
#endif

#endif
