typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int unk0;
} UnkData;

typedef struct {
    UnkData *unk0;
    u32 unk4_0 : 1;
    u32 unk4_1 : 2;
    u32 unk4_3 : 1;
    int unk8;
} Unk;

typedef struct {
    int unk0[4];
} Indices;

typedef struct {
    u8 pad0[0xb70];
    Unk *unkB70[4];
} Ov015Work;

extern const Indices data_ov015_02269d10;
extern Ov015Work data_ov015_0226a4a8;
extern void func_ov000_021b8c74(Unk *obj, int value);
extern void func_ov000_021b8c80(Unk *obj, u32 value);
extern void func_ov000_021b8c98(Unk *obj, unsigned int value);
extern void func_ov000_021b8cec(Unk *obj);

int func_ov015_0226509c(int frame, int arg1, int arg2) {
    Indices indices = data_ov015_02269d10;
    int i;

    for (i = 0; i < 4; i++) {
        Unk *obj = data_ov015_0226a4a8.unkB70[indices.unk0[i]];

        if (frame != -1) {
            func_ov000_021b8c74(obj, frame << 12);
        }
        if (arg1 != -1) {
            func_ov000_021b8c80(obj, arg1);
        }
        if (arg2 != -1) {
            func_ov000_021b8c98(obj, arg2);
        }
        func_ov000_021b8cec(obj);
    }
    return 1;
}
