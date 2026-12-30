/* Fixed-point matrices use 0x1000 for 1.0 and store elements row by row. */
#ifndef NITRO_FX_MTX_H_
#define NITRO_FX_MTX_H_

#include <nitro/types.h>
#include <nitro/matrix_types.h>

/* 0x30 bytes: a 3x3 matrix and a row with the translation. Evidence: MTX_Identity43_ writes twelve
 * words, MTX_ScaleApply43 scales the first nine and copies the last three. */
typedef struct MtxFx43 {
    fx32 m[12];
} MtxFx43;

#endif
