typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 copy : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 unk0_13 : 5;
    u32 destination : 4;
    u32 skipCheck : 1;
    u32 unk0_23 : 9;
} Ov020Departure;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u32 pad4[4];
    Ov020Departure departure;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
} Ov020CardWord;

extern u32 Ov020_FindCard(u32 copy);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern int Card_IsMonster(int id);

int Ov020_CanActivateMichizure(Ov020Effect *effect) {
    if (effect->event == 0x16 || effect->event == 0x1b) {
        Ov020Departure *departure = &effect->departure;
        if (departure->slot <= 4 && departure->skipCheck == 0 && departure->destination == 14) {
            u32 location = Ov020_FindCard(departure->copy);
            u16 place = (u16)location;
            int area = ((int)place >> 8) & 0xff;
            u16 index = (u16)(location >> 16);
            Ov020CardWord *card = Ov020_GetCardWord(location & 0xff, area, index);
            if (card->player == effect->player && Card_IsMonster(card->id) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
