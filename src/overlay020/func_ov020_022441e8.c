typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[3];
    u32 unk14;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 unk4;
    u32 unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u32 player : 1;
    u32 slot : 5;
    u32 faceUp : 1;
    u32 position : 2;
    u32 card : 15;
    u32 copy : 8;
    u8 pad4[0x10];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
} Ov020Summon;

typedef struct {
    u32 copy : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 position : 1;
    u32 faceUp : 1;
    u32 unk15 : 1;
    u32 unk16 : 16;
} SummonMessage;

typedef struct {
    u8 pad0[0x80];
    u16 unk80;
} Unk_02280674;

typedef struct {
    u8 pad0[0x9b0];
    int unk9b0;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

typedef struct {
    u8 pad0[0x4c8];
    u32 unk4c8;
} UnkState;

extern Ov020Summon data_ov020_0227f840;
extern Unk_02280674 data_ov020_02280674;
extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern UnkState data_ov020_02280274;
extern u16 data_ov020_0227c788[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021efb00(Ov020Effect *effect, Ov020Effect *other);
extern void func_ov020_02238d8c(int player, int id);
extern void func_ov020_021d5e10(int player, int slot);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern int func_ov020_021ddc38(void);

int func_ov020_022441e8(int event) {
    SummonMessage message;

    message.player = data_ov020_0227f840.player;
    message.slot = data_ov020_0227f840.slot;
    message.copy = func_ov020_021ca8b8(message.player, message.slot)->player +
            func_ov020_021ca8b8(message.player, message.slot)->index * 2;
    message.faceUp = func_ov020_021ca8b8(message.player, message.slot)->unkC;
    message.position = func_ov020_021ca8b8(message.player, message.slot)->unk8;
    message.unk15 = 0;

    switch (data_ov020_0227f840.unk14) {
    case 3:
        if (data_ov020_02280674.unk80 > 1) {
            data_ov020_0227f840.unk14 = 8;
            return 0;
        }
        if (func_ov020_021ca8b8(message.player, message.slot)->id == 0) {
            return 1;
        }
        data_ov020_02282a4c.unk6c = 0;
        data_ov020_02280274.unk4c8 = 0;
        data_ov020_0227f840.unk15 = data_ov020_0228204c.unk9b0;
        data_ov020_0227f840.unk16 = 0;
        data_ov020_0227f840.unk14++;
    case 4:
        for (; data_ov020_0227f840.unk16 < 2u; data_ov020_0227f840.unk16++) {
            int id = data_ov020_0227c788[data_ov020_0227f840.unk16];
            int player = data_ov020_0227f840.unk15;
            int slot;

            for (slot = 5; slot < 10; slot++) {
                if (id == func_ov020_021ca8b8(player, slot)->id) {
                    Ov020Effect effect = {0};

                    effect.id = (u16)id;
                    effect.player = (u16)player;
                    effect.slot = (u16)slot;
                    effect.event = (u16)event;
                    effect.copy = (u16)(func_ov020_021ca8b8(player, effect.slot)->player +
                            func_ov020_021ca8b8(player, effect.slot)->index * 2);
                    effect.unk14 = *(u32 *)&message;
                    if (func_ov020_021efb00(&effect, 0)) {
                        func_ov020_02238d8c(player, id);
                        data_ov020_0227f840.unk17 = slot;
                        data_ov020_0227f840.unk14++;
                        return 0;
                    }
                }
            }
        }
        data_ov020_0227f840.unk15 = 1 - data_ov020_0227f840.unk15;
        data_ov020_0227f840.unk16 = 0;
        if (data_ov020_0227f840.unk15 == data_ov020_0228204c.unk9b0) {
            data_ov020_0227f840.unk14 = 8;
        }
        return 0;
    case 5:
        if (data_ov020_02282a4c.unk6c != 0) {
            data_ov020_0227f840.unk14++;
            return 0;
        }
        data_ov020_0227f840.unk16++;
        data_ov020_0227f840.unk14--;
        return 0;
    case 6: {
        int player = data_ov020_0227f840.unk15;
        int slot = data_ov020_0227f840.unk17;

        func_ov020_021d5e10(player, slot);
        func_ov020_021e04ec((((u32)player << 31) & 0x80000000) | (((u32)event << 25) & 0x7e000000) |
                        (((u32)slot << 16) & 0x1f0000) |
                        (func_ov020_021ca8b8(player, slot)->id & 0xffff),
                (u16)(func_ov020_021ca8b8(player, slot)->player +
                        func_ov020_021ca8b8(player, slot)->index * 2),
                *(u32 *)&message);
        data_ov020_0227f840.unk14++;
        return 0;
    }
    case 7:
        if (func_ov020_021ddc38() == 0) {
            data_ov020_0227f840.unk14 = 8;
        }
        return 0;
    }
    return 1;
}
