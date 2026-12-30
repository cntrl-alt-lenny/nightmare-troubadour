/* nitro/fs_archive.h — the descriptor of a file archive (FSArchive). Derived from this game's own
 * code, not copied from an external reference. `Fs_InitRomArchive` sets up the archive of the game
 * card: with a card it gets the ROM reader, without one a reader that fails and an archive function
 * for every command. */

#ifndef NITRO_FS_ARCHIVE_H_
#define NITRO_FS_ARCHIVE_H_

#include <nitro/os_thread_queue.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct FSArchive {
    unsigned int            name;         /* +0x00: packed */
    struct FSArchive *next;      /* +0x04: in the list of archives */
    struct FSArchive *prev;      /* +0x08 */
    OSThreadQueue  syncQueue;    /* +0x0c: waiting for the read of a synchronous command */
    OSThreadQueue  waitQueue;    /* +0x0e: blocked threads */
    volatile unsigned int           flags;        /* +0x10 */
    struct {
        void *unk14;
        void *pendingList;   /* +0x18 */
    };
    void          *mapBase;      /* +0x1c */
    void          *region1Ptr;   /* +0x20 */
    unsigned int            region1Size;  /* +0x24 */
    void          *region2Ptr;   /* +0x28 */
    unsigned int            region2Size;  /* +0x2c */
    unsigned int            fatOffset;    /* +0x30 */
    unsigned int            nameOffset;   /* +0x34 */
    void          *tableBuffer;  /* +0x38: 0 while the tables are not loaded */
    void          *callbackA;    /* +0x3c */
    void          *callbackB;    /* +0x40 */
    void          *callbackC;    /* +0x44 */
    void          *procHandler;  /* +0x48 */
    int            modeBits;     /* +0x4c */
} FSArchive;                     /* 0x50 (80) bytes */

#ifdef __cplusplus
}
#endif

#endif /* NITRO_FS_ARCHIVE_H_ */
