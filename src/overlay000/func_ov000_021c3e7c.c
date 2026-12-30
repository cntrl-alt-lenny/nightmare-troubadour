typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    char pad0[0x18];
    u32 unk18_0 : 19;
    u32 unk18_19 : 8;
    u32 unk18_27 : 5;
    char pad1c[1];
    u8 unk1d;
    char pad1e[0xe];
    u8 unk2c;
    int unk30;
    u32 unk34_0 : 8;
    u32 unk34_8 : 5;
    u32 unk34_13 : 5;
    u32 unk34_18 : 4;
    u32 unk34_22 : 10;
    int unk38;
} Ov000State;

typedef struct {
    char pad0[0xb64];
    int unkB64;
    int unkB68;
} SharedState;

extern Ov000State data_ov000_0225d1d4;
extern SharedState gSharedState;

extern void func_ov000_021c3f34(int arg0);
extern void func_ov000_021bee20(int *variant, int *picture, int *partOfDay, int *effect);

void func_ov000_021c3e7c(int arg0) {
    int variant;
    int picture;
    int partOfDay;
    int effect;

    func_ov000_021c3f34(arg0);
    data_ov000_0225d1d4.unk30 = 0;
    data_ov000_0225d1d4.unk2c = 0;
    data_ov000_0225d1d4.unk18_19 = 0;
    data_ov000_0225d1d4.unk1d = 0x10;
    func_ov000_021bee20(&variant, &picture, &partOfDay, &effect);
    data_ov000_0225d1d4.unk34_0 = variant;
    data_ov000_0225d1d4.unk34_8 = picture;
    data_ov000_0225d1d4.unk34_13 = partOfDay;
    data_ov000_0225d1d4.unk34_18 = effect;
    data_ov000_0225d1d4.unk38 = gSharedState.unkB64;
}
