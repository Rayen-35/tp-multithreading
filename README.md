
# TP Multithreading

**Formation :** UPSSITECH – SRI 5A
**Auteur :** Rayen Mathlouthi
**Enseignant :** Guilhem Saurel
**Année universitaire :** 2026-2027

## Introduction

Ce projet s'inscrit dans le cadre des travaux pratiques de
multithreading et de multiprocessing en Python.

L'objectif général est de mettre en place un environnement
de développement fiable, puis de développer une architecture
permettant de distribuer et d'exécuter plusieurs tâches de
calcul en parallèle.

---

# TP1 – Configuration de l'environnement et tests unitaires

## 1. Objectifs

Les objectifs de ce premier TP sont :

- Mettre en place un environnement de développement Python.
- Utiliser Git et GitHub pour la gestion de versions.
- Gérer les dépendances du projet avec uv.
- Configurer les outils de vérification de la qualité du code.
- Mettre en place des tests unitaires.
- Configurer une chaîne d'intégration continue.

## 2. Réalisations

### 2.1. Configuration du projet

Le projet a été initialisé avec uv et publié sur un dépôt
GitHub.

Les outils suivants ont été utilisés :

- Git et GitHub ;
- uv pour la gestion des dépendances ;
- NumPy pour les calculs numériques ;
- pre-commit pour la vérification du code ;
- Ruff pour l'analyse et le formatage du code ;
- unittest pour les tests unitaires ;
- GitHub Actions pour l'intégration continue.

Une licence MIT a également été ajoutée au projet.

### 2.2. Classe Task

Le fichier `task.py` contient une classe `Task` permettant
de résoudre un système d'équations linéaires :

$$
Ax = B
$$

Chaque tâche possède les attributs suivants :

| Attribut | Description |
|---|---|
| identifier | Identifiant de la tâche |
| size | Taille du problème |
| a | Matrice du système |
| b | Vecteur du second membre |
| x | Solution du système |
| time | Temps de calcul |

La méthode `work()` utilise `numpy.linalg.solve()` pour
résoudre le système et `time.perf_counter()` pour mesurer
le temps nécessaire à sa résolution.

### 2.3. Tests unitaires

Le fichier `test_task.py` permet de vérifier la validité
de la solution calculée.

La fonction `numpy.testing.assert_allclose()` permet de
vérifier que le produit de la matrice A par le vecteur x
est approximativement égal au vecteur B.

Les tests sont exécutés avec la commande :

```bash
uv run python -m unittest
```

### 2.4. Intégration continue

Un workflow GitHub Actions a été configuré dans le fichier :

`.github/workflows/ci.yml`

Ce workflow est automatiquement déclenché à chaque push
sur le dépôt.

Il permet de vérifier la qualité du code et d'exécuter
les tests unitaires sur les versions suivantes de Python :

- Python 3.10
- Python 3.11
- Python 3.12
- Python 3.13
- Python 3.14
- Python 3.15

## 3. Résultats

Les tests unitaires ont été exécutés avec succès.

Les vérifications Ruff et pre-commit ont également été
validées.

L'intégration continue permet ainsi de vérifier
automatiquement la qualité du code et la réussite des
tests sur plusieurs versions de Python.

---

# TP2 – Architecture de calcul parallèle

## 1. Objectifs

L'objectif de ce deuxième TP est de développer une
architecture de calcul parallèle basée sur le module
`multiprocessing` de Python.

Cette architecture doit permettre :

- De générer plusieurs tâches de calcul.
- De partager des tâches entre plusieurs processus.
- De distribuer automatiquement les tâches disponibles.
- D'exécuter plusieurs calculs en parallèle.
- De récupérer les résultats des tâches exécutées.

## 2. Architecture du système

L'architecture repose sur cinq classes développées
ou réutilisées dans le projet :

| Classe | Rôle |
|---|---|
| Task | Représente une tâche de calcul |
| QueueManager | Gère les files d'attente partagées |
| QueueClient | Assure la connexion au serveur |
| Boss | Génère les tâches et récupère les résultats |
| Minion | Exécute les tâches et renvoie les résultats |

La classe `QueueManager` hérite de `BaseManager`, tandis
que les classes `Boss` et `Minion` héritent de
`QueueClient`.

### Schéma de fonctionnement

```mermaid
flowchart TD
    B[Boss] --> TQ[task_queue]
    TQ --> M1[Minion 1]
    TQ --> M2[Minion 2]
    TQ --> M3[Minion 3]
    M1 --> RQ[result_queue]
    M2 --> RQ
    M3 --> RQ
    RQ --> B

    subgraph QueueManager
        TQ
        RQ
    end
```

## 3. Réalisations

### 3.1. QueueManager et QueueClient

Le fichier `manager.py` contient les classes
`QueueManager` et `QueueClient`.

La classe `QueueManager` utilise `BaseManager` du module
`multiprocessing.managers` pour rendre accessibles deux
files d'attente partagées :

- `task_queue` : contient les tâches à exécuter.
- `result_queue` : contient les tâches terminées.

La classe `QueueClient` permet au Boss et aux Minions de
se connecter au serveur et d'accéder aux deux files
d'attente.

La communication est réalisée localement à l'adresse
`127.0.0.1` sur le port `50000`.

### 3.2. Boss

Le fichier `boss.py` contient la classe `Boss`.

Le Boss assure les opérations suivantes :

1. Connexion au QueueManager.
2. Création de cinq objets Task.
3. Envoi des tâches dans task_queue.
4. Récupération des résultats depuis result_queue.
5. Affichage des temps de calcul.
6. Mesure du temps total d'exécution.

### 3.3. Minion

Le fichier `minion.py` contient la classe `Minion`.

Chaque Minion exécute les opérations suivantes :

1. Connexion au QueueManager.
2. Récupération d'une tâche disponible.
3. Exécution de la méthode work().
4. Envoi de la tâche terminée dans result_queue.
5. Attente d'une nouvelle tâche.

Plusieurs instances de Minion peuvent être exécutées
simultanément afin de distribuer les calculs entre
plusieurs processus indépendants.

## 4. Tests et résultats

### 4.1. Démarrage du QueueManager

Le serveur est démarré dans un premier terminal avec
la commande :

```bash
uv run python manager.py
```

Le serveur reste actif et attend les connexions des
différents clients.

![Démarrage du QueueManager](images/manager.png)

*Figure 1 – Démarrage du serveur QueueManager.*

### 4.2. Exécution du Boss

Le Boss est exécuté dans un deuxième terminal :

```bash
uv run python boss.py
```

Il génère cinq tâches, les transmet au serveur et attend
les résultats des Minions.

![Exécution du Boss](images/boss.png)

*Figure 2 – Envoi des tâches et récupération des résultats.*

### 4.3. Exécution du premier Minion

Un premier Minion est lancé dans un troisième terminal :

```bash
uv run python minion.py
```

Un premier test avec un seul Minion a permis de vérifier
que les cinq tâches étaient correctement exécutées et
renvoyées au Boss.

![Exécution du Minion 1](images/minion1.png)

*Figure 3 – Exécution des tâches par le premier Minion.*

### 4.4. Exécution de plusieurs Minions

Deux Minions supplémentaires ont été lancés dans deux
terminaux indépendants avec la même commande :

```bash
uv run python minion.py
```

![Exécution du Minion 2](images/minion2.png)

*Figure 4 – Exécution des tâches par le deuxième Minion.*

![Exécution du Minion 3](images/minion3.png)

*Figure 5 – Exécution des tâches par le troisième Minion.*

### 4.5. Analyse des résultats

Lors du test avec trois Minions, les cinq tâches ont été
réparties de la manière suivante :

| Tâche | Processus | Temps de calcul (s) |
|---|---|---:|
| Task 0 | Minion 1 | 8.8604 |
| Task 1 | Minion 2 | 13.3337 |
| Task 2 | Minion 3 | 12.0096 |
| Task 3 | Minion 1 | 6.2187 |
| Task 4 | Minion 3 | 2.9269 |

Le temps total mesuré par le Boss est de 15.5781 secondes.

Les tâches ont été envoyées dans l'ordre suivant :

`0 → 1 → 2 → 3 → 4`

Cependant, les résultats ont été reçus dans l'ordre :

`0 → 2 → 1 → 3 → 4`

Cette différence s'explique par l'exécution indépendante
des tâches et par leurs différentes durées de calcul.

Les résultats démontrent que les tâches sont correctement
distribuées entre les trois Minions et que plusieurs
calculs peuvent être exécutés en parallèle.

Les tailles des problèmes étant générées aléatoirement,
ces mesures ne permettent pas de quantifier précisément
le gain de performance par rapport à un seul Minion.

## 5. Validation et intégration continue

Après le développement, les vérifications suivantes
ont été exécutées :

```bash
uv run pre-commit run -a
uv run python -m unittest
```

Toutes les vérifications applicables ont été validées.

Le code a ensuite été publié sur GitHub et le workflow
d'intégration continue a été exécuté automatiquement.

| Version Python | Résultat |
|---|---|
| Python 3.10 | Passed |
| Python 3.11 | Passed |
| Python 3.12 | Passed |
| Python 3.13 | Passed |
| Python 3.14 | Passed |
| Python 3.15 | Passed |

![Résultats GitHub Actions](images/github-actions.png)

*Figure 6 – Validation de l'intégration continue après le TP2.*

Les tests automatisés vérifient la qualité du code et
la classe Task. Le fonctionnement de l'architecture
multiprocessus a été validé par des tests manuels.

---

# Installation et utilisation

## Récupération du projet

```bash
git clone https://github.com/Rayen-35/tp-multithreading.git
cd tp-multithreading
```

## Installation des dépendances

```bash
uv sync
```

## Exécution du système

Lancer les commandes suivantes dans des terminaux
indépendants.

Terminal 1 :

```bash
uv run python manager.py
```

Terminaux 2, 3 et 4 :

```bash
uv run python minion.py
```

Terminal 5 :

```bash
uv run python boss.py
```

## Exécution des tests

```bash
uv run python -m unittest
```

## Vérification de la qualité du code

```bash
uv run pre-commit run -a
```

---

# Conclusion

Le premier TP a permis de mettre en place un environnement
de développement structuré, intégrant la gestion des
dépendances, les tests unitaires, la vérification de la
qualité du code et l'intégration continue.

Le deuxième TP a permis de développer une architecture
multiprocessus basée sur un système de files d'attente
partagées et sur une organisation Boss/Minion.

Les expérimentations réalisées ont validé la communication
entre les différents processus, la distribution dynamique
des tâches et l'exécution parallèle des calculs.

Ce projet constitue une base pour approfondir les concepts
de programmation concurrente et de calcul parallèle.

---

# TP3 – Sérialisation et désérialisation Python

## 1. Objectifs

L'objectif de ce troisième TP est de permettre la
conversion d'un objet Task en chaîne JSON et sa
reconstruction à partir de cette représentation.

Les objectifs principaux sont :

- Sérialiser un objet Task au format JSON.
- Désérialiser une chaîne JSON en objet Task.
- Définir l'égalité entre deux objets Task.
- Vérifier ces fonctionnalités par un test unitaire.
- Préserver les fonctionnalités des TP précédents.

## 2. Réalisations

### 2.1. Sérialisation

La méthode `to_json()` a été ajoutée à la classe Task.

Elle permet de convertir l'ensemble des attributs
de la tâche en une chaîne JSON à l'aide de la
fonction `json.dumps()`.

Les tableaux NumPy sont convertis en listes Python
avec la méthode `tolist()` afin de permettre leur
sérialisation.

### 2.2. Désérialisation

La méthode statique `from_json()` permet de
reconstruire un objet Task à partir d'une chaîne JSON.

La fonction `json.loads()` permet de récupérer les
données sous forme de dictionnaire.

Les listes sont ensuite reconverties en tableaux
NumPy avec `np.array()`.

### 2.3. Définition de l'égalité

La méthode `__eq__()` permet de comparer deux
objets Task à l'aide de l'opérateur `==`.

Elle compare l'ensemble des attributs des deux
objets. Les tableaux NumPy sont comparés avec
la fonction `np.array_equal()`.

### 2.4. Test unitaire

Un nouveau test `test_serialization()` a été ajouté
dans le fichier `test_task.py`.

```python
def test_serialization(self):
    a = Task()
    txt = a.to_json()
    b = Task.from_json(txt)

    self.assertEqual(a, b)
```

Ce test vérifie que l'objet obtenu après
sérialisation et désérialisation est égal
à l'objet initial.

## 3. Résultats

### 3.1. Tests unitaires

Les tests ont été exécutés avec la commande :

```bash
uv run python -m unittest -v
```

Résultats obtenus :

| Test | Résultat |
|---|---|
| test_work (TP1) | Passed |
| test_serialization (TP3) | Passed |

Les deux tests ont été exécutés avec succès
en 0,265 seconde.

![Tests unitaires TP3](images/tp3-tests.png)

### 3.2. Vérification de la compatibilité avec le TP2

L'architecture multiprocessus développée lors
du TP2 a également été testée après les
modifications de la classe Task.

Le Manager, le Boss et un Minion ont été
exécutés dans trois terminaux indépendants.

| Tâche | Temps de calcul (s) |
|---|---:|
| Task 0 | 0.1093 |
| Task 1 | 0.2100 |
| Task 2 | 0.1630 |
| Task 3 | 0.2559 |
| Task 4 | 0.2031 |

Le temps total mesuré par le Boss est de
15,9076 secondes.

Les cinq tâches ont été correctement exécutées
et leurs résultats ont été récupérés par le Boss.

Aucune régression n'a été détectée lors de ce test.

### 3.3. Qualité du code

Les vérifications ont été exécutées avec :

```bash
uv run pre-commit run -a
```

Toutes les vérifications applicables ont été
validées, notamment Ruff check et Ruff format.

![Validation pre-commit TP3](images/tp3-precommit.png)


## 4. Intégration de la sérialisation JSON dans l'architecture Boss/Minion

### 4.1. Objectif

L'objectif de cette étape est d'intégrer les méthodes
de sérialisation et de désérialisation développées
dans le TP3 à l'architecture multiprocessus du TP2.

Les tâches et les résultats sont désormais échangés
sous forme de chaînes JSON plutôt que directement
sous forme d'objets Task.

### 4.2. Modifications apportées

Deux fichiers ont été modifiés : `boss.py` et `minion.py`.

#### Boss

Avant l'envoi d'une tâche, le Boss la sérialise :

```python
self.task_queue.put(task.to_json())
```

Lors de la réception d'un résultat, le Boss reconstruit
l'objet Task :

```python
task = Task.from_json(self.result_queue.get())
```

#### Minion

Lors de la réception d'une tâche, le Minion effectue
une désérialisation :

```python
task = Task.from_json(self.task_queue.get())
```

Après l'exécution du calcul, le Minion sérialise
le résultat avant de l'envoyer :

```python
self.result_queue.put(task.to_json())
```

Aucune modification du fichier `manager.py` n'a été
nécessaire.

### 4.3. Schéma de fonctionnement

```mermaid
flowchart TD
    B[Boss : création Task]
    S[Sérialisation to_json]
    TQ[task_queue : JSON]
    D[Désérialisation from_json]
    M[Minion : work]
    S2[Sérialisation to_json]
    RQ[result_queue : JSON]
    D2[Désérialisation from_json]
    R[Boss : récupération du résultat]

    B --> S --> TQ --> D --> M
    M --> S2 --> RQ --> D2 --> R
```

### 4.4. Test avec un Minion

Un premier test a été réalisé avec un seul Minion
afin de vérifier la communication JSON entre
les différents processus.

| Tâche | Temps de calcul (s) |
|---|---:|
| Task 0 | 0.1947 |
| Task 1 | 0.3820 |
| Task 2 | 0.2154 |
| Task 3 | 0.1946 |
| Task 4 | 0.1787 |

Les cinq tâches ont été correctement exécutées
et récupérées par le Boss.

Le temps total mesuré est de 27,3406 secondes.

### 4.5. Test avec trois Minions

Un deuxième test a été réalisé avec trois Minions
exécutés simultanément.

#### Terminal 1 : Manager

![Manager](images/tp3-json-manager.png)

#### Terminal 2 : Boss

![Boss](images/tp3-json-boss.png)

#### Terminal 3 : Minion 1

![Minion 1](images/tp3-json-minion1.png)

#### Terminal 4 : Minion 2

![Minion 2](images/tp3-json-minion2.png)

#### Terminal 5 : Minion 3

![Minion 3](images/tp3-json-minion3.png)

Les tâches ont été réparties de la manière suivante :

| Tâche | Processus | Temps de calcul (s) |
|---|---|---:|
| Task 0 | Minion 1 | 0.3711 |
| Task 1 | Minion 2 | 1.5062 |
| Task 2 | Minion 3 | 0.4387 |
| Task 3 | Minion 1 | 1.0999 |
| Task 4 | Minion 3 | 0.5101 |

Le temps total mesuré est de 13,3874 secondes.

Ordre d'envoi des tâches :

`0 → 1 → 2 → 3 → 4`

Ordre de réception des résultats :

`0 → 2 → 3 → 1 → 4`

Les résultats confirment le bon fonctionnement
de la distribution des tâches et de la communication
JSON entre les processus.

### 4.6. Comparaison des performances

| Configuration | Temps total (s) |
|---|---:|
| JSON avec un Minion | 27.3406 |
| JSON avec trois Minions | 13.3874 |

Une réduction du temps total d'environ 51 % a été
observée lors du test avec trois Minions.

Cependant, les tailles des matrices étant générées
aléatoirement, cette comparaison reste indicative
et ne constitue pas une mesure rigoureuse du gain
de performance.

### 4.7. Validation finale

Les tests unitaires ont été exécutés avec :

```bash
uv run python -m unittest -v
```

Les deux tests ont été validés en 0,793 seconde.

Les vérifications de qualité du code ont également
été exécutées :

```bash
uv run pre-commit run -a
```

Toutes les vérifications applicables ont été validées.

L'intégration de la sérialisation JSON est donc
fonctionnelle dans l'architecture multiprocessus
développée lors du TP2.

## 5. Conclusion

Ce troisième TP a permis d'ajouter les mécanismes
de sérialisation, de désérialisation et de comparaison
des objets Task.

Les tests unitaires ont validé la reconstruction
des données après leur conversion au format JSON.

Les fonctionnalités développées lors des TP1 et TP2
restent opérationnelles dans les scénarios testés.
