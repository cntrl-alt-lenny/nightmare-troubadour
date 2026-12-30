typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundEntry SoundEntry;

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

typedef struct {
    char pad0[0xb8];
} TextState;

typedef struct {
    char pad0[0x34];
    void (*unk34)(int kind);
    char pad38[4];
    void (*unk3c)(void);
    char pad40[0x34];
    TextState textState;
    u32 unk12c_0 : 19;
    u32 hurry : 1;
    u32 waitsForKey : 1;
    u32 unk12c_21 : 11;
} Story;

extern Unk02094c60 data_02094c60;
extern Story data_ov000_0225cf5c;

extern u32 Touch_IsPressed(void);
extern u32 Text_IsFull(TextState *text);
extern int Text_IsFinished(TextState *text);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov000_021c0a04(void) {
    Story *story = &data_ov000_0225cf5c;
    TextState *text;

    if (!(data_02094c60.unk44 & 1) && !Touch_IsPressed()) {
        return;
    }
    text = &story->textState;
    if (story->waitsForKey && !story->hurry) {
        if (Text_IsFull(text) || Text_IsFinished(text)) {
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }
    }
    story->hurry = 1;
    if (Text_IsFinished(&story->textState)) {
        story->waitsForKey = 0;
    }
}
