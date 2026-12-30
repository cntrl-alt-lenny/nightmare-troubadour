#include "game/ov020_shared.h"

typedef union {
    Ov020_021cdefc place;
    u16 word;
} Unk_PosWord;

typedef struct {
    u16 unk0;
    Ov020_021cdefc unk2;
    Ov020_021cdefc unk4;
    u16 unk6;
    u8 pad8[0x804];
    int unk80c;
    int unk810;
    int unk814;
    u32 unk818_0 : 13;
    u32 unk818_13 : 19;
} Unk_02280830;

extern Unk_02280830 gOv020_CommandQueue;
extern Ov020PlayerCount data_ov020_02281060[];
extern Ov020PlayerCount data_ov020_02281068[];
extern u8 data_ov020_02281048[];

extern u32 Ov020_FindCard(u32 copy);
extern int func_ov020_021bdd4c(int player, int idx);
extern int func_ov020_021bdcc0(int player, int idx);
extern void func_ov020_021c5918(int player, u16 idx);
extern void func_ov020_021c57fc(int player, u16 idx);
extern int func_ov020_021bdbe4(int idx);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);
extern Ov020_021bd4e8 *Ov020_GetCardWord(int player, int loc, int idx);
extern void func_ov020_021be670(void *dst, Ov020_021bd4e8 *card);
extern int func_ov020_021ca540(int player, int loc, int idx);
extern int Ov020_IsCardVisible(int player, int loc, int idx);
extern void func_ov020_021c4e9c(int player, int loc, int idx);
extern void func_ov020_021c4d74(int player, int loc, u16 arg, void *card);

void func_ov020_021cdefc(void) {
    Ov020_021cdefc from;
    Ov020_021cdefc to;
    Unk_PosWord src;
    Unk_PosWord dst;
    int player;
    int loc;
    int idx;
    int slot;
    int toPlayer;
    int toLoc;
    int toIdx;
    int lo;
    int hi;
    Ov020_021bd4e8 *card;

    from = gOv020_CommandQueue.unk2;
    player = from.unk0_0;
    loc = from.unk0_1;
    idx = from.unk0_6;
    slot = (u16)(Ov020_FindCard(idx) >> 16);
    to = gOv020_CommandQueue.unk4;
    toPlayer = to.unk0_0;
    toLoc = to.unk0_1;
    toIdx = to.unk0_6;
    lo = (u8)gOv020_CommandQueue.unk6;
    hi = (u8)(gOv020_CommandQueue.unk6 >> 8);

    switch (gOv020_CommandQueue.unk810) {
    case 0:
        if (loc == 14 && func_ov020_021bdd4c(player, idx) != data_ov020_02281060[player & 1].count - 1) {
            func_ov020_021c5918(player, idx);
            Ov020_StartScreenCommand(0x16, player, loc, func_ov020_021bdbe4(idx));
        }
        if (loc == 15 && func_ov020_021bdcc0(player, idx) != data_ov020_02281068[player & 1].count - 1) {
            func_ov020_021c57fc(player, idx);
            Ov020_StartScreenCommand(0x16, player, loc, func_ov020_021bdbe4(idx));
        }
        gOv020_CommandQueue.unk810++;
        break;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x16)) {
            return;
        }
        card = Ov020_GetCardWord(player, loc, slot);
        card->unk0_18 = 0;
        card->unk0_19 = 0;
        card->unk0_17 = 0;
        card->unk0_20 = 0;
        card->used = 0;
        func_ov020_021be670(data_ov020_02281048, card);
        src.place.unk0_0 = player;
        src.place.unk0_1 = loc;
        src.place.unk0_6 = slot;
        src.place.unk0_15 = func_ov020_021ca540(src.place.unk0_0, src.place.unk0_1, src.place.unk0_6);
        src.place.unk0_14 = Ov020_IsCardVisible(src.place.unk0_0, src.place.unk0_1, src.place.unk0_6);
        dst.place.unk0_0 = toPlayer;
        dst.place.unk0_1 = toLoc + toIdx;
        dst.place.unk0_6 = 0;
        dst.place.unk0_15 = hi;
        dst.place.unk0_14 = lo;
        func_ov020_021c4e9c(src.place.unk0_0, src.place.unk0_1, src.place.unk0_6);
        func_ov020_021c4d74(dst.place.unk0_0, dst.place.unk0_1, (u8)lo | ((u8)hi << 8), data_ov020_02281048);
        Ov020_StartScreenCommand(0x18, gOv020_CommandQueue.unk818_0, src.word, dst.word);
        gOv020_CommandQueue.unk810++;
        break;
    case 2:
        gOv020_CommandQueue.unk80c = 0;
        break;
    }
}
