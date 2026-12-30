typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x484];
    Ov020Effect *unk484;
} UnkState;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x158];
    UnkCard unk158[0x19d];
} UnkPlayer;

extern UnkState gOv020_Chain;
extern UnkPlayer gOv020_Duel[];
extern u32 Card_GetType(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int func_0202ab44(int card);

int func_ov020_022036a8(int player, int slot, int index) {
    if (player == gOv020_Chain.unk484->player && slot == 11) {
        int id = gOv020_Duel[player & 1].unk158[index].id;

        if (Card_GetType(id) == 1 && Card_IsSpecialSummonOnly(id) == 0 && func_0202ab44(id) != 0) {
            return 0x800;
        }
    }
    return 0;
}
