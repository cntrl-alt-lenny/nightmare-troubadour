typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 sendToGrave : 1;
    u16 unk4_4 : 1;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 choices[4];
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x4b0];
    int unk4B0;
} UnkState;

extern UnkState data_ov020_02280274;
extern int Ov020_CountListableCards(int player, int card, int filter);
extern void func_ov020_021b8a00(int player, int text);
extern void func_ov020_021b9ef0(int player, int mode, int card, int filter);
extern Ov020CardWord *Ov020_GetChosenListCard(void);
extern void func_ov020_021d45b4(int player, int area, int value);
extern void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);

int Ov020_ChooseBookOfLife(Ov020Effect *effect) {
    Ov020CardWord *chosen;
    Ov020CardWord *low;

    switch (data_ov020_02280274.unk4B0) {
    case 0:
        effect->choiceCount = effect->unk4_13 = 0;
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            return -1;
        }
        if (Ov020_CountListableCards(effect->player, effect->id, 1) == 0) {
            return -1;
        }
        func_ov020_021b8a00(effect->player, 0x5e);
        data_ov020_02280274.unk4B0++;
        return 0;
    case 1:
        func_ov020_021b9ef0(effect->player, 6, effect->id, 0);
        data_ov020_02280274.unk4B0++;
        return 0;
    case 2:
        chosen = Ov020_GetChosenListCard();
        low = Ov020_GetChosenListCard();
        func_ov020_021d45b4(chosen->copyLow, 0xe,
                low->copyLow + Ov020_GetChosenListCard()->copyHigh * 2);
        Ov020_AppendEffectChoice(effect, Ov020_GetChosenListCard()->copyLow +
                Ov020_GetChosenListCard()->copyHigh * 2);
        data_ov020_02280274.unk4B0++;
        return 0;
    case 3:
        func_ov020_021b8a00(effect->player, 0x56);
        data_ov020_02280274.unk4B0++;
        return 0;
    case 4:
        func_ov020_021b9ef0(effect->player, 6, effect->id, 1);
        data_ov020_02280274.unk4B0++;
        return 0;
    case 5:
        chosen = Ov020_GetChosenListCard();
        low = Ov020_GetChosenListCard();
        func_ov020_021d45b4(chosen->copyLow, 0xe,
                low->copyLow + Ov020_GetChosenListCard()->copyHigh * 2);
        Ov020_AppendEffectChoice(effect, Ov020_GetChosenListCard()->copyLow +
                Ov020_GetChosenListCard()->copyHigh * 2);
        data_ov020_02280274.unk4B0++;
        return 0;
    default:
        return 1;
    }
}
