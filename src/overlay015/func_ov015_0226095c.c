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
    u8 unk0[2];
} Indices;

typedef struct {
    u8 pad0[0x494];
    u32 unk494_0 : 5;
    u32 unk494_5 : 27;
    u8 pad498[4];
    u32 unk49C_0 : 8;
    u32 unk49C_8 : 4;
    u32 unk49C_12 : 20;
} Ov015State;

typedef struct {
    u8 pad0[0x149c];
    u32 unk149C_0 : 8;
    u32 unk149C_8 : 4;
    u32 unk149C_12 : 20;
    u8 pad14A0[0x10];
    u32 unk14B0_0 : 20;
    u32 unk14B0_20 : 1;
    u32 unk14B0_21 : 11;
} Ov015Work;

struct SoundEntry;

extern const Indices data_ov015_02269cc0;
extern Ov015State data_ov015_0226b4a8;
extern Unk *data_ov015_0226b018[];
extern Ov015Work data_ov015_0226a4a8;
extern u8 data_ov015_0226a56c[];
extern void func_ov015_02260bd0(int index);
extern Unk *func_ov015_02260ca0(int index);
extern int func_ov015_02260cd0(void);
extern void func_ov000_021b8c98(Unk *obj, unsigned int value);
extern void func_ov000_021b8c44(void *obj, Unk *value);
extern void func_ov000_021b8c34(void *obj, Unk *value);
extern void func_ov000_021b8c74(Unk *obj, int value);
extern void func_ov000_021b8c1c(Unk *obj, u32 value);
extern unsigned int func_ov000_021b8cb0(Unk *obj);
extern int func_ov000_021b8c54(Unk *obj);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

int func_ov015_0226095c(void) {
    Indices indices = data_ov015_02269cc0;
    Unk *obj = data_ov015_0226b018[indices.unk0[data_ov015_0226b4a8.unk494_0]];
    Ov015Work *work = &data_ov015_0226a4a8;
    void *list = data_ov015_0226a56c;
    int phase = data_ov015_0226b4a8.unk49C_8;
    int done = 0;

    switch (phase) {
    case 0:
        break;
    case 1:
        func_ov015_02260bd0(0);
        func_ov000_021b8c98(func_ov015_02260ca0(0), 0);
        func_ov000_021b8c44(list, obj);
        func_ov000_021b8c98(obj, 1);
        func_ov000_021b8c74(obj, 0);
        func_ov000_021b8c1c(obj, 0);
        phase++;
    case 2:
        if (func_ov000_021b8cb0(obj) == 2) {
            func_ov000_021b8c34(list, obj);
            func_ov000_021b8c98(func_ov015_02260ca0(0), 1);
            work->unk14B0_20 = 1;
            Sound_PlayEffect(0x5b, -1, 0, 1);
            phase++;
        }
        break;
    case 3:
        if (!func_ov015_02260cd0()) {
            done = 1;
            phase = 0;
        }
        break;
    case 8:
        func_ov015_02260bd0(1);
        Sound_PlayEffect(0x5b, -1, 0, 1);
        phase++;
    case 9:
        if (!func_ov015_02260cd0()) {
            func_ov000_021b8c44(list, obj);
            func_ov000_021b8c98(obj, 1);
            func_ov000_021b8c74(obj, func_ov000_021b8c54(obj) - 0x1000);
            func_ov000_021b8c1c(obj, 1);
            work->unk14B0_20 = 0;
            phase++;
        }
        break;
    case 10:
        if (func_ov000_021b8cb0(obj) == 2) {
            func_ov000_021b8c34(list, obj);
            done = 1;
            phase = 0;
        }
        break;
    }
    work->unk149C_8 = (u8)phase;
    return done;
}
