# Fichiers et programmes fournis

[← Retour à l'accueil](../README.md)

Noyau **0.12.0** — build `20261203_1947-3796def3` — horodatage FAT, dates dans `dir`,
`touch` horodaté.

Tous les fichiers se copient **à la racine de la partition 1** de la carte SD.

## Noyau

| Fichier | Taille | md5 | Rôle |
|---|---|---|---|
| `ROSCODE1.bin` | 84 448 o | `2c4399a8287454895af390835d30b8e7` | Noyau roscoOS 0.12.0 — fichier de démarrage (SD, partition 1) |
| `roscoos400000.bin` | 84 448 o | `2c4399a8287454895af390835d30b8e7` | Même noyau, build dev lié à 0x400000 |

## Programmes

| Fichier | Taille | md5 | Rôle |
|---|---|---|---|
| `mbasic_rosco5m.bin` | 91 860 o | `2f91c42de381e5f72a88f6e10949863b` | BASIC V4.0 (5 Mo) |
| `mbasic_rosco.bin` | 91 860 o | `0e04301aa197c68649a62321353b6e71` | BASIC V4.0 (variante 1 Mo, limitée) |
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
