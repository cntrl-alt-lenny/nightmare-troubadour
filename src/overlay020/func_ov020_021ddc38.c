typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u8 pad2[0x16];
} Ov020Effect;

typedef struct {
    Ov020Effect pending[32];
    u8 pad300[0x188];
    u32 pendingCount;
    int unk48C;
    int unk490;
    int unk494;
    int unk498;
    u8 pad49C[0xe0];
    int unk57C;
} UnkState;

typedef struct {
    u8 pad0[0x80];
    u16 unk80;
} Unk_02280674;

extern UnkState data_ov020_02280274;
extern Unk_02280674 data_ov020_02280674;
extern Ov020Effect data_ov020_02280574[];

extern int func_ov020_021dee48(void);
extern int func_ov020_021dddd0(void);
extern int func_ov020_0221fc2c(void);
extern void Ov020_CopyDuelBytes(void *destination, const void *source, int size);

int func_ov020_021ddc38(void) {
    u32 i;
    u32 j;

    if (data_ov020_02280274.unk48C != 0) {
        return func_ov020_021dee48();
    }
    if (data_ov020_02280274.unk498 != 0) {
        return func_ov020_021dddd0();
    }
    if (data_ov020_02280274.pendingCount != 0) {
        data_ov020_02280674.unk80 = 0;
        for (i = 0; i < data_ov020_02280274.pendingCount; i++) {
            Ov020_CopyDuelBytes(&data_ov020_02280574[i], &data_ov020_02280274.pending[i],
                    sizeof(Ov020Effect));
            data_ov020_02280674.unk80++;
            if (data_ov020_02280674.unk80 >= 16) {
                break;
            }
        }
        if (i < data_ov020_02280274.pendingCount) {
            for (j = 0; j < data_ov020_02280274.pendingCount - i; j++) {
                Ov020_CopyDuelBytes(&data_ov020_02280274.pending[j],
                        &data_ov020_02280274.pending[i + j], sizeof(Ov020Effect));
            }
        }
        data_ov020_02280274.pendingCount -= i;
        data_ov020_02280274.unk48C = data_ov020_02280674.unk80 != 0;
        data_ov020_02280274.unk490 = 0;
        data_ov020_02280274.unk494 = 0;
        return 1;
    }
    if (data_ov020_02280274.unk57C != 0) {
        if (func_ov020_0221fc2c() != 0) {
            data_ov020_02280274.unk57C = 0;
        }
        return 1;
    }
    return 0;
}
