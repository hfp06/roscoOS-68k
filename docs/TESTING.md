# Procédure de test

[← Retour à l'accueil](../README.md)

## 1. Démarrage

Le noyau doit être lancé **une seule fois par boot** : après un test, redémarrer
physiquement la carte avant de le relancer.

Sur la carte SD (partition 1, racine) : `ROSCODE1.bin`, plus les programmes à tester.

## 2. Vérifications de base

| Commande | Résultat attendu |
|---|---|
| `ver` | version `0.10.0` et un champ `Build` (date + hash) |
| `ps` | liste des tâches, shell en `tid=1` |
| `mem` | RAM totale, taille du heap, `SD OK` |
| `dir` | contenu de la carte |

La bannière doit afficher le vrai modèle et la vraie fréquence, lus dans le SDB
(ex. `MC68000 @ 16.0 MHz`), et non une valeur codée en dur.

## 3. Programmes de test

| Commande | Résultat attendu |
|---|---|
| `run cpuinfo.bin` | modèle et fréquence cohérents avec la bannière |
| `run irqframe.bin` | taille de frame d'exception : 6 octets sur 68000, 8 octets sur 68010 et suivants |
| `run test4_irq5m.bin` | 10 tests sur 10 |

Résultat de référence sur **68030 émulé** (5 Mo) : `model=3`, frame de 8 octets,
`tid=1`, 3 réveils pour `dt=1600 ms`, code de retour `0`.

## 4. RTC

| Commande | Résultat attendu |
|---|---|
| `rtc` | date et heure lues sur le DS3231 |
| `rtc sync` | recopie l'heure de la RTC dans l'heure système |
| `rtc set 2026-11-23 21:30:00` | règle la RTC, réponse `OK` |

Sans module branché : `RTC : pas de reponse exploitable`, et l'heure système
retombe sur la date de compilation.
Pile vide : `RTC : heure non reglee [...] - pile vide ?`.

## 5. Shell 0.10.0

| Test | Résultat attendu |
|---|---|
| `dir fichier1.bin fichier2.bin` | une seule liste couvrant les deux fichiers |
| `type fichier1.txt fichier2.txt` | les deux contenus à la suite |
| `touch essai.txt` | fichier créé ; un second `touch` ne l'écrase pas |
| `wc <fichier texte>` | lignes, mots, octets, puis un total |
| `rm inexistant.txt` | message d'erreur, **aucun** « 1 fichier supprimé » |
| `rtc sync` puis `touch essai.txt` | `dir` affiche la date et l'heure du jour (noyau 0.11.0) |

`&&` et `||` ne font pas partie de cette version : ne pas les tester.

## 6. Après les tests

Redémarrer physiquement la carte avant de relancer le noyau.
