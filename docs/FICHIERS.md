# Fichiers et programmes fournis

[← Retour à l'accueil](../README.md)

Tous les fichiers se copient **à la racine de la partition 1** de la carte SD.

## Noyau

| Fichier | Rôle |
|---|---|
| `ROSCODE1.bin` | Noyau roscoOS (fichier de démarrage). 82 608 octets, md5 `676eee1588d54d056aa89fdb8ae1048d` |

## Programmes

| Fichier | Rôle | Emplacement dans le dépôt |
|---|---|---|
| `mbasic_rosco5m.bin` | BASIC V4.0 | `binaires/` |
| `mini-edit5m.bin` | Éditeur de texte | `binaires/` |
| `hello.bin` | Programme d'exemple minimal | `binaires/` |
| `guess.bin` | Jeu de devinette | `binaires/` |
| `busy5m.bin` | Tâche occupée (test multitâche) | `binaires/` |

## Programmes de test

| Fichier | Rôle | Emplacement dans le dépôt |
|---|---|---|
| `cpuinfo.bin` | Affiche le CPU et la fréquence lus dans le SDB | `binaires/` |
| `irqframe.bin` | Vérifie la taille des frames d'exception | `binaires/` |
| `test4_irq5m.bin` | Test d'irruptions / ordonnanceur | `binaires/` |
| `sleepirq.bin`, `sleepprobe.bin` | Mesure des réveils et de la latence | `binaires/` |

## Lancement

Depuis le shell : `run cpuinfo.bin`, `run irqframe.bin`, etc.
Voir [TESTING.md](TESTING.md) pour la procédure complète.
