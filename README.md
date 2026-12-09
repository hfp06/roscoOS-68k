# roscoOS/68k — Un OS simple et puissant pour ROSCO_m68k

[![Statut](https://img.shields.io/badge/Statut-En_d%C3%A9veloppement-orange)](https://github.com/hfp06/roscoOS-68k/commits/main)
[![Plateforme](https://img.shields.io/badge/Plateforme-ROSCO__m68k-blue)](https://github.com/rosco-m68k/rosco_m68k)
[![Langage](https://img.shields.io/badge/Langage-C_|_ASM-lightgrey)](https://github.com/hfp06/roscoOS-68k/search?l=c)
[![Licence](https://img.shields.io/badge/Licence-MIT-green)](https://github.com/hfp06/roscoOS-68k/blob/main/LICENCE)

**roscoOS** est un système d'exploitation natif, multitâche d'inspiration OS-9, en cours de développement, écrit en C et en assembleur (MC68000 / MC68010 / MC68020 / MC68030), destiné à la plateforme **ROSCO_m68k (v2.42)**.

Ce projet vise à explorer les entrailles du Motorola 68000 et à fournir un environnement fonctionnel pour les passionnés de retrocomputing et d'OSDev. Que vous vouliez lancer des binaires ou explorer le code source, ce projet est pour vous.

## ✨ Fonctionnalités clés

*   🖥️ **Bare Metal :** Exécution directe sur matériel (MC68010/68000/68020/68030).
*   💾 **Support de stockage :** Gestion de carte SD avec système de fichiers FAT (FAT16/FAT32).
*   🧠 **Multitâche :** Gestionnaire de processus simple.
*   🛠️ **Outils inclus :** Interpréteur BASIC, éditeur de texte, interpréteur de commandes (shell).
*   🧮 **BASIC V4.2 :** 104 fiches d'aide (`HELP CMD`), `LOCATE` et `TIMER`,
    éditeur de programme `EDITPROG`, arithmétique virgule fixe corrigée
    (`SQR`, `LOG`, `EXP`, `ATAN`…), démonstration fournie (`DEMO_BASIC.BAS`).
*   📜 **Binaire Compatible :** Avec la gestion des fichiers, ex : BASIC (mbasic_rosco5m.bin)
    
![roscoOS au démarrage](docs/images/roscoOS_V0-15-0.jpg)

https://github.com/user-attachments/assets/6e1a9f9b-3b92-4d29-a746-6207dea20eee

Découvrez **roscoOS** : Un OS 68k fait maison avec BASIC, FAT et inspiration OS-9 !"
"Après 6 mois de développement en C et Assembleur, je suis fier de partager l'avancement de roscoOS pour le ROSCO_m68k. Au programme : support FAT32, un shell, un éditeur de texte, un interpréteur BASIC, et le support du multitâche. C'est un projet passionné pour tous ceux qui aiment mettre les mains dans le 68000. N'hésitez pas à jeter un œil au code, à tester les binaires ou à me donner vos retours !


## Téléchargement

- **Version 0.16.1** — [page des sorties (Releases)](https://github.com/hfp06/roscoOS-68k/releases/latest)
- Fichier : `ROSCODE1.bin` — 109 488 octets
- md5 : `5d1c01adc9f655daf37ebe943a771500`
- Build : `20261209_1834-337e78c1`
- BASIC **V4.2** : `mbasic_rosco5m.bin` — 118 472 o,
  md5 `e8a4e122f5b6caf57fda30d337c6b7b3`
- Démonstration BASIC : `DEMO_BASIC.BAS` (à charger par `LOAD`)
- Ce qui reste à faire dans le BASIC : [docs/ROADMAP_BASIC.md](docs/ROADMAP_BASIC.md)

## Fonctionnalités

- **Multitâche préemptif** piloté par le tick 100 Hz du DUART, plus un ordonnanceur coopératif
- Cycle de vie complet des tâches : création, sortie, `kill <tid>|all` ; piles rendues au heap, slots recyclés
- Shell : historique, alias, redirections (`>` `>>`), chaînage `;`, exécution en arrière-plan
- **FatFs sur carte SD** : lecture **et** écriture
- Modèle de CPU et fréquence lus dans le SDB du firmware — aucune valeur codée en dur
- Fonctionne sur un firmware **Classic 2.42 d'origine** : aucune modification des ROMs
- **RTC DS3231** via Arduino Pro Mini (voie B du DUART, 115200 bauds) :
  `rtc`, `rtc sync`, `rtc set`, recalage automatique au démarrage
- Programmes natifs : BASIC V4.1, mini-edit, hello, guess, busy, programmes de test

## Configuration requise

| Élément | Valeur |
|---|---|
| RAM | 5 Mo recommandé (4 Mo minimum — le noyau est linké à 0x400000) |
| Processeur | MC68000 ou MC68010, validés à 10, 12 et 16 MHz |
| Micrologiciel | ROSCO_M68K **Classic 2.42, d'origine** — ne pas modifier les ROMs |
| Stockage | carte SD, partition 1 (FAT) |

## Démarrage rapide

1. Télécharger la dernière version.
2. **Sauvegarder sa carte SD.**
3. Copier `ROSCODE1.bin` à la racine de la partition 1 (en gardant une copie de l'ancien fichier de démarrage).
4. Copier les programmes souhaités (`mbasic_rosco5m.bin`, `mini-edit5m.bin`, …) à la racine.
5. Redémarrer. La bannière affiche le vrai CPU et sa fréquence, ex. `MC68000 @ 16.0 MHz`.

Puis dans le shell : `help`, `ver`, `mem`, `ps`.

## Nouveautés 0.16.0

- **`ls` coloré** : répertoire bleu gras, `.bin` vert, `.sh` cyan — et rien d'autre, pour rester lisible ; `--color=never|auto|always`
- **`df`** : espace total / utilisé / libre, en Ko et Mo, avec séparateurs de milliers
- **`md5 FICHIER...`** : empreinte identique à `md5sum`, pour vérifier une copie **sans passer par le PC** (≈ 7 s pour 106 Ko sur un 68000 à 16 MHz)
- **`type -p FICHIER`** : lecture page par page (22 lignes), `q` pour quitter
- **`rm -r DIR`** : supprime un répertoire et son contenu, avec refus de la racine
- **Aide par commande** : `help COMMANDE` (détail et exemples) et `COMMANDE -h` (résumé)
- Corrections : débordement 32 bits de `df` sur carte > 4 Go, empreinte `Build` périmée, priorité d'opérateurs dans la lecture des fichiers

## Nouveautés 0.15.0

- **`ls` / `dir` refaits** : colonnes calculées par colonne (repli vertical, 78 caractères max)
- **Options de `ls` / `dir`** : `-l`, `-C`, `-1`, `-t`, `-S`/`-s`, `-d`, `-r`, `--sort=`, `--format=`, `--help`
- **Scripts `.sh`** : `sh [-x] [-p] FICHIER.SH`, `proc`, exécution directe, `#` commentaires, `$0`-`$9`
- **`pause` / `pause N`** et mode pas à pas `-p`
- **Couleurs ANSI** pour `echo` et `color` (styles, couleurs vives, 256)
- Inclus depuis la 0.14.0 : API programmes v12 (`get_datetime`), RTC DS3231, horodatage FAT, `touch`, `wc`

- **API programmes v12** : `get_datetime()` et `get_epoch()` — les programmes natifs peuvent lire la date et l'heure de la RTC
- **Clavier** : lecture directe du DUART, flèches et Suppr fiables ; `&&`/`||` corrigés ; date FAT qui franchit minuit
- **`ls` / `dir` en colonnes** : largeur calculée par colonne, comme `ls` sous Linux ; un nom long n'impose plus une seule colonne à toute la liste
- **Lettres alignées sur `ls(1)`** : `-l` détail, `-C` colonnes, `-1` une par ligne, `-t` date (récent d'abord), `-S`/`-s` taille (gros d'abord), `-d` le répertoire lui-même, `-r` inverse
- **`-l` en attributs** : `total`, attributs FAT (`drw`, `-rw`, `-r-`), taille alignée, date, nom — jamais de faux droits `rwx`
- **Scripts `.sh`** : `sh`/`proc`/`FICHIER.SH`, `-x` (trace), `-p` (arrêt après chaque commande), `$0`-`$9`
- **Temporisations** : `pause` (une touche) et `pause N` (secondes), sans bloquer les autres tâches
- **Couleurs** : `echo -c "BOLD RED" texte`, `echo -n`, `color NOM|off` ; styles, 8 couleurs, vives et 256 nommées ; aucun code ANSI quand la sortie est redirigée
- **`touch` horodaté** : met à jour la date d'un fichier existant (`f_utime`)
- **Dates des répertoires** : `dir` et `ls` affichent aussi la date des dossiers
- **Horodatage FAT** : les fichiers créés portent la date et l'heure de la RTC ; `dir` et `ls` affichent `AAAA-MM-JJ HH:MM`
- **RTC DS3231** intégré : `rtc`, `rtc sync`, `rtc set`, recalage automatique au démarrage
- **Version et empreinte de build** : `ver` affiche la version et un identifiant date + hash des sources
- **Plongeurs** : `dir`/`ls` et `type`/`cat` acceptent plusieurs arguments
- **Nouvelles commandes** : `touch` (création sans écrasement), `wc` (lignes / mots / octets, avec total)
- **Correction** : `rm` n'annonce plus « 1 fichier supprimé » quand le fichier n'existe pas
- **Inclus** : `&&` et `||`

## Documentation

| Document | Contenu |
|---|---|
| [docs/FICHIERS.md](docs/FICHIERS.md) | Liste des binaires et programmes fournis |
| [docs/MULTITACHE.md](docs/MULTITACHE.md) | Validation sur 68030 émulé (0.9.7) |
| [docs/RTC.md](docs/RTC.md) | Module RTC DS3231 : matériel, câblage, protocole, dépannage |
| [docs/TESTING.md](docs/TESTING.md) | Procédure de test et sorties attendues |
| [CHANGELOG.md](CHANGELOG.md) | Historique des versions |

## Problèmes connus

- Une carte SD lente ou bon marché peut faire échouer une grosse copie avec
  `Erreur: ecriture incomplete` et **vider le fichier de destination**.
  La lecture n'est pas affectée.
- Les cartes **1 Mo** ne sont pas encore supportées (plan mémoire).
- Le support des frames d'exception 68020/68030 est implémenté mais **pas encore testé sur matériel réel** ;
  la version 0.15.0 a été rejouée sur 68030 **émulé** pendant le développement.

## Licence

MIT — voir [LICENSE](LICENSE).

Le code source n'est pas distribué dans ce dépôt.
