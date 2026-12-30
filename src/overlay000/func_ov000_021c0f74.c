typedef struct {
    char pad0[0x34];
    void (*unk34)(int kind);
    char pad38[4];
    void (*unk3c)(void);
} Story;

extern Story data_ov000_0225cf5c;

void func_ov000_021c0f74(void) {
    Story *story = &data_ov000_0225cf5c;

    if (story->unk3c == 0) {
        return;
    }
    story->unk3c();
}
