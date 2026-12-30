typedef unsigned short u16;

typedef struct SoundStreamCursor {
    unsigned char pad0[6];
    u16 unk6;
    unsigned char pad8[8];
    u16 unk10;
    unsigned char pad12[0xa];
    u16 unk1c;
} SoundStreamCursor;

void Sound_ResetStreamBlockFill(SoundStreamCursor *cursor) {
    cursor->unk6 = 0;
    cursor->unk10 = cursor->unk1c = 0;
}
