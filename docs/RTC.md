## roscoOS/68k v0.10.0

### Nouveautés
- Horloge temps réel DS3231 via Arduino Pro Mini (voie B du DUART, 115200) :
  commandes `rtc`, `rtc sync`, `rtc set`, recalage automatique au démarrage.
  Documentation : `docs/RTC.md`
- Version et empreinte de build : `ver` affiche la version et un identifiant
  date + hash des sources ; la bannière affiche la version.
- `touch` (création sans écrasement) et `wc` (lignes / mots / octets, avec total).

### Corrections
- `rm` n'annonce plus « 1 fichier supprimé » quand le fichier n'existe pas.

### Divers
- `dir` / `ls` et `type` / `cat` acceptent plusieurs arguments.
- `&&` et `||` ne sont pas inclus dans cette version.

### Binaire
- `ROSCODE1.bin` = 82 608 octets
- md5 = 676eee1588d54d056aa89fdb8ae1048d


# Module RTC DS3231


<img width="735" height="674" alt="rtc7" src="https://github.com/user-attachments/assets/003018d5-5a80-4d41-984a-97007e4675da" />

<img width="4000" height="3000" alt="rtc4" src="https://github.com/user-attachments/assets/bd4184b7-c475-4f7f-8100-0b14c4497c7b" />


| | |
|---|---|
| Projet | roscoOS/68k |
| Depuis | version 0.9.9 |
| Cible | ROSCO_M68K Classic v2 (XR68C681), MC68000 16 MHz, 5 Mo |

## 1. Principe

| Élément | Rôle |
|---|---|
| DS3231 | horloge temps réel + pile CR2032 |
| Arduino Pro Mini 5 V / 16 MHz | pont UART ↔ I²C |
| J2 (voie B du DUART) | liaison série texte, 115200 8N1 |

roscoOS n'échange que du texte : aucun pilote I²C dans l'OS.

## 2. Matériel

| Élément | Détail |
|---|---|
| Module RTC | DS3231 avec pile CR2032 |
| Microcontrôleur | Arduino Pro Mini 5 V / 16 MHz (ATmega328P) |
| Liaison | 4 fils Dupont |
| Alimentation | +5 V (support micro SD ou J2), GND commun |
| Pull-up I²C | déjà sur le module |

## 3. Câblage

### 3.1 J2 ↔ Arduino 5 V

| J2 | Arduino | Support micro SD |
|---|---|---|
| GND | GND | |
| — | VCC | VCC |
| Flèche entrante (RX) | TXO | |
| Flèche sortante (TX) | RXI | |

### 3.2 Arduino 5 V ↔ DS3231

| DS3231 | Arduino |
|---|---|
| GND | GND |
| VCC | VCC |
| SDA | A4 |
| SCL | A5 |

### 3.3 Photos

| Fichier | Sujet |
|---|---|
| `images/rtc1.jpg` | Module DS3231 (avec pile) |
| `images/rtc2.jpg` | Arduino Pro Mini 5 V / 16 MHz |
| `images/rtc3.jpg` | Connexion Arduino |
| `images/rtc4.jpg` | Câblage sur J2 |
| `images/rtc5.jpg` | Câblage I²C (A4/A5) |
| `images/rtc6.jpg` | Connexion DS3231 |
| `images/rtc7.jpg` | roscoOS |

## 4. Alimentation

| Paramètre | Valeur |
|---|---|
| Tension mesurée sur J2 | 4,8 V |
| Seuil ATmega328P à 16 MHz | ≥ 3,8 V |
| Sauvegarde de l'heure | pile CR2032 |

## 5. Logiciel Arduino

| Paramètre | Valeur |
|---|---|
| Vitesse | 115200 bauds, 8N1 |
| Fin de commande | CR ou LF |
| Casse | majuscules |
| SET | 23 caractères exactement |
| Années acceptées | 2000–2099 |
| Bus I²C | 100 kHz |
| Message de boot | `RTC-01 STARTED` (ignoré par roscoOS) |

| Commande | Réponse |
|---|---|
| `PING` | `RTC-01 READY` ou `ERROR RTC NOT FOUND` |
| `GET` | `AAAA-MM-JJ HH:MM:SS` |
| `DATE?` | `AAAA-MM-JJ` |
| `TIME?` | `HH:MM:SS` |
| `SET AAAA-MM-JJ HH:MM:SS` | `OK` / `ERROR INVALID DATE` / `ERROR I2C` |
| `TEMP?` | `TEMP xx.xx` |
| `STATUS?` | `RTC OK` / `RTC OK CLOCK_NOT_SET` / `RTC NOT FOUND` |
| `HELP` | liste des commandes |

## 6. Côté roscoOS

| Registre / mode | Valeur | Remarque |
|---|---|---|
| ACR | `0x80` | jeu de vitesses étendu n°2, ne pas toucher |
| CSRB | `0x88` | 115200 bauds |
| CRB | `0x05` | TX + RX activés |
| CRB `0x20` / `0x30` | interdit | annule les extended rates, retombe à 2400 |
| Lecture | polling | aucune IRQ, tick 100 Hz intact |

## 7. Commandes shell

| Commande | Effet |
|---|---|
| `rtc` | affiche date, heure, statut, température |
| `rtc sync` | recale l'horloge système sur le DS3231 |
| `rtc set AAAA-MM-JJ HH:MM:SS` | écrit le DS3231 et recale l'horloge |

## 8. Sans module

| Cas | Comportement |
|---|---|
| Module absent ou muet | `time`/`date` = date de compilation, message au boot |
| Heure < 2020 | avertissement « pile vide ? », inviter à `rtc set` |

## 9. Dépannage

| Symptôme | Cause | Solution |
|---|---|---|
| `PING` sans réponse | TX/RX croisés | TXD↔TX, RXD↔RX |
| `rtc` → TIMEOUT | pas d'alimentation ou GND absent | vérifier +5 V et GND |
| `STATUS?` → `CLOCK_NOT_SET` | pile vide / jamais réglé | `rtc set …` |
| caractères illisibles | vitesse ≠ 115200 | vérifier `Serial.begin(115200)` |
| rien reçu après téléversement | adaptateur USB sur D0 | débrancher les data |
| heure décalée | heure locale | le DS3231 stocke l'heure locale |

## 10. Pièges connus

| Piège | Conséquence |
|---|---|
| Câblage croisé « classique » | rien ne passe (TXD↔TX, RXD↔RX) |
| Réinitialiser la voie B (`CRB 0x20/0x30`) | vitesse à 2400 bauds |
| Toucher `ACR` | casse la console 115200 |
| Adaptateur USB laissé sur D0 | conflit avec le TXD de la rosco |

## 11. À venir

| Élément | Détail |
|---|---|
| `get_fattime()` | horodatage des fichiers sur la carte SD |
| Compatibilité | FAT32, résolution 2 s, 1980–2107, heure locale |
