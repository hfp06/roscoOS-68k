# Validation 68030 (émulation)

[← Retour à l'accueil](../README.md)

![Boot roscoOS sur 68030](captures/roscoos_68030_5M_20261122.png)

> Validation réalisée avec la version **0.9.7** (77 168 o). À refaire avec la 0.10.0.

## Détail des résultats

Le binaire `roscoos400000.bin` est inchangé (77 168 o, md5 0daeba85).
Cette mise à jour documente la validation du chemin des frames d'exception
8 octets sur MC68030 émulé.

Configuration :
- rosco-emulator (fork maarten-boot, MAME 0.289 slim)
- `./rosco rosco_m68k_030 -bios v242 -ram 5m -hard1 sd.img`
- firmware 2.42 stock, 5 Mo de RAM, SD FAT16 avec `/ROSCODE1.BIN`

Résultats :
- `MC68030 CPU @ 45.7MHz with 5242880 bytes RAM`
  (45,7 MHz = calibration Musashi ~2x ; le CPU émulé est à 20 MHz)
- SD v2 partition 1 : `Loading "/ROSCODE1.BIN" ... Loaded 77168 bytes`
- roscoOS : `MC68030 @ 45.7 MHz`, `RAM : 5120 Ko`, `Heap : 1632 Ko`, `SD : OK`
- `irqframe` : `SDB word = 0x6006FA94`, `model=3 -> frame 8 octets`,
  `reveils=3`, `dt=1600 ms`, `OK`, code=0
- après le test : `ps` = main seule (`g_task_count=1`), `mem` used=0/errors=0

![Capture](https://raw.githubusercontent.com/hfp06/roscoOS-68k/main/docs/captures/roscoos_68030_5M_20261122.png)

**English summary:** roscoOS 0.9.7-CHAIN validated on an emulated MC68030
with 5 MB RAM (rosco-emulator, firmware 2.42). 8-byte exception frame path OK.
Binary unchanged. #121 closed.
