// StdAudioDecoderOGGPool.h -- the audio pool the Ogg decoder allocates from (stdaudiodecoderoggpool.cpp).
// guess: the header's name; the PDB records the functions in stdaudiodecoderoggpool.cpp, and the PC map gives them
// C linkage (undecorated _StdAudioPoolMalloc), so they are declared extern "C" here.
#ifndef STDAUDIODECODEROGGPOOL_H
#define STDAUDIODECODEROGGPOOL_H

#ifdef __cplusplus
extern "C" {
#endif

void* StdAudioPoolMalloc(unsigned int size);
void* StdAudioPoolCalloc(unsigned int numel, unsigned int elsize);
void* StdAudioPoolRealloc(void* ptr, unsigned int size);
void StdAudioPoolFree(void* ptr);

#ifdef __cplusplus
}
#endif

#endif
