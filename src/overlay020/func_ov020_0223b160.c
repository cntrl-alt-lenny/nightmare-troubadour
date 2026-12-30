typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk14 : 8;
    u32 index : 7;
    u32 unk29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0xa04];
    u32 unka04;
    u8 pada08[0x50];
    int unka58;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x5e];
    u16 unk5e;
    u8 pad60[0xc];
    u16 unk6c[8];
} Unk_02282a4c;

typedef struct {
    u8 pad0[0x1a6c];
    u16 unk1a6c[8];
} Unk_0228104c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern Unk_0228104c data_ov020_0228104c;

extern void func_ov020_021b8a00(int player, int text);
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern Ov020CardWord *func_ov020_021b9a04(int index);
extern Ov020CardWord *Ov020_GetChosenListCard(void);

int func_ov020_0223b160(int player, int card) {
    u32 count;
    Unk_02282a4c *reply;
    int i;
    Ov020CardWord *ordered;
    Ov020CardWord *chosen;

    switch (data_ov020_0228204c.unka58) {
    case 0:
        switch (card) {
        case 0x132f:
        case 0x13ed:
        case 0x1717:
        case 0x17f4:
            func_ov020_021b8a00(player, 0xf6);
            break;
        case 0x14ee:
        case 0x1522:
        case 0x1531:
        case 0x166b:
            if (Ov020_CountListableCards(player, card, data_ov020_02282a4c.unk5e) == 0) {
                func_ov020_021b8a00(player, 0xd);
                data_ov020_02282a4c.unk6c[0] = 0;
                data_ov020_02282a4c.unk6c[1] = 0;
                return 1;
            }
            func_ov020_021b8a00(player, 0x121);
            break;
        case 0x1712:
        case 0x1818:
            func_ov020_021b8a00(player, 0x11d);
            break;
        }
        data_ov020_0228204c.unka58++;
        return 0;
    case 1:
        switch (card) {
        case 0x132f:
        case 0x1717:
        case 0x1818:
            func_ov020_021b9ef0(player, 6, card, 1);
            break;
        case 0x13ed:
            func_ov020_021b9ef0(player, 0x49, card, 0);
            break;
        case 0x14ee:
        case 0x1712:
            count = data_ov020_02282a4c.unk5e;
            if (count >= 0x20) {
                count = 0x20;
            }
            func_ov020_021b9ef0(player, count + 6, card, 0);
            break;
        case 0x1522:
        case 0x1531:
        case 0x166b:
        case 0x17f4:
            func_ov020_021b9ef0(player, 6, card, data_ov020_02282a4c.unk5e);
            break;
        }
        data_ov020_0228204c.unka58++;
        return 0;
    case 2:
        switch (card) {
        case 0x14ee:
        case 0x1712:
            count = data_ov020_0228204c.unka04;
            if (count > 7) {
                count = 7;
            }
            reply = &data_ov020_02282a4c;
            reply->unk6c[0] = count;
            for (i = 0; i < reply->unk6c[0]; i++) {
                ordered = func_ov020_021b9a04(i + 1);
                data_ov020_0228104c.unk1a6c[i + 1] =
                    ordered->player + (func_ov020_021b9a04(i + 1)->index << 1);
            }
            return 1;
        default:
            data_ov020_02282a4c.unk6c[0] = Ov020_GetChosenListCard()->id;
            chosen = Ov020_GetChosenListCard();
            data_ov020_02282a4c.unk6c[1] =
                chosen->player + (Ov020_GetChosenListCard()->index << 1);
            return 1;
        }
    }
    return 0;
}
