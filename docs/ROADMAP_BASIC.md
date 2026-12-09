# BASIC mbasic — feuille de route V4.3 et au-delà

État au 09/12/2026 : **BASIC V4.2** (arithmétique virgule fixe refaite, 104 fiches d'aide,
clavier DUART direct, `EDITPROG`, `LOCATE`, `TIMER`, `SLEEP` exact).

Ce document recense ce qui **manque** encore, par ordre d'utilité, avec les points
techniques à connaître le jour où on s'y attaque.

---

## 1. ON ERROR / RESUME (robustesse)

Aucune gestion d'erreur : une division par zéro affiche un message et met 0,
un fichier absent arrête la commande. Impossible d'écrire un programme qui
survit à une erreur de saisie ou de disque.

- Syntaxe visée : `ON ERROR GOTO 900` / `RESUME` / `RESUME NEXT` / `ERR`.
- Point technique : intercepter dans `eval_mul_div` (division par zéro) et dans
  les commandes SD (`mbasic_load`, `SAVE`, `KILL`…), puis sauter à la ligne
  indiquée comme le fait déjà `GOTO`.
- Piège : le saut doit remettre à zéro `while_stack` et les boucles `FOR`,
  sinon les structures se désynchronisent.

## 2. DEF PROC / DEF FN / LOCAL (structuration)

Aujourd'hui : `GOSUB`/`RETURN` et des variables globales. Au-delà de 200 lignes,
c'est ingérable.

- `DEF FN nom(x) = expression` : le plus simple, une expression, paramètre unique.
- `DEF PROC nom(...)` + `ENDPROC` + `LOCAL` : plus lourd (pile d'appels,
  portée des variables, récursion).
- Point technique : les variables sont indexées par nom dans `vars[]`/multi-vars ;
  il faudrait une pile de contextes pour `LOCAL`.

## 3. Fichiers de données (OPEN / PRINT# / INPUT# / CLOSE)

`SAVE`/`LOAD` ne concernent que le programme. Pas de scores, de tables, de config.

- L'API expose déjà `fs_open`, `fs_read`, `fs_write`, `fs_close`, `fs_seek`,
  `fs_tell`, `fs_stat` : la base est là.
- Syntaxe visée : `OPEN "FICHIER" FOR INPUT AS #1`, `PRINT #1, a; b`,
  `INPUT #1, a$`, `CLOSE #1`.
- Piège : les numéros de ligne et le texte du programme occupent déjà la mémoire ;
  prévoir un petit tableau de canaux (4 à 8 suffisent).

## 4. ELSEIF / SELECT CASE

Chaîner les `IF ... ELSE` imbriqués devient vite illisible.

- `ELSEIF condition THEN` : ajouter la reconnaissance dans l'exécuteur d'`IF`.
- `SELECT CASE expr` / `CASE valeur` / `CASE ELSE` / `END SELECT` : saut par
  balayage de lignes, comme `WHILE`.

## 5. Opérateur ^ (puissance)

`POW(a; b)` existe mais personne ne le trouve. Ajouter `^` dans `eval_mul_div`
(priorité au-dessus de `*`), avec exposants entiers positifs (même contrainte
que `POW`).

## 6. INKEY$ et les touches étendues

`INKEY$` renvoie un seul octet : les flèches ne sont pas exploitables dans un jeu.
Maintenant que le lecteur DUART est propre, on peut renvoyer des codes :
par exemple `CHR$(1)+"A"` pour haut, ou une table documentée
(`INKEY$` = "" si rien, sinon 1 ou 2 caractères).

## 7. Limites à connaître (pas des bugs)

| Élément | Limite |
|---|---|
| Chaîne | 120 caractères |
| Élément de tableau chaîne | 40 caractères |
| Tableau | 100 éléments par dimension |
| Variables multi-lettres | 100 |
| Lignes de programme | 500 (1 Mo) à 5 000 (5 Mo) |
| Valeur numérique | ±2 147 483,647 (saturation au-delà) |

## 8. Idées plus lointaines

- `WIDTH` existe ; ajouter `HEIGHT` ou une constante `SCRW`/`SCRH`.
- `SOUND` : dépend du matériel audio de la carte, à étudier seulement si besoin.
- `SAVE` au format binaire (chargement plus rapide), en gardant le texte lisible.
- `MERGE` : fusionner deux programmes en mémoire.
- Pile d'appels visible dans `TRON` (numéro de ligne + profondeur).

---

## Rappels techniques du projet

- Valeurs internes en **millièmes** (Q3) : le littéral `2` vaut 2,000.
  Donc `TIMER - T0 < 2` attend 2 ticks (20 ms), pas 2 secondes.
- `SLEEP n` passe par `g_api->delay_ms(n*1000)` ; ne **jamais** appeler
  `delay_ms(1)` pour attendre un octet : la tâche peut être endormie pour
  0 tick et ne jamais se réveiller (bug corrigé le 09/12/2026).
- Le clavier se lit **directement au DUART** (`0x00F00003` / `0x00F00007`) :
  `trap #14` perd l'ESC et ramène `0x7F` à `0x08` (piège #140).
- Un patch par fonctionnalité, sauvegarde avant (`backup/TAG_date/`), build
  `make`, test émulateur puis matériel.
