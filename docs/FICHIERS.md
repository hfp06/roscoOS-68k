# Fichiers et programmes fournis

[← Retour à l'accueil](../README.md)

Noyau **0.16.1** — build `20261209_1834-337e78c1` — SUPPR corrigée dans le shell et
mini-edit ; BASIC **V4.2** (arithmétique corrigée, `LOCATE`, `TIMER`, `EDITPROG`,
104 fiches d'aide, `DEMO_BASIC.BAS`).

Tous les fichiers se copient **à la racine de la partition 1** de la carte SD.

## Noyau

| Fichier | Taille | md5 | Rôle |
|---|---|---|---|
| `ROSCODE1.bin` | 109 488 o | `5d1c01adc9f655daf37ebe943a771500` | Noyau roscoOS 0.16.1 — fichier de démarrage (SD, partition 1) |
| `roscoos400000.bin` | 109 488 o | `5d1c01adc9f655daf37ebe943a771500` | Même noyau, build dev lié à 0x400000 |

## Programmes

| Fichier | Taille | md5 | Rôle |
|---|---|---|---|
| `mbasic_rosco5m.bin` | 118 472 o | `e8a4e122f5b6caf57fda30d337c6b7b3` | BASIC V4.2 — `LOCATE`, `TIMER`, `EDITPROG`, 104 fiches (5 Mo) |
| `mbasic_rosco.bin` | 118 472 o | `69a523d26488907b5f6e4ff50e383ea0` | BASIC V4.2 (variante 1 Mo) |
| `DEMO_BASIC.BAS` | 2 979 o | — | Démonstration BASIC commentée, à charger par `LOAD` |
| `mini-edit5m.bin` | 7 928 o | `305505497e20270ee61bdea80e138cf7` | Éditeur de texte, SUPPR corrigée (5 Mo) |
| `mini-edit.bin` | 7 928 o | `40f58c9f336e6a64af41c7789839d5ad` | Éditeur de texte, SUPPR corrigée (1 Mo) |
| `hello.bin` | 1 286 o | `c926269e553108041b41e7bb62548a33` | Programme d'exemple minimal |
| `guess.bin` | 1 520 o | `62ee783ba40f14780d0a6e309add2764` | Jeu de devinette |
| `busy5m.bin` | 758 o | `a9ead8d0fe547b902336dae6a2adde59` | Tâche occupée — test multitâche (5 Mo) |
| `busy.bin` | 758 o | `113f6a02e75a97617c34c902fb70aa63` | Tâche occupée — test multitâche (1 Mo) |

## Programmes de test

| Fichier | Taille | md5 | Rôle |
|---|---|---|---|
| `cpuinfo.bin` | 1 330 o | `80c2e53c4ba322da0b8281a8d1c43900` | CPU et fréquence lus dans le SDB |
| `irqframe.bin` | 1 672 o | `5c82f7467a9abb64ead27fe8e9cff9b2` | Taille des frames d'exception selon le CPU |
| `test4_irq5m.bin` | 2 222 o | `8b4f64e376cd1d1990d4e17a714c95f7` | malloc/free concurrents (3 acteurs) |
| `sleepirq.bin` | 1 330 o | `a26abc05b26681023b99aee186b7c079` | Réveils / latence IRQ |
| `sleepprobe.bin` | 1 122 o | `ff91237a22e4eb4da7eba7dd27ea1ceb` | Calibration sleep/millis |

## Lancement

Depuis le shell : `run cpuinfo.bin`, `run irqframe.bin`, etc.

Voir [TESTING.md](TESTING.md) pour la procédure complète.
