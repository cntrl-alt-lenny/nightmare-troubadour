typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 13;
    u16 unk2_14 : 1;
    u16 unk2_15 : 1;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0xf9c];
    u32 unkF9C;
} UnkDuel;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
} Unk_0228204c;

extern UnkDuel data_ov020_0228104c;
extern Unk_0228204c data_ov020_0228204c;
extern u32 func_ov020_021d9218(Ov020Effect *effect, u32 mask, int flag);
extern void func_ov020_021d8a98(int player, int slot, int flag, int id, int opposing);
extern int func_ov020_021ee454(void);
extern int Ov020_CountActiveCards(int id);
extern void Ov020_BeginEventGroup(void);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_IsRitualMonster(int id);
extern int func_ov020_021d7d60(int player, int slot, int kind, int flags, int id);
extern void Ov020_EndEventGroup(void);

u32 Ov020_MoveSlotsByEffect(Ov020Effect *effect, u32 mask, int kind, int flags) {
    int i;
    u32 selected;
    int player;
    int slot;
    int bit;
    int position;
    int side;
    int index;
    u32 saved;
    int flag;

    flag = (flags & 2) != 0;
    saved = data_ov020_0228104c.unkF9C;
    selected = func_ov020_021d9218(effect, mask, flag);
    for (i = 0; i < 2; i++) {
        player = data_ov020_0228204c.unk9B0 ^ i;
        for (slot = 0, bit = player << 4; slot <= 10; bit++, slot++) {
            if (selected & (1 << bit)) {
                func_ov020_021d8a98(player, slot, flag, effect->id, player != effect->player);
            }
        }
    }
    if (data_ov020_0228104c.unkF9C != 0) {
        func_ov020_021ee454();
        if (Ov020_CountActiveCards(0x1332) != 0) {
            flags |= 0x10000;
        }
        Ov020_BeginEventGroup();
        data_ov020_0228104c.unkF9C = saved | selected;
        for (i = 0; i < 2; i++) {
            side = data_ov020_0228204c.unk9B0 ^ i;
            for (index = 0, position = side << 4; index <= 10; position++, index++) {
                if (selected & (1 << position)) {
                    int code;

                    if (Card_IsRitualMonster(func_ov020_021ca8b8(side, index)->unk0) != 0 &&
                            (kind == 11 || kind == 13)) {
                        code = 12;
                    } else {
                        code = kind;
                    }
                    data_ov020_0228104c.unkF9C &= ~(1 << position);
                    func_ov020_021d7d60(side, index, code,
                            flags + (side != (effect->player ^ effect->unk2_14)), effect->id);
                }
            }
        }
        Ov020_EndEventGroup();
    }
    return data_ov020_0228104c.unkF9C ^ saved;
}
