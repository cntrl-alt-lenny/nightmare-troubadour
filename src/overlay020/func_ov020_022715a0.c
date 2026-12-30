typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef struct Ov020BoardCard {
    s8 active;
    s8 extraRotation;
    s8 angle;
    s8 flip;
    short moveTicks;
    short x, y;
    Ov020BoardLocation location;
    int cardId;
    int flashTicks;
} Ov020BoardCard;

typedef struct Script Script;
typedef struct SoundEntry SoundEntry;

typedef struct {
    int unk0;
    char pad4[0x24];
} Ov020Entry;

typedef struct {
    Script *script;
    char pad4[0x30];
    Ov020Entry entries[8];
} Ov020Entries;

typedef struct {
    Ov020Entries view;
    char pad174[0x924 - 0x174];
    char paths[2][0x28];
    char pad974[0xbbc - 0x974];
    int mode;
    int argument;
    int unkbc4;
    int step;
    int timer;
    Ov020BoardLocation selected;
    char padbd2[0xbda - 0xbd2];
    Ov020BoardLocation current[2];
    char padbde[0xc24 - 0xbde];
    int recovery;
    char padc28[0xc54 - 0xc28];
    int sameZone;
    char padc58[0xc80 - 0xc58];
    int battleActive;
    int unkc84;
    int waiting;
    char padc8c[0xc94 - 0xc8c];
    Script *tasks[2];
    int taskIndex;
} Ov020Animation;

typedef struct Ov020BoardEntries Ov020BoardEntries;

extern Ov020BoardEntries data_ov020_02282ec4;
extern const char data_ov020_0227f66c[];

extern Ov020BoardCard *Ov020_FetchBoardCardEntry(Ov020BoardEntries *board, int player, int area, int index);
extern int Script_GetSharedValue(int index);
extern int func_020202fc(int index, int value);
extern int sprintf(char *dst, const char *fmt, ...);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);
extern int Script_IsOpen(Script *script);
extern int func_ov020_02272c94(Ov020Entries *view);

int func_ov020_022715a0(Ov020Animation *self) {
    switch (self->step) {
    case 0: {
        Ov020BoardLocation selection = self->selected;
        int found = 0;
        int i;

        for (i = 0; i < 2; i++) {
            if (self->tasks[i] && selection.player == self->current[i].player && selection.area == self->current[i].area) {
                found = 1;
                break;
            }
        }
        if (found) {
            int mask = i == 0 ? 1 : 2;
            Ov020BoardCard *card;

            func_020202fc(0x12, mask | Script_GetSharedValue(0x12));
            card = Ov020_FetchBoardCardEntry(&data_ov020_02282ec4, selection.player, selection.area, 0x100);
            sprintf(self->paths[i], data_ov020_0227f66c, card->cardId);
            self->taskIndex = i;
            self->battleActive = 1;
            self->step = 1;
            self->timer = 0;
        }
        break;
    }
    case 1:
        if (self->timer == 0x57) {
            Sound_PlayEffect(0x48, -1, 0, 1);
        }
        if (!Script_IsOpen(self->tasks[self->taskIndex])) {
            func_ov020_02272c94(&self->view);
            self->step = 2;
            self->timer = 0;
        }
        break;
    case 2:
        self->battleActive = 0;
        self->waiting = 0;
        self->sameZone = 0;
        self->recovery = 12;
        self->mode = 0;
        return 0;
    }
    self->timer += 1;
    return 1;
}
