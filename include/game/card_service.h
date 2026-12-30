/* game/card_service.h: the game card's reader (CARD_...): reading the ROM and the backup memory.
 *
 * One operation runs at a time. Callers take the card first with CARDi_LockResource. The backup
 * memory is reached through the other processor, which reads a CardRequest. Offsets are from this
 * game's code, the names are ours. */
#ifndef GAME_CARD_SERVICE_H_
#define GAME_CARD_SERVICE_H_

#include <nitro/os_thread_queue.h>
#include <nitro/os_thread.h>

/* CardService.flags */
enum {
    CARD_FLAG_INITIALIZED = 1,
    CARD_FLAG_SETUP_BEGUN = 2,
    CARD_FLAG_BUSY = 4,
    CARD_FLAG_TASK_SET = 8,
    CARD_FLAG_REQUEST_SENT = 0x20,  /* until the other processor answers */
    CARD_FLAG_CANCELLED = 0x40
};

/* CardService.resource */
enum {
    CARD_RESOURCE_NONE,
    CARD_RESOURCE_ROM,          /* CARD_LockRom */
    CARD_RESOURCE_BACKUP        /* Cartridge_LockBackup */
};

#define CARD_NO_HOLDER (-3)

/* Read by the other processor. */
typedef struct {
    int result;                 /* 0x00: 0 is success */
    char unk04[0x8];
    unsigned int source;        /* 0x0c */
    unsigned int dest;          /* 0x10 */
    unsigned int size;          /* 0x14 */
    char unk18[0x48];
} CardRequest;

typedef struct CardService {
    CardRequest *request;
    int unk04;
    volatile int holderId;      /* 0x08: lock number, or CARD_NO_HOLDER */
    volatile int lockDepth;     /* 0x0c: how often the holder has locked it */
    OSThreadQueue lockQueue;    /* 0x10 */
    int resource;               /* 0x14: CARD_RESOURCE_... */
    unsigned int source;        /* 0x18: these three move on while data is copied */
    unsigned int dest;          /* 0x1c */
    unsigned int remaining;     /* 0x20 */
    int dma;                    /* 0x24: above 3 or negative: not used */
    void (*callback)(void *arg); /* 0x28 */
    void *callbackArg;          /* 0x2c */
    void (*task)(struct CardService *service); /* 0x30: what the thread runs next */
    volatile unsigned int flags; /* 0x34: CARD_FLAG_... */
    unsigned int taskPriority;  /* 0x38 */
    OSThread taskThread;        /* 0x3c */
    OSThread *requestThread;    /* 0xd0: woken by the other processor's answer */
    OSThreadQueue busyQueue;    /* 0xd4: waiting until CARD_FLAG_BUSY is off */
    char unkd6[0xa];
    unsigned char buffer[0x100]; /* 0xe0 */
} CardService;

typedef struct CardRomReader {
    void (*read)(struct CardRomReader *reader);
    unsigned int ctrl;
    unsigned int cachedAddress;
    unsigned char unk0c[0x14];
    union {
        unsigned int words[0x80];
        unsigned char bytes[0x200];
    } cache;
} CardRomReader;

extern CardRomReader gCardRomReader;
extern CardService gCartridgeState;

void CARDi_OnFifoRecv(int tag, int data, int flag); /* flag: bit 5 of the FIFO word */
void CARDi_LockResource(int lockId, int resource);
void CARDi_UnlockResource(int lockId, int resource);
void CARD_Enable(int enabled);
void CARD_InitPulledOutCallback(void);

extern void CARD_CheckEnabled(void);
extern void CARD_Init(void);
extern void CARD_LockRom(unsigned short lockId);
extern void CARD_UnlockRom(unsigned short lockId);
extern void CARDi_PulledOutCallback(int tag, unsigned int data, int flag);
extern void CARDi_ReadCard(CardRomReader *req);
extern int CARDi_ReadFromCache(CardRomReader *request);
extern void CARDi_ReadRom(unsigned int dma, unsigned int source, void *dest, unsigned int length,
    void (*callback)(void *argument), void *argument, int async);
extern void CARDi_SetCardDma(void);
extern void CARDi_SetRomOp(unsigned int cmd, unsigned int arg);
extern int CARDi_WaitAsync(void);

#endif /* GAME_CARD_SERVICE_H_ */
