typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef int (*TargetFilter)(int player, int area, int index);

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_e : 8;
    u32 index : 7;
    u32 unk0_1d : 3;
} Unk_Card;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xc];
    u32 handCount;
    u8 pad10[0x148];
    Unk_Card hand[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0xa34];
    int selectedIndex;
    u8 pada38[0x20];
    int unka58;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x6e];
    u16 unk6e;
    u16 unk70;
} Unk_02282a4c;

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern Unk_0228204c data_ov020_0228204c;
extern int gOv020_PlayerTypes[];
extern Unk_02282a4c data_ov020_02282a4c;

extern int func_ov020_0223aec8(int player, int area, int index);
extern int Ov020_ShowHandCardPrompt(int text);
extern void func_ov020_0224dcf4(int player, int cardId, TargetFilter filter);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern void func_ov020_0222c570(TargetFilter filter);
extern int func_ov020_0222c4dc(void);
extern void func_ov020_021d4cfc(int player, int handIndex);
extern void func_ov020_021d4d9c(int player, void *card, int a);
extern void func_ov020_021d520c(int player, int handIndex);
extern void func_ov020_021d5394(int player, int handIndex, int opposing);

int func_ov020_0223abac(int player, int count, int flags) {
    int asCost;
    int send;
    int hasChoice;
    int monstersOnly;
    int opposingEffect;
    int spellsOnly;
    u32 i;

    hasChoice = 0;
    i = 0;
    monstersOnly = flags & 1;
    opposingEffect = flags & 2;
    spellsOnly = flags & 8;
    asCost = flags & 0x10;
    send = flags & 0x20;
    if (i < data_ov020_02281058[player & 1].unk0) {
        do {
            if (func_ov020_0223aec8(player, 11, i)) {
                hasChoice = 1;
                break;
            }
            i++;
        } while (i < data_ov020_0228104c[player & 1].handCount);
    }
    if (!hasChoice) {
        return 1;
    }
    switch (data_ov020_0228204c.unka58) {
    case 0:
        data_ov020_02282a4c.unk6e = count;
        data_ov020_0228204c.unka58++;
        if (gOv020_PlayerTypes[player] != 1) {
            if (send) {
                Ov020_ShowHandCardPrompt(0x3d);
            } else if (spellsOnly) {
                Ov020_ShowHandCardPrompt(0x14);
            } else if (monstersOnly) {
                Ov020_ShowHandCardPrompt(0x29);
            } else {
                Ov020_ShowHandCardPrompt(0xeb);
            }
        }
        return 0;
    case 1:
        if (data_ov020_02282a4c.unk6e == 0) {
            return 1;
        }
        if (gOv020_PlayerTypes[player] == 1) {
            func_ov020_0224dcf4(player, 2, func_ov020_0223aec8);
        } else {
            u32 index = data_ov020_02281058[player & 1].unk0 - 1;
            if (index >= data_ov020_0228204c.selectedIndex - 1) {
                index = data_ov020_0228204c.selectedIndex - 1;
            }
            Ov020_StartScreenCommand(7, player, 11, index);
            func_ov020_0222c570(func_ov020_0223aec8);
        }
        data_ov020_0228204c.unka58++;
        return 0;
    case 2:
        if (func_ov020_0222c4dc()) {
            data_ov020_02282a4c.unk70 = data_ov020_0228204c.selectedIndex;
            data_ov020_0228204c.unka58++;
            return 0;
        }
        data_ov020_0228204c.unka58--;
        return 0;
    case 3:
        if (send) {
            int selected = data_ov020_02282a4c.unk70;
            if (asCost) {
                func_ov020_021d4cfc(player, selected);
            } else {
                func_ov020_021d4d9c(player, &data_ov020_0228104c[player & 1].hand[selected],
                        opposingEffect != 0);
            }
        } else {
            int selected = data_ov020_02282a4c.unk70;
            if (asCost) {
                func_ov020_021d520c(player, selected);
            } else {
                func_ov020_021d5394(player, selected, opposingEffect);
            }
        }
        data_ov020_02282a4c.unk6e--;
        data_ov020_0228204c.unka58 -= 2;
        return 0;
    }
    return 1;
}
