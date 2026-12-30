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
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 13;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
    int targetIndex;
    u8 pad4A8[0xec];
    int fusionId;
    u32 materialCount;
    u32 materialIndex;
    int unk5A0;
    u8 pad5A4[0xc];
    u32 materials[3];
} UnkState;

typedef struct {
    u8 pad0[0xa2c];
    int chosenPlayer;
    int chosenSlot;
    int chosenIndex;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x158];
    Ov020CardWord hand[0x19d];
} UnkPlayer;

extern UnkState data_ov020_02280274;
extern u32 data_ov020_02280824[];
extern int gOv020_PlayerTypes[];
extern Unk_0228204c data_ov020_0228204c;
extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_CanActivateFusionFromList(Ov020Effect *effect, Ov020Effect *previous);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern int func_ov020_022188c0(int player, int fusionId);
extern int func_ov020_02218e3c(int fusionId);
extern void func_ov020_02218de4(void);
extern int func_ov020_02218aa4(int player, int slot, int index);
extern void func_ov020_0222c5a4(int (*filter)(int player, int slot, int index));
extern int func_ov020_0222c4dc(void);
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern void func_ov020_02218d20(int card);
extern int func_0202a3b0(int id);
extern u32 Ov020_FindCard(u32 copy);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov020_PayChainEnergyCost(int player);
extern void func_ov020_021d4d9c(int player, Ov020CardWord *card, int a);
extern void func_ov020_021d5140(int player, Ov020CardWord *card, int flags);
extern int func_ov020_021d75dc(int player, int slot);
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);
extern int Ov020_FindFreeMonsterZone(int player);
extern void func_ov020_022410f8(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveFusionSummon(Ov020Effect *effect, Ov020Effect *previous) {
    int player = effect->player ^ effect->swapPlayer;

    if (effect->effectNegated) {
        return 0;
    }
    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        if (Ov020_CanActivateFusionFromList(effect, previous) == 0) {
            return 0;
        }
        func_ov020_021b8a00(effect->player, 0x5b);
        return 0x7f;
    case 0x7f:
        func_ov020_021b9ef0(player, 6, effect->id, 0);
        return 0x7e;
    case 0x7e:
        data_ov020_02280274.fusionId = Ov020_GetChosenListCard()->id;
        if (func_ov020_022188c0(player, (u16)data_ov020_02280274.fusionId) == 0) {
            return 0;
        }
        data_ov020_02280274.materialCount = func_ov020_02218e3c((u16)data_ov020_02280274.fusionId);
        data_ov020_02280274.unk5A0 = 0;
        data_ov020_02280274.materialIndex = 0;
        if (gOv020_PlayerTypes[player] == 1) {
            return 0x64;
        }
        func_ov020_02218de4();
        switch (data_ov020_02280274.materialCount) {
        case 2:
            func_ov020_021b8a00(player, 0x5c);
            break;
        case 3:
            func_ov020_021b8a00(player, 0x5d);
            break;
        }
        return 0x7d;
    case 0x7d:
        func_ov020_0222c5a4(func_ov020_02218aa4);
        return 0x7c;
    case 0x7c:
        if (func_ov020_0222c4dc() != 0) {
            int card = Ov020_GetRawCardIdAt(data_ov020_0228204c.chosenPlayer,
                    data_ov020_0228204c.chosenSlot, data_ov020_0228204c.chosenIndex);
            u32 copy = Ov020_GetCardWord(data_ov020_0228204c.chosenPlayer,
                    data_ov020_0228204c.chosenSlot, data_ov020_0228204c.chosenIndex)->player
                    + Ov020_GetCardWord(data_ov020_0228204c.chosenPlayer,
                    data_ov020_0228204c.chosenSlot, data_ov020_0228204c.chosenIndex)->index * 2;

            Ov020_StartScreenCommand(0x2b, data_ov020_0228204c.chosenPlayer,
                    data_ov020_0228204c.chosenSlot, data_ov020_0228204c.chosenIndex);
            func_ov020_02218d20(card);
            data_ov020_02280824[data_ov020_02280274.materialIndex] = copy;
            if (func_0202a3b0(card) != 0) {
                data_ov020_02280274.unk5A0 = 1;
            }
            data_ov020_02280274.materialIndex++;
            if (data_ov020_02280274.materialIndex < data_ov020_02280274.materialCount) {
                return 0x7d;
            }
            data_ov020_02280274.materialIndex = 0;
            return 0x64;
        }
        Ov020_StartScreenCommand(0x2c, 0, 0, 0);
        return 0x7e;
    case 0x64:
        if (data_ov020_02280274.materialIndex == 0) {
            int i;

            for (i = data_ov020_02280274.materialCount - 1; i >= 0; i--) {
                u32 location = Ov020_FindCard(data_ov020_02280274.materials[i]);

                Ov020_QueueCommand((u16)((player != 0 ? 0x8000 : 0) | 0x49),
                        (u8)((u16)location >> 8), (u16)(location >> 16), 0);
            }
        }
        if (data_ov020_02280274.materialIndex < data_ov020_02280274.materialCount) {
            u32 location = Ov020_FindCard(data_ov020_02280824[data_ov020_02280274.materialIndex]);
            int area = (u8)((u16)location >> 8);

            if ((u8)area == 11) {
                int index = (u16)(location >> 16);

                Ov020_QueueCommand((u16)((player != 0 ? 0x8000 : 0) | 0x4a), 11, (u16)index, 0);
                Ov020_PayChainEnergyCost(player);
                if (effect->id != 0x149c) {
                    func_ov020_021d4d9c(player, &data_ov020_0228104c[player & 1].hand[index], 0x20);
                } else {
                    func_ov020_021d5140(player, &data_ov020_0228104c[player & 1].hand[index], 0x10);
                }
            } else {
                int slot = (u8)area + (u16)(location >> 16);

                Ov020_QueueCommand((u16)((player != 0 ? 0x8000 : 0) | 0x4a), (u16)slot, 0, 0);
                if (effect->id != 0x149c) {
                    func_ov020_021d75dc(player, slot);
                } else {
                    Ov020_RemoveSlotFromPlay(effect, player, slot, 0x10);
                }
            }
            data_ov020_02280274.materialIndex++;
            return 0x64;
        }
        return 0x63;
    case 0x63:
        Ov020_QueueCommand((u16)((player != 0 ? 0x8000 : 0) | 0x4b),
                (u16)data_ov020_02280274.fusionId, (u16)data_ov020_02280274.materialCount, 0);
        data_ov020_02280274.targetIndex = Ov020_FindFreeMonsterZone(player);
        func_ov020_022410f8(player, Ov020_GetChosenListCard(), 1, 1);
        return 0x62;
    case 0x62: {
        u32 i;

        for (i = 0; i < data_ov020_02280274.materialCount; i++) {
            Ov020_QueueAddSlotEffect(player, data_ov020_02280274.targetIndex, 0x12e5, 5,
                    (u16)data_ov020_02280274.materials[i]);
        }
        return 0;
    }
    }
    return 0;
}
