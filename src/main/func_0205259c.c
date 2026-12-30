typedef struct CardRomReader {
    void (*read)(struct CardRomReader *request);
} CardRomReader;

extern CardRomReader gCardRomReader;
extern int CARDi_ReadFromCache(CardRomReader *request);
extern void func_02052990(void);

void func_0205259c(void) {
    CardRomReader *request = &gCardRomReader;

    if (CARDi_ReadFromCache(request)) {
        request->read(request);
    }
    func_02052990();
}
