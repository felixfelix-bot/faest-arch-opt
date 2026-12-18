/*
The Keccak-p permutations, designed by Guido Bertoni, Joan Daemen, Michaël Peeters and Gilles Van Assche.

To the extent possible under law, the implementer has waived all copyright
and related or neighboring rights to the source code in this file.
http://creativecommons.org/publicdomain/zero/1.0/

---

Keccak-p[1600]x4 as two Keccak-p[1600]x2 instances, analogous to fallback-on1 (which uses four
Keccak-p[1600] instances). Any x2 backend can be used. On AArch64 with the SHA3 instructions, two
x2 permutations are faster than the scalar/NEON hybrid x4 core in KeccakP-1600-times4/ARMv8A.

Please refer to PlSnP-documentation.h for more details.
*/

#ifndef _KeccakP_1600_times4_SnP_h_
#define _KeccakP_1600_times4_SnP_h_

#include "KeccakP-1600-times2-SnP.h"
#include "PlSnP-common.h"

typedef struct {
    KeccakP1600times2_states states[2];
} KeccakP1600times4_states;

#define KeccakP1600times4_GetImplementation()       "fallback on times-2 implementation"
#define KeccakP1600times4_GetFeatures()             PlSnP_Feature_Main

void KeccakP1600times4_StaticInitialize(void);
void KeccakP1600times4_InitializeAll(KeccakP1600times4_states *states);
void KeccakP1600times4_AddByte(KeccakP1600times4_states *states, unsigned int instanceIndex, unsigned char data, unsigned int offset);
void KeccakP1600times4_AddBytes(KeccakP1600times4_states *states, unsigned int instanceIndex, const unsigned char *data, unsigned int offset, unsigned int length);
void KeccakP1600times4_AddLanesAll(KeccakP1600times4_states *states, const unsigned char *data, unsigned int laneCount, unsigned int laneOffset);
void KeccakP1600times4_OverwriteBytes(KeccakP1600times4_states *states, unsigned int instanceIndex, const unsigned char *data, unsigned int offset, unsigned int length);
void KeccakP1600times4_OverwriteLanesAll(KeccakP1600times4_states *states, const unsigned char *data, unsigned int laneCount, unsigned int laneOffset);
void KeccakP1600times4_OverwriteWithZeroes(KeccakP1600times4_states *states, unsigned int instanceIndex, unsigned int byteCount);
void KeccakP1600times4_PermuteAll_4rounds(KeccakP1600times4_states *states);
void KeccakP1600times4_PermuteAll_6rounds(KeccakP1600times4_states *states);
void KeccakP1600times4_PermuteAll_12rounds(KeccakP1600times4_states *states);
void KeccakP1600times4_PermuteAll_24rounds(KeccakP1600times4_states *states);
void KeccakP1600times4_ExtractBytes(const KeccakP1600times4_states *states, unsigned int instanceIndex, unsigned char *data, unsigned int offset, unsigned int length);
void KeccakP1600times4_ExtractLanesAll(const KeccakP1600times4_states *states, unsigned char *data, unsigned int laneCount, unsigned int laneOffset);
void KeccakP1600times4_ExtractAndAddBytes(const KeccakP1600times4_states *states, unsigned int instanceIndex,  const unsigned char *input, unsigned char *output, unsigned int offset, unsigned int length);
void KeccakP1600times4_ExtractAndAddLanesAll(const KeccakP1600times4_states *states, const unsigned char *input, unsigned char *output, unsigned int laneCount, unsigned int laneOffset);

#define KeccakF1600times4_FastLoop_Absorb(...)              0
#define KeccakP1600times4_12rounds_FastLoop_Absorb(...)     0
#define KeccakP1600times4_KravatteCompress(...)             0
#define KeccakP1600times4_KravatteExpand(...)               0
#define KeccakP1600times4_KT128ProcessLeaves(...)
#define KeccakP1600times4_KT256ProcessLeaves(...)

#endif
