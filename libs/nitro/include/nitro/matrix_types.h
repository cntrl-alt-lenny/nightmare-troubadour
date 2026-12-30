#ifndef NITRO_MATRIX_TYPES_H_
#define NITRO_MATRIX_TYPES_H_

/* 0x10 bytes. Evidence: G2x_SetBGyAffine_ reads four words. */
struct Mtx22 {
    int m[4];
};

/* 0x24 bytes. Evidence: MTX_Identity33_ writes nine words, MTX_ScaleApply33 scales the rows. */
typedef struct MtxFx33 {
    signed long m[9];
} MtxFx33;

void G2x_SetBGyAffine_(volatile unsigned int *reg, const struct Mtx22 *mtx,
    int centerX, int centerY, int scrollX, int scrollY);

#endif
