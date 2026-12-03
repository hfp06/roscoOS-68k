# Fichiers et programmes fournis

[← Retour à l'accueil](../README.md)

Tous les fichiers se copient **à la racine de la partition 1** de la carte SD.

## Noyau

| Fichier | Rôle |
|---|---|
| `ROSCODE1.bin` | Noyau roscoOS (fichier de démarrage). 83 872 octets, md5 `151aca3b6efb63f56fcdc6ef660d7a20` |

## Programmes

| Fichier | Rôle |
|---|---|
| `mbasic_rosco5m.bin` | BASIC V4.0 |
| `mini-edit5m.bin` | Éditeur de texte |
| `hello.bin` | Programme d'exemple minimal |
| `guess.bin` | Jeu de devinette |
| `busy5m.bin` | Tâche occupée (test multitâche) |

## Programmes de test

| Fichier | Rôle |
|---|---|
| `cpuinfo.bin` | Affiche le CPU et la fréquence lus dans le SDB |
| `irqframe.bin` | Vérifie la taille des frames d'exception |
| `test4_irq5m.bin` | Test d'irruptions / ordonnanceur |
| `sleepirq.bin`, `sleepprobe.bin` | Mesure des réveils et de la latence |

Les binaires de test sont rangés dans `binaires/` du dépôt ; sur la carte SD,
copie-les à la racine.

## Lancement

Depuis le shell : `run cpuinfo.bin`, `run irqframe.bin`, etc.
Voir [TESTING.md](TESTING.md) pour la procédure complète.
