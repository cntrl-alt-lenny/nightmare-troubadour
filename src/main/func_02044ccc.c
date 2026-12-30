typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 *unk0;
    u32 *unk4;
} CommandCursor;

void func_02044ccc(CommandCursor *cursor, int x, int y) {
    *cursor->unk0 = 0x25;
    *cursor->unk4 = (u16)x | ((u32)(u16)y << 16);
    cursor->unk0 = cursor->unk4 + 1;
    cursor->unk4 = cursor->unk0 + 1;
}
