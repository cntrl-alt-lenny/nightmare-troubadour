typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 copy : 8;
    u32 controller : 1;
    u32 unk0_9 : 23;
} UnkEventDetail;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x4c8];
    u32 eventCount;
    u8 pad4cc[4];
    u8 events[0x20];
} UnkState;

extern UnkState data_ov020_02280274;
extern UnkEventDetail data_ov020_02280764[];
extern u32 Ov020_FindCard(u32 copy);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern u32 Card_GetLevel(int id);

int Ov020_AiRepliesWithTimeMachine(Ov020Effect *effect) {
    u32 i;

    for (i = 0; i < data_ov020_02280274.eventCount; i++) {
        if (data_ov020_02280274.events[i] == 22) {
            UnkEventDetail *detail = &data_ov020_02280764[i];
            u32 location = Ov020_FindCard(detail->copy);

            if (location != 0x1000) {
                Ov020CardWord *card = Ov020_GetCardWord((u8)location, (u8)((u16)location >> 8),
                        (u16)(location >> 16));

                u32 player = detail->controller;

                if (player == effect->player) {
                    if ((int)Card_GetLevel(card->id) > 4) {
                        return 1;
                    }
                }
                switch (card->id) {
                case 0xfd6:
                case 0x11e4:
                    if (card->player == effect->player) {
                        return 1;
                    }
                    break;
                }
            }
        }
    }
    return 0;
}
