Remise 1
========

Livrables
---------

Dernier commit
---------

OK
```bash
>>> git show -s --format=%ci
2024-12-13 19:59:35 +0100
```
Mailmap
---------

OK

Participation
---------

(estimation très approximative et seulement à titre indicatif)

|Nom                       |src  |doc |total|
|--------------------------|-----|----|-----|
|Esteban VARONA-RODRIGUEZ  |1084 |24  |1084 |
|Guillaume van der Schelden| 133 | 1  | 134 |
|Mourad El Haddaoui        | 132 | 1  | 133 |
|Yousra El Aidi            |     | 1  |   1 |
|Safouane Abbit            |     | 1  |   1 |
|Marouane Annaim           |     | 1  |   1 |
|Jaspe Akumutaho           |     | 1  |   1 |
|Ines Boulahya             |     | 1  |   1 |

Readme
---------

OK, mais enlevez les instructions qu'on vous a données.

Build
---------

OK

.gitignore
---------

OK

src
---------

Il faudra diviser comme demandé.

Programme
---------

OK

SRD
---------

- [ ] Vous confondez CLI et TUI.
- [ ] On vous impose le C++. Le C et le C/C++ sont interdits pour ce projet.
- [ ] On ne vous demande pas d'avoir une base de données SQL ou équivalente.
  C'est autorisé, mais vous pouvez aussi utiliser des fichiers de façon intelligente.
  Je vous conseil soit sqlite3, soit des fichiers.
  Dans les deux cas, il faut que ce soit encapsulé.
- [ ] Diagramme de classe:
   - [ ] Game::_refreshGrid
   - [ ] Displayer vs Screen
- [ ] Diagramme Use-Case: Faire action et co...

Demande client
---------

- [ ] SRD page 4: 1.1 2e par.: «Solo, Par équipes et un mode Classé»?
- [ ] SRD page 4: 1.1 3e par.: «Sans possibilité de triche»: qu'avez-vous prévu?
- [ ] SRD page 5: 2.2: «gestion des profils»?
- [ ] SRD: expliquez moi les sections 2.6 et 2.7.
- [ ] Ne donner des points que pour les combos (ce n'était pas dans le SRD, la chance que j'ai déjà eu une démo entre les mains!).
- [ ] Éviter l'utilisation de 100% du processeur.
- [ ] Pourquoi le jeu fini parfois avant la fin?
- [ ] Pouvoir bouger à gauche avec A aussi et tourner avec W et Z aussi.

Code review
---------

- [ ] Naming: closeProgram vs startingGame -> startGame
- [ ] Voir les annotations dans les fichiers.



(Attention Comm et Doc)
