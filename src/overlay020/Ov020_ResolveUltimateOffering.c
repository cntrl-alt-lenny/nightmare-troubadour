typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 2;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u16 targets[4];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0xf98];
    u32 unkF98;
} Unk_0228104c;

typedef struct {
    u8 pad0[0xa18];
    int unkA18;
    u8 padA1C[4];
    int unkA20;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x12];
    u16 unk12_0 : 3;
    u16 unk12_3 : 1;
    u16 unk12_4 : 12;
} Ov020Summon;

extern Unk_0228104c data_ov020_0228104c;
extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern Ov020Summon data_ov020_0227f840;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CanActivateUltimateOffering(Ov020Effect *effect, int unused);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0224dabc(int player);
extern void func_ov020_0222c5d8(int kind);
extern int func_ov020_02240124(int a, int b, int c);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void func_ov020_02238d8c(int player, int id);

int Ov020_ResolveUltimateOffering(Ov020Effect *effect, int unused) {
    int player;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->player
            + func_ov020_021ca8b8(effect->player, effect->slot)->index * 2) {
        return 0;
    }
    if (data_ov020_0228104c.unkF98 & 1) {
        return 0;
    }
    if (effect->targets[2] == 0) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CanActivateUltimateOffering(effect, unused) != 2) {
            return 0x78;
        }
        func_ov020_021b8a00(effect->player, 0x27);
        return 0x7f;
    case 0x7f:
        player = effect->player;
        if (gOv020_PlayerTypes[player] == 1) {
            func_ov020_0224dabc(player);
        } else {
            func_ov020_0222c5d8(6);
        }
        return 0x7e;
    case 0x7e:
        if (data_ov020_0228204c.unkA18 == 0) {
            return 0x80;
        }
        if (data_ov020_0228204c.unkA20 != 4 && data_ov020_0228204c.unkA20 != 6) {
            return 0x7f;
        }
        func_ov020_02240124(data_ov020_0228204c.unkA20 == 4 ? 1 : 0, 0, 0);
        return 0x7d;
    case 0x7d:
        if (data_ov020_0227f840.unk12_3) {
            return 0x7f;
        }
        Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
        return 0;
    case 0x78:
        Ov020_QueueSetHandOpen(effect->player, 1);
        func_ov020_02238d8c(1 - effect->player, effect->id);
        return 0x77;
    case 0x77:
        Ov020_QueueSetHandOpen(effect->player, 0);
        return 0;
    }
    return 0;
}
