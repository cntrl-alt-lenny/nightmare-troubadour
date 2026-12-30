#ifndef GAME_CARTRIDGE_STATE_H_
#define GAME_CARTRIDGE_STATE_H_

/* added to every ROM address in CARDi_ReadRom */
extern int (*gCardPulledOutCallback)(void);
extern int gCardEnabled;

#endif /* GAME_CARTRIDGE_STATE_H_ */
