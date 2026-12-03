# Module RTC DS3231

[← Retour à l'accueil](../README.md)

| | |
|---|---|
| Projet | roscoOS/68k |
| Depuis | version 0.9.9 |
| Cible | ROSCO_M68K Classic v2 (XR68C681), MC68000 16 MHz, 5 Mo |

<img width="735" height="674" alt="rtc7" src="https://github.com/user-attachments/assets/ad1f96ca-a1e8-4e48-b10a-ef1e949006cc" />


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

<img width="326" height="676" alt="rtc1" src="https://github.com/user-attachments/assets/acd7733f-aa71-4af7-b004-6c6a356b0d5c" />
<img width="206" height="375" alt="rtc2" src="https://github.com/user-attachments/assets/d1f3a2cc-2e8a-40a0-89f7-ca5e84a23df2" />


## 3. Câblage

### 3.1 J2 ↔ Arduino 5 V

| J2 | Arduino | Support micro SD |
|---|---|---|
| GND | GND | |
| — | VCC | VCC |
| Flèche entrante (RX) | TXO | |
| Flèche sortante (TX) | RXI | |

<img width="4000" height="3000" alt="rtc3" src="https://github.com/user-attachments/assets/62b7fe62-54c3-4f4d-a3d9-781f57a53aa6" />
<img width="4000" height="3000" alt="rtc4" src="https://github.com/user-attachments/assets/111f6812-ce18-4004-9985-bc8bd3e94008" />


### 3.2 Arduino 5 V ↔ DS3231

| DS3231 | Arduino |
|---|---|
| GND | GND |
| VCC | VCC |
| SDA | A4 |
| SCL | A5 |

<img width="4000" height="3000" alt="rtc5" src="https://github.com/user-attachments/assets/523c3f48-c40c-4752-9b37-1fd13eaa4b29" />
<img width="4000" height="3000" alt="rtc6" src="https://github.com/user-attachments/assets/59f16a3d-5776-489d-9c50-c7e9f68ccdb4" />


### 3.3 Photos

| Fichier | Sujet |
|---|---|
| `images/rtc1.jpg` | Module DS3231 (avec pile) |
| `images/rtc2.jpg` | Arduino Pro Mini 5 V / 16 MHz |
| `images/rtc3.jpg` | Connexion Arduino |
| `images/rtc4.jpg` | Câblage sur J2 |
| `images/rtc5.jpg` | Câblage I²C (A4/A5) |
| `images/rtc6.jpg` | Connexion DS3231 |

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

**Précisions**

- Un `rtc sync` (ou un `rtc set`) recale l'horloge système **et**
  l'horodatage des fichiers : c'est lui qui alimente `time_set_epoch()`,
  utilisé ensuite par `get_fattime()`.
- Les fichiers créés **avant** ce recalage portent la date de compilation
  (ou une date invalide, affichée `-` dans `dir`).
- `rtc` seul ne modifie rien : il lit la date, l'heure, le statut et la
  température, sans toucher à l'horodatage.
- Depuis la 0.11.0, `dir` et `ls` affichent `AAAA-MM-JJ HH:MM` avant la taille.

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

## 11. Horodatage des fichiers (depuis 0.11.0)

| Élément | Détail |
|---|---|
| Mécanisme | `get_fattime()` alimenté par la RTC via `kernel/rtc_time.c` |
| Configuration | `FF_FS_NORTC = 0` dans `libs/fatfs/ffconf.h` |
| Conversion | faite une seule fois au réglage de l'horloge (`time_set_epoch()`), jamais dans `get_fattime()` |
| Affichage | `dir` / `ls` affichent `AAAA-MM-JJ HH:MM` avant la taille |
| Repli sans RTC | date de compilation |
| Résolution FAT | 2 s |
| Plage | 1980-2107 |
| Fuseau | heure locale, comme le DS3231 (aucune conversion) |
| Limite connue | la date ne franchit pas minuit sans re-synchronisation |
| À faire | `touch` sur un fichier existant (`f_utime`, `FF_USE_CHMOD = 1`) |

## 12. À venir

| Élément | Détail |
|---|---|
| `f_utime()` | mise à jour de la date d'un fichier existant (`FF_USE_CHMOD = 1`) |
| Minuit | faire avancer la date quand l'horloge passe minuit |
| Repli | validation sans module branché (date de compilation) |
