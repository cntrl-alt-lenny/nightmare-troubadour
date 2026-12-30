typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u8 pad4[4];
    u16 unk8;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    u8 pad4a4[4];
    int unk4a8;
} UnkState;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    u8 pad0[0xc];
    u32 unkc;
    u8 pad10[0x158 - 0x10];
    Ov020CardWord unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7cc - 4];
} UnkCount;

typedef struct {
    u8 pad0[0xa34];
    int unka34;
} Unk_0228204c;

typedef int (*TargetFilter)(int player, int area, int index);

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;

extern int Ov020_CanSpecialSummon(int player);
extern void func_ov020_021b8a00(int player, int text);
extern void Ov020_BeginEventGroup(void);
extern int Ov020_CountFreeMonsterZones(int player);
extern int func_ov020_02211e04(int player, int area, int index);
extern void func_ov020_0224dcf4(int player, int cardId, TargetFilter filter);
extern void func_ov020_0222c5a4(TargetFilter filter);
extern int func_ov020_0222c4dc(void);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int faceUp, u32 sourceAndFlags);
extern void Ov020_EndEventGroup(void);

int Ov020_ResolveSummonDistinctDarkScorpions(Ov020Effect *self) {
    u32 i;

    switch (data_ov020_02280274.unk4a0) {
    case 0x80:
        if (Ov020_CanSpecialSummon(self->player) == 0) {
            return 0;
        }
        func_ov020_021b8a00(self->player, 0x11e);
        Ov020_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (Ov020_CountFreeMonsterZones(self->player) != 0) {
            i = 0;
            if (i < data_ov020_02281058[self->player & 1].unk0) {
                do {
                    if (func_ov020_02211e04(self->player, 0xb, i) != 0) {
                        if (gOv020_PlayerTypes[self->player] == 1) {
                            func_ov020_0224dcf4(self->player, self->id, func_ov020_02211e04);
                        } else {
                            func_ov020_0222c5a4(func_ov020_02211e04);
                        }
                        return 0x7e;
                    }
                    i++;
                } while (i < data_ov020_0228104c[self->player & 1].unkc);
            }
        }
        return 0x7c;
    case 0x7e:
        if (func_ov020_0222c4dc() == 0) {
            return 0x7c;
        }
        data_ov020_02280274.unk4a8 = data_ov020_0228204c.unka34;
        return 0x7d;
    case 0x7d:
        switch (data_ov020_0228104c[self->player & 1].unk158[data_ov020_02280274.unk4a8].id) {
        case 0x1531:
            self->unk8 |= 1;
            break;
        case 0x161e:
            self->unk8 |= 2;
            break;
        case 0x1656:
            self->unk8 |= 4;
            break;
        case 0x1685:
            self->unk8 |= 8;
            break;
        case 0x1686:
            self->unk8 |= 0x10;
            break;
        }
        func_ov020_022410f8(self->player,
                &data_ov020_0228104c[self->player & 1].unk158[data_ov020_02280274.unk4a8], 1, 0);
        return 0x7f;
    case 0x7c:
        Ov020_EndEventGroup();
        return 0;
    }
    return 0;
}
