typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 unk4_2 : 1;
    u16 unk4_3 : 13;
    u16 unk6;
    u16 unk8;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u32 unk0_0 : 13;
    u32 unk0_13 : 13;
    u32 unk0_26 : 6;
} UnkCard;

typedef struct {
    Ov020CardWord card;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x28];
    Unk_021ca8b8 unk38[12];
    Ov020CardWord unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
    int unk4a4;
    int unk4a8;
} UnkState;

typedef struct {
    u8 pad0[0xa2c];
    int unka2c;
    int unka30;
    int unka34;
} Unk_0228204c;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

extern UnkState data_ov020_02280274;
extern int gOv020_PlayerTypes[];
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern UnkCard data_ov020_0227e068[];
extern Unk_0228204c data_ov020_0228204c;
extern Ov020CardWord data_ov020_0228072c;
extern Ov020DuelInfo gOv020_DuelInfo;

extern int Ov020_CanActivateRitualSummon(Ov020Effect *effect);
extern int func_ov020_02221970(int player, int area, int index);
extern int func_ov020_02221934(int player, int area, int index);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_0222c570(int (*filter)(int player, int area, int index));
extern int func_ov020_0222c4dc(void);
extern int Ov020_ShowRitualTributePrompt(int text, int level);
extern int func_ov020_021c6078(int player, int copy);
extern void func_ov020_021d519c(int player, int index);
extern int func_ov020_021c6c60(int player, int slot);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern void func_ov020_021be670(Ov020CardWord *dst, Ov020CardWord *card);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern int func_ov020_02221abc(Ov020Effect *effect, int player, int area, int index);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int Ov020_ResolveRitualSummon(Ov020Effect *effect) {
    u32 i;

    if (effect->unk4_2) {
        return 0;
    }
    switch (data_ov020_02280274.unk4a0) {
    case 0x80: {
        int ritualId;
        int j;

        data_ov020_02280274.unk4a4 = 0;
        if (!Ov020_CanActivateRitualSummon(effect)) {
            return 0;
        }
        ritualId = effect->id;
        if (ritualId == 0x1698 || ritualId == 0x1716) {
            if (gOv020_PlayerTypes[effect->player] == 1) {
                i = 0;
                if (i < data_ov020_02281058[effect->player & 1].unk0) {
                    do {
                        if (func_ov020_02221970(effect->player, 0xb, i)) {
                            u32 id = data_ov020_0228104c[effect->player & 1].unk158[i].id;

                            for (j = 0; data_ov020_0227e068[j].unk0_0 != 0; j++) {
                                if (id == data_ov020_0227e068[j].unk0_0) {
                                    effect->unk8 = j;
                                }
                            }
                            return 0x7e;
                        }
                        i++;
                    } while (i < data_ov020_0228104c[effect->player & 1].unkC);
                }
            } else {
                func_ov020_021b8a00(effect->player, 0x11e);
                func_ov020_0222c570(func_ov020_02221970);
            }
            return 0x7f;
        } else {
            for (j = 0; data_ov020_0227e068[j].unk0_13 != 0; j++) {
                if (ritualId == data_ov020_0227e068[j].unk0_13) {
                    effect->unk8 = j;
                    break;
                }
            }
            return 0x7e;
        }
    }
    case 0x7f:
        if (func_ov020_0222c4dc()) {
            u32 id = data_ov020_0228104c[effect->player & 1].unk158[data_ov020_0228204c.unka34].id;
            int j;

            for (j = 0; data_ov020_0227e068[j].unk0_0 != 0; j++) {
                if (id == data_ov020_0227e068[j].unk0_0) {
                    effect->unk8 = j;
                }
            }
            return 0x7e;
        }
        return 0x80;
    case 0x7e:
        data_ov020_02280274.unk4a4 = data_ov020_0227e068[effect->unk8].unk0_26;
        data_ov020_02280274.unk4a8 = 0xff;
        if (gOv020_PlayerTypes[effect->player] == 1) {
            return 0x78;
        }
        Ov020_ShowRitualTributePrompt(0xcf, data_ov020_02280274.unk4a4);
        return 0x7d;
    case 0x7d:
        func_ov020_0222c570(func_ov020_02221934);
        return 0x7c;
    case 0x7c:
        if (func_ov020_0222c4dc()) {
            int level;

            if (data_ov020_0228204c.unka30 == 0xb) {
                int index = data_ov020_0228204c.unka34;
                Ov020CardWord *card = &data_ov020_0228104c[effect->player & 1].unk158[index];

                level = func_ov020_021c6078(effect->player, card->copyHigh * 2 + card->copyLow);
                func_ov020_021d519c(effect->player, index);
            } else {
                int player = data_ov020_0228204c.unka2c;
                int slot = data_ov020_0228204c.unka30 + data_ov020_0228204c.unka34;

                level = func_ov020_021c6c60(player, slot);
                Ov020_TributeOwnSlot(player, slot);
            }
            data_ov020_02280274.unk4a4 = data_ov020_02280274.unk4a4 - level < 0 ? 0 : data_ov020_02280274.unk4a4 - level;
            data_ov020_02280274.unk4a8 = level < data_ov020_02280274.unk4a8 ? level : data_ov020_02280274.unk4a8;
            if (data_ov020_02280274.unk4a4 == 0) {
                return 0x64;
            }
        }
        return 0x7d;
    case 0x64:
        for (i = 0; i < data_ov020_02281058[effect->player & 1].unk0; i++) {
            if (data_ov020_0227e068[effect->unk8].unk0_0 == data_ov020_0228104c[effect->player & 1].unk158[i].id) {
                func_ov020_021be670(&data_ov020_0228072c, &data_ov020_0228104c[effect->player & 1].unk158[i]);
                return 0x63;
            }
        }
        return 0;
    case 0x63:
        func_ov020_022410f8(effect->player, &data_ov020_0228072c, 1, 1);
        if (effect->player == gOv020_DuelInfo.localPlayer) {
            Ov020_AddToDuelRecord(0xe, 1);
        }
        return 0x62;
    case 0x78: {
        int slot;

        if (data_ov020_02280274.unk4a4 == 0) {
            return 0x64;
        }
        i = 0;
        if (i < data_ov020_02281058[effect->player & 1].unk0) {
            do {
                if (data_ov020_0228104c[effect->player & 1].unk158[i].id != 0 &&
                    func_ov020_02221abc(effect, effect->player, 0xb, i)) {
                    Ov020CardWord *card = &data_ov020_0228104c[effect->player & 1].unk158[i];
                    int level = func_ov020_021c6078(effect->player, card->copyHigh * 2 + card->copyLow);

                    data_ov020_02280274.unk4a4 = data_ov020_02280274.unk4a4 - level < 0 ? 0 : data_ov020_02280274.unk4a4 - level;
                    data_ov020_02280274.unk4a8 = level < data_ov020_02280274.unk4a8 ? level : data_ov020_02280274.unk4a8;
                    func_ov020_021d519c(effect->player, i);
                    return 0x78;
                }
                i++;
            } while (i < data_ov020_0228104c[effect->player & 1].unkC);
        }
        for (slot = 0; slot < 5; slot++) {
            if (func_ov020_021ca8b8(effect->player, slot)->card.id != 0 &&
                func_ov020_02221abc(effect, effect->player, 0, slot)) {
                int level = func_ov020_021c6c60(effect->player, slot);

                data_ov020_02280274.unk4a4 = data_ov020_02280274.unk4a4 - level < 0 ? 0 : data_ov020_02280274.unk4a4 - level;
                data_ov020_02280274.unk4a8 = level < data_ov020_02280274.unk4a8 ? level : data_ov020_02280274.unk4a8;
                Ov020_TributeOwnSlot(effect->player, slot);
                return 0x78;
            }
        }
        return 0x78;
    }
    }
    return 0;
}
