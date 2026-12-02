# roscoOS/68k

Petit système d'exploitation multitâche d'inspiration OS-9 pour la carte
**ROSCO_M68K Classic** (MC68000 / MC68010), écrit en C et en assembleur 68k.

[![Dernière version](https://img.shields.io/github/v/release/hfp06/roscoOS-68k?label=version)](https://github.com/hfp06/roscoOS-68k/releases/latest)

![roscoOS au démarrage](docs/images/roscoos_1.png)
 
## Téléchargement

- **Version 0.10.0** — [page des sorties (Releases)](https://github.com/hfp06/roscoOS-68k/releases/latest)
- Fichier : `ROSCODE1.bin` — 82 608 octets
- md5 : `676eee1588d54d056aa89fdb8ae1048d`
- Build : `20261123_2026-90147b55`

## Fonctionnalités

- **Multitâche préemptif** piloté par le tick 100 Hz du DUART, plus un ordonnanceur coopératif
- Cycle de vie complet des tâches : création, sortie, `kill <tid>|all` ; piles rendues au heap, slots recyclés
- Shell : historique, alias, redirections (`>` `>>`), chaînage `;`, exécution en arrière-plan
- **FatFs sur carte SD** : lecture **et** écriture
- Modèle de CPU et fréquence lus dans le SDB du firmware — aucune valeur codée en dur
- Fonctionne sur un firmware **Classic 2.42 d'origine** : aucune modification des ROMs
- **RTC DS3231** via Arduino Pro Mini (voie B du DUART, 115200 bauds) : `rtc`, `rtc sync`, `rtc set`, recalage au démarrage
- Programmes natifs : BASIC V4.0, mini-edit, hello, guess, busy, programmes de test

## Configuration requise

| | |
|---|---|
| RAM | **5 Mo recommandé** (4 Mo minimum — le noyau est linké à 0x400000) |
| CPU | MC68000 ou MC68010, validés à 10, 12 et 16 MHz |
| Firmware | ROSCO_M68K **Classic 2.42, d'origine** — ne pas modifier les ROMs |
| Stockage | carte SD, partition 1 (FAT) |

## Démarrage rapide

1. Télécharger la dernière version.
2. **Sauvegarder sa carte SD.**
3. Copier `ROSCODE1.bin` à la racine de la partition 1 (en gardant une copie de l'ancien fichier de démarrage).
4. Copier les programmes souhaités (`mbasic_rosco5m.bin`, `mini-edit5m.bin`, …) à la racine.
5. Redémarrer. La bannière affiche le vrai CPU et sa fréquence, ex. `MC68000 @ 16.0 MHz`.

Puis dans le shell : `help`, `ver`, `mem`, `ps`.

## Nouveautés 0.10.0

- **RTC DS3231** intégré : `rtc`, `rtc sync`, `rtc set`, recalage automatique au démarrage
- **Version et empreinte de build** : `ver` affiche la version et un identifiant date + hash des sources
- **Plongeurs** : `dir`/`ls` et `type`/`cat` acceptent plusieurs arguments
- **Nouvelles commandes** : `touch` (création sans écrasement), `wc` (lignes / mots / octets, avec total)
- **Correction** : `rm` n'annonce plus « 1 fichier supprimé » quand le fichier n'existe pas
- **Non inclus** : `&&` et `||`

## Documentation

| Document | Contenu |
|---|---|
| [docs/FICHIERS.md](docs/FICHIERS.md) | Liste des binaires et programmes fournis |
| [docs/RTC.md](docs/RTC.md) | Module RTC DS3231 : matériel, câblage, protocole, dépannage |
| [docs/TESTING.md](docs/TESTING.md) | Procédure de test et sorties attendues |
| [docs/EMULATEUR_68030.md](docs/EMULATEUR_68030.md) | Valider roscoOS sur un 68030 émulé |
| [CHANGELOG.md](CHANGELOG.md) | Historique des versions |

## Problèmes connus

- Une carte SD lente ou bon marché peut faire échouer une grosse copie avec
  `Erreur: ecriture incomplete` et **vider le fichier de destination**.
  La lecture n'est pas affectée.
- Les cartes **1 Mo** ne sont pas encore supportées (plan mémoire).
- Le support des frames d'exception 68020/68030 est implémenté mais **pas encore testé sur matériel réel** ;
  la version 0.9.11 a été validée sur 68030 **émulé**, la 0.10.0 reste à y revalider.

## Licence

MIT — voir [LICENCE](LICENCE).

Le code source n'est pas distribué dans ce dépôt.
