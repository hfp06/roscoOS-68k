# Changelog — roscoOS/68k

Format : [Keep a Changelog](https://keepachangelog.com/fr/1.1.0/).

## BASIC V4.2 - 2026-12-09 (programme natif)

### Ajouté
- **`LOCATE ligne, colonne`** : positionnement du curseur (base 1, écran
  80 × 24), met à jour `POS`. Permet menus, tableaux et animations.
- **`TIMER`** : compteur du noyau, 100 unités par seconde (1 unité = 10 ms).
- **`EDITPROG`** : parcours du programme aux flèches (14 lignes par écran,
  ligne courante en vidéo inverse), `Entrée` pour modifier, `SUPP` pour
  supprimer (avec confirmation), `Q` ou `Ctrl+X` pour sortir, `DÉBUT`/`FIN`.
- **104 fiches d'aide** (`HELP CMD` et `CMD -h`) : commandes, maths, chaînes,
  utilitaires.
- **`DEMO_BASIC.BAS`** : démonstration commentée (calculs, chaînes, boucles,
  `DATA`/`READ`, animation `LOCATE`+`TIMER`, liste des fonctions).
- `docs/ROADMAP_BASIC.md` : ce qui reste à faire (ON ERROR, DEF PROC,
  fichiers de données, ELSEIF/CASE, `^`, INKEY$ étendu).

### Corrigé
- **Arithmétique en virgule fixe** : produits intermédiaires sur 64 bits
  (`fixed_core.h`). `10000*10`, `10000/10` et `SQR(4096)` étaient faux
  (débordement 32 bits) ; ils sont justes sur toute la plage, avec saturation
  à ±2 147 483,647 et arrondi au millième.
- **`LOG`, `LOG10`, `EXP`, `ATAN`** réécrits (`math_lib.h`) : réduction
  binaire + série, précision vérifiée sur 60 000 valeurs par fonction.
  `ATAN` était faux au-delà de |x| > 1.
- **Division entière** `__divsi3` par décalages (l'ancienne soustrayait en
  boucle, d'où la lenteur historique du calcul).
- **`SLEEP`** utilise l'horloge : `SLEEP 1` dure exactement 100 ticks.
- **Clavier lu directement au DUART** : le `trap #14` du firmware perdait
  l'ESC (`[2~` s'affichait dans la ligne) et ramenait SUPP (`0x7F`) à
  retour arrière (`0x08`).
- **Éditeur de ligne** : flèches, DÉBUT/FIN, INS, SUPP, insertion au milieu.
- **`kb_wait_char`** n'utilise plus `delay_ms(1)`, qui endormait la tâche
  pour 0 tick et figeait le BASIC.
- **`EDITPROG`** : le défilement ne sort plus du programme (ESC n'y quitte
  plus), une seule ligne reste en vidéo inverse, et un tampon logiciel de
  32 octets évite de perdre les séquences pendant le redessin.

### Binaire
- `mbasic_rosco.bin` (1 Mo) — 118 472 o, md5 `69a523d26488907b5f6e4ff50e383ea0`
- `mbasic_rosco5m.bin` (5 Mo) — 118 472 o, md5 `e8a4e122f5b6caf57fda30d337c6b7b3`

## [0.16.1] - 2026-12-09

### Corrigé
- **Touche SUPPR dans le shell et mini-edit** : `read_key` ramenait `0x7F`
  (DEL) à `0x08` (BS) ; elle renvoie désormais `KEY_DEL`, et les deux
  éditeurs suppriment le caractère **sous** le curseur.
- Documentation : `docs/ROADMAP_BASIC.md` ajouté, `docs/FICHIERS.md` mis à jour.

### Binaire
- `ROSCODE1.bin` / `roscoos400000.bin` — 109 488 o,
  md5 `5d1c01adc9f655daf37ebe943a771500`, build `20261209_1834-337e78c1`.

## BASIC V4.1 - 2026-12-04 (programme natif)

### Ajouté
- `DATE$` et `TIME$` : lecture de la RTC par l'API programmes v12
  (`get_datetime`), avec garde-fou `api->version` / `api->size` et repli sur
  l'horloge de compilation.

### Modifié
- Une seule lecture de l'horloge par instruction (cache invalidé dans
  `execute_single_line`).
- `SETTIME` / `SETDATE` neutralisées : réglage via roscoOS (`rtc set`).
- Aide et bandeau mis à jour.

### Binaire
- `mbasic_rosco.bin` (1 Mo) — 90 756 o, md5 `5bd383d81c8d76ae98234c23401a171a`
- `mbasic_rosco5m.bin` (5 Mo) — 90 756 o, md5 `89a5dd89849ae80345015cec3722074e`

## [0.16.0] - 2026-12-06

### Ajouté
- **`df`** : espace total, utilisé et libre de la carte (`fs_getfree()` sur
  `f_getfree`), avec séparateurs de milliers et total en Mo.
- **`md5 FICHIER...` / `md5 MOTIF`** : empreinte MD5 (RFC 1321) au format
  `md5sum`, pour vérifier une copie directement sur la machine.
- **`type -p [N] FICHIER`** : affichage page par page (22 lignes par défaut,
  `q` ou Échap pour quitter), sans toucher au chemin normal de `type`.
- **`rm -r DIR`** : suppression récursive d'un répertoire et de son contenu,
  avec refus explicite de la racine.
- **`ls` coloré** : répertoire bleu gras, `.bin` vert, `.sh` cyan ;
  `--color=never|auto|always`, `auto` par défaut (aucune couleur en redirection).
- **Aide par commande** : `help COMMANDE` (rôle, syntaxe, précision, exemples,
  « voir aussi ») et `COMMANDE -h` (résumé), renvois croisés entre pages ;
  pages détaillées pour `ls`/`dir`, `sh`/`proc` et `echo`.

### Corrigé
- `df` : `clusters × octets_par_cluster` débordait le 32 bits au-delà de ~4 Go
  (une carte 16 Go affichait 3,5 Go). Conversion en Ko avant multiplication.
- `md5` : priorité d'opérateurs dans `while ((n = read(...) > 0))`, qui ne
  hachait qu'un octet par lecture.
- `build.sh` vérifie désormais que l'empreinte `BUILD_ID` du binaire est bien la
  courante, et recompile `shell.o` sinon (`ver` pouvait afficher une empreinte périmée).

### Binaire
- `ROSCODE1.bin` / `roscoos400000.bin` — 109 552 o, md5 `d76551b25fe8aec975a275c4d7f719c0`,
  build `20261206_1739-b2a67c3a` ; validé sur MC68000 réel 16 MHz.

## [0.15.0] - 2026-12-06

### Ajouté
- **Scripts `.sh`** : `sh [-x] [-p] FICHIER.SH [args]`, `proc` (nom OS-9) et
  exécution directe d'un `FICHIER.SH` ; lignes `#` et lignes vides ignorées,
  CRLF/LF/CR acceptés ; imbrication jusqu'à 4 niveaux.
- **Paramètres `$0`-`$9`** : substitution textuelle avant exécution
  (`$0` = nom du script), stockage par profondeur d'imbrication.
- **`pause` / `pause N`** : attente d'une touche ou temporisation en secondes
  (`sched_task_sleep`, la tâche dort) ; option `-p` pour s'arrêter après chaque
  commande d'un script.
- **Couleurs ANSI** : `echo -c "BOLD RED" texte`, `echo -c bold+red texte`,
  `echo -n`, `color NOM` (défaut) et `color off` ; styles `bold`, `italic`,
  `underline`, `bright` ; 8 couleurs de base, vives (90-97) et 256 nommées
  (`orange pink purple gold lime teal`). Aucun code ANSI si la sortie est redirigée.
- **`-l` en attributs FAT** : ligne `total`, attributs `drw`/`-rw`/`-r-`, taille
  alignée à droite, date, nom (champ `fatt` ajouté à `fs_dirent_t`).

### Modifié
- **`ls`/`dir` en vraies colonnes** : largeur calculée par colonne, remplissage
  vertical, recherche du maximum de colonnes tenant en 78 caractères.
- **Lettres d'options alignées sur `ls(1)`** : `-t` = tri par date (récent d'abord),
  `-d` = le répertoire lui-même, `-S`/`-s` = tri par taille (gros d'abord),
  `-1` = une entrée par ligne ; `-a`/`-p`/`-F` acceptés sans effet.
  L'ancien tri par type reste disponible via `--sort=type`.

### Corrigé
- Espace parasite en fin de segment après un `>` ou un `&&`
  (`echo a && echo b` affichait « a » avec une espace, `echo x > f` écrivait « x »).
- Les noms de couleur `black` et `blue` étaient refusés (le préfixe « gras » `b`
  de l'ancienne syntaxe les avalait).

### Binaire
- `ROSCODE1.bin` / `roscoos400000.bin` — 93 004 o, md5 `e962608216e0e16a16d6a5237002b2ba`,
  build `20261206_1301-2d2badac` ; validé sur MC68000 réel 16 MHz et 68030 émulé.

## [0.14.0] - 2026-12-04

### Ajouté
- API programmes v12 (`include/api.h`, ajout en fin de struct) :
  - `unsigned long (*get_epoch)(void)` ;
  - `int (*get_datetime)(int*,int*,int*,int*,int*,int*)` : date et heure
    décomposées, retourne 1 si la RTC est valide, 0 en repli.
- Les programmes natifs peuvent lire la date et l'heure (base pour BASIC).

### Notes
- `API_VERSION` passe de 11 à 12 ; les programmes v11 restent compatibles
  (champs ajoutés à la fin de la structure).
- `time_seconds()` reste l'uptime depuis le boot, inchangé.

## [0.13.3] - 2026-12-04

### Corrigé
- Clavier : l'éditeur lit le DUART voie A directement (`SRA 0x00F00003`,
  `RHRA 0x00F00007`) au lieu de `getchar()` / `trap #14`, qui perdait parfois
  l'octet `ESC` des séquences fléchées (`[C`/`[D` insérés comme du texte).
- `&&` / `||` : shell compilé en `-O1` (`-O2` crashait sur vrai 68000) ;
  `dir`/`ls` signalent l'échec quand un motif ne correspond à rien.
- Passage de minuit : la date FAT avance (jour, mois, année bissextile).
- Driver RTC : échéance absolue 2 s, 50 ms par caractère, sortie si tampon plein.

### Connu
- Ligne de saisie > 80 colonnes : `Home` puis `End` peut dédoubler visuellement
  la première ligne (ticket #139, cosmétique).

## [0.13.0] - 2026-12-03

### Ajouté
- `ls` / `dir` : options d'affichage et de tri.
  - `-l` / `--long` : type, date, taille
  - `-C` : colonnes (comportement par défaut)
  - `--format=short|long|columns`
  - tri par nom (défaut), `-s` taille, `-t` type, `-d` date ;
    `--sort=name|size|type|date` ; `-r` pour inverser
  - `-h` / `--help`
- Tri sur un tableau d'indices (256 entrées) sans copier les structures.

### Notes
- Le shell réserve ~70 Ko de bss pour la liste ; le Heap 3 passe de ~602 à
  ~532 Ko.
- Au-delà de 256 entrées, la liste est limitée et le signale.

## v0.9.7-preempt — 2026-11-21

- Multitâche préemptif actif **au démarrage** (`g_preempt_enabled = 1`)
- Cycle de vie complet des tâches : création, sortie, `kill <tid>|all` ;
  piles rendues au heap, slots recyclés, `g_task_count` exact
- CPU et fréquence lus dans le **SDB** (0x41C) — plus de « MC68010 @ 12 MHz » codé en dur
- Frames d'exception des tâches IRQ : 6 octets (68000) ou 8 octets (68010/020/030),
  choisies au runtime selon le CPU
- Chaînage IRQ vers le vecteur **sauvegardé à l'init**, plus d'adresse 0xE009A8 codée en dur
- Validé sur firmware **Classic 2.42 d'origine**, à **10 MHz, 12 Mhz et 16 MHz** :
  lecture/écriture SD (`cp` de 75 608 o), tâches IRQ préemptives, malloc/free concurrents
- Connu : une carte SD lente peut faire échouer une grosse copie
  (`ecriture incomplete`, fichier destination vidé)


## [0.12.0] - 2026-12-03

### Ajouté
- `touch` met à jour la date d'un fichier existant (`f_utime()`,
  `FF_USE_CHMOD = 1`).
- `dir` / `ls` affichent aussi la date et l'heure des répertoires.
- `fs_utime()` dans `kernel/fs.c`.

### Notes
- Limites inchangées : la date ne franchit pas minuit sans re-synchronisation ;
  `cp` donne la date de la copie (pas de `cp -p`).

## [0.11.0] - 2026-12-03

### Ajouté
- Horodatage FAT des fichiers : `get_fattime()` alimenté par la RTC DS3231
  via le module noyau `kernel/rtc_time.c` (`FF_FS_NORTC = 0`).
- Affichage de la date et de l'heure dans `dir` / `ls`, au format
  `AAAA-MM-JJ HH:MM`, avant la taille.
- `fs_dirent_t` transporte `fdate`/`ftime` ; `fs_format_datetime()` les décode.

### Modifié
- La conversion epoch -> date civile n'est plus faite dans `get_fattime()` :
  elle était trop profonde dans la chaîne d'appel de `f_open()` et bloquait
  la machine. Elle est désormais faite une seule fois dans `time_set_epoch()`.

### Notes
- Repli sur la date de compilation si la RTC n'est pas réglée.
- Limite connue : la date stockée ne franchit pas minuit sans re-synchronisation.
- `touch` sur un fichier existant ne met pas encore à jour sa date
  (`FF_USE_CHMOD = 0`, donc pas de `f_utime()`).

## [Unreleased]

### Prévu
- Exemples BASIC (`samples/hello.bas`, `samples/fibonacci.bas`, ...)
- Support RTC DS3231 sur I2C
- Carte graphique dédiée (en conception)
- Publication des sources du kernel (v1.0)

## [1.0.0] - 2026-11-11

### Ajouté
- `ROSCODE1.bin` + `roscoos.bin` (71 940 o) — Kernel stable
- `mbasic_rosco.bin` + `mbasic_rosco5m.bin` (91 860 o) — BASIC V4.0
- `mini-edit.bin` + `mini-edit5m.bin` (7 924 o) — Éditeur
- `hello.bin` (1 286 o) — Hello World
- `guess.bin` (1 520 o) — Jeu de devinette
- `busy.bin` + `busy5m.bin` (758 o) — Test préemption CPU
- `rosco_m68k_even.rom` + `rosco_m68k_odd.rom` — ROMs modifiées (TRAP #13 SD)
- Documentation complète (README, philosophie OS-9, pièges)
- Screenshots démonstration
- `LICENSE` (MIT)

### Notes
- Kernel roscoOS/68k v0.9.4 stable (multitâche coopératif)
- Firmware ROSCO_M68K v2.42 modifié (TRAP #13 SD_READ_SECTOR / SD_WRITE_SECTOR)
- Les versions `5m` nécessitent l'extension mémoire 4 Mo
