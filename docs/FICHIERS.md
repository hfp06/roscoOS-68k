# Fichiers et programmes fournis

[← Retour à l'accueil](../README.md)

Noyau **0.15.0** — build `20261206_1301-2d2badac` — shell refait : `ls` en colonnes,
lettres `ls(1)`, `-l` en attributs, scripts `.sh`, pauses, couleurs.

Tous les fichiers se copient **à la racine de la partition 1** de la carte SD.

## Noyau

| Fichier | Taille | md5 | Rôle |
|---|---|---|---|
| `ROSCODE1.bin` | 93 004 o | `e962608216e0e16a16d6a5237002b2ba` | Noyau roscoOS 0.15.0 — fichier de démarrage (SD, partition 1) |
| `roscoos400000.bin` | 93 004 o | `e962608216e0e16a16d6a5237002b2ba` | Même noyau, build dev lié à 0x400000 |

## Programmes

| Fichier | Taille | md5 | Rôle |
|---|---|---|---|
| `mbasic_rosco5m.bin` | 90 756 o | `89a5dd89849ae80345015cec3722074e` | BASIC V4.1 — DATE$/TIME$ (5 Mo) |
| `mbasic_rosco.bin` | 90 756 o | `5bd383d81c8d76ae98234c23401a171a` | BASIC V4.1 — DATE$/TIME$ (variante 1 Mo) |
| `mini-edit5m.bin` | 7 924 o | `0f976193b27173e75e2493d5e6b9dce4` | Éditeur de texte (5 Mo) |
| `mini-edit.bin` | 7 924 o | `2794f7f371abcc950bd0d1f8c964b6f0` | Éditeur de texte (1 Mo) |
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
