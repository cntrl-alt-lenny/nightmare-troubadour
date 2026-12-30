/* region_sync: this region's own header
 * The file is opened directly in the slot. The block pointer
 * follows it at 0x44. Fields from unk4 keep the EUR suffixes. */
#ifndef GAME_SOUND_LOAD_H_
#define GAME_SOUND_LOAD_H_

#include "sound_entry.h"
#include "game/fs_file.h"

typedef struct SoundReadSlot {
    FsFile file;
    SoundBlock *unk4;
    void *unk8;
    int unkc;
    unsigned int unk10;
    int unk14;
    int unk18;
    unsigned short unk1c;
    short unk1e;
    unsigned short unk20;
    unsigned short unk22;
} SoundReadSlot; /* 0x64 */

/* The archive data immediately follows its 0x20-byte list entry. */
struct SoundBlock {
    char pad0[8];
    SoundReadSlot *unk8;
    int unkc;
    unsigned int unk10;
    int unk14;
    unsigned char unk18;
    signed char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    char pad1c[4];
};

typedef struct {
    SoundBlock *unk0;
    int unk4;
    unsigned short unk8;
    unsigned short unka;
    unsigned short unkc;
    unsigned short unke;
    short unk10;
    short unk12;
    SoundBlock *unk14[];
} BankWork;

extern SoundBlock *func_0202f580(unsigned int id);

/* Set up the block list, read slots and load requests. */
extern int Sound_LoadGroup(SoundLoadRequest *request, int groupNo, int flags);

#endif /* GAME_SOUND_LOAD_H_ */
