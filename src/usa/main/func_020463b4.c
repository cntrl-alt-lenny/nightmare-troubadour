typedef struct {
    unsigned char *unk0;
    unsigned int *unk4;
    unsigned char *unk8;
    int unkc;
    int unk10;
} ByteStream;

int func_020463b4(ByteStream *s) {
    if (s->unk8 == s->unk0) {
        return 0;
    }
    switch ((unsigned int)s->unk0 & 3) {
    case 0:
        return s->unk0 - s->unk8;
    case 1:
        *s->unk0++ = 0;
    case 2:
        *s->unk0++ = 0;
    case 3:
        *s->unk0++ = 0;
    }
    if (s->unk10 != 0) {
        *s->unk4++ = 0;
        s->unk10 = 0;
    }
    s->unk0 = (unsigned char *)s->unk4;
    return s->unk0 - s->unk8;
}
