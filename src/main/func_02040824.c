typedef struct {
    unsigned int offset;
    unsigned char pad4[0xc];
} SndArcFatEntry;

typedef struct {
    unsigned char pad0[8];
    unsigned int count;
    SndArcFatEntry files[1];
} SndArcFat;

typedef struct {
    unsigned char pad0[0x80];
    SndArcFat *fat;
} SndArc;

extern SndArc *gSndArcCurrent;

unsigned int func_02040824(unsigned int file) {
    SndArcFat *fat = gSndArcCurrent->fat;

    if (file >= fat->count) {
        return 0;
    }
    return fat->files[file].offset;
}
