#define FX_MUL(a, b) ((int)(((long long)(a) * (b) + 0x800LL) >> 12))

typedef struct {
    char pad0[0x49c];
    int unk49c;
    int unk4a0;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern int FX_Sqrt(int x);

int func_02018cfc(int x, int y) {
    UnkStruct_02019a88 *work = func_02019a88();
    int dy = y - work->unk4a0;
    int dx = x - work->unk49c;

    return FX_Sqrt(FX_MUL(dx, dx) + FX_MUL(dy, dy));
}
