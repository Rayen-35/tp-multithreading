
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

---

# TP4 – Client C++ et étude des performances

## 1. Objectifs

L'objectif de ce TP est d'étendre l'architecture distribuée Python en intégrant un Minion C++.

- Implémenter la classe `Task` en C++ avec un constructeur via size et un constructeur via JSON.
- Assurer la communication entre Python et C++ grâce à un proxy HTTP.
- Valider la chaîne de communication complète.
- Étudier les performances avec Eigen et OpenMP.
- Comparer les performances de NumPy et Eigen.

## 2. Technologies utilisées

| Technologie | Utilisation |
|---|---|
| C++17 | Développement du Minion C++ |
| Eigen | Résolution des systèmes linéaires |
| nlohmann/json | Sérialisation et désérialisation JSON |
| CPR | Communication HTTP |
| OpenMP | Parallélisation des calculs |
| CMake | Gestion des dépendances et compilation |
| NumPy | Calcul matriciel en Python |

## 3. Architecture du système

Le proxy HTTP permet d'assurer la communication entre le Manager Python et le Minion C++.

```mermaid
flowchart LR
    B[Boss Python]
    M[Manager Python]
    P[Proxy HTTP]
    C[Minion C++]

    B -->|Task| M
    M -->|Task| P
    P -->|JSON - GET| C
    C -->|JSON - POST| P
    P -->|Task| M
    M -->|Résultat| B
```

Les files du Manager transportent à nouveau des objets `Task` Python. La sérialisation et la désérialisation JSON sont effectuées au niveau du proxy pour les échanges avec le Minion C++.

Le fichier `proxy.py` fourni par l'enseignant a été conservé sans modification fonctionnelle.

## 4. Implémentation de la classe Task en C++

La classe `Task` a été implémentée dans le fichier `low_level.cpp` avec les mêmes attributs que la classe Python : `identifier`, `size`, `a`, `b`, `x` et `time`.

Les fonctionnalités implémentées sont :

| Méthode | Fonctionnement |
|---|---|
| `Task(int size)` | Génération d'un système linéaire aléatoire |
| `Task(const std::string& text)` | Reconstruction d'une tâche depuis le JSON |
| `work()` | Résolution du système AX = B |
| `to_json()` | Sérialisation de la tâche en JSON |

La résolution du système linéaire est effectuée avec Eigen :

```cpp
x = a.partialPivLu().solve(b);
```

### Validation

Trois tests ont été réalisés :

- Création et résolution d'une tâche de taille 300.
- Reconstruction et résolution d'une tâche depuis le JSON.
- Sérialisation et reconstruction d'une tâche C++.

Pour une matrice de taille 300, le temps de résolution obtenu est de 0,0039866 seconde, avec une erreur résiduelle de 1,83403 × 10⁻¹³.

Les trois tests ont été validés.

![Validation de la classe Task C++](images/tp4-task-tests.png)

## 5. Implémentation du Minion C++

Le Minion C++ communique avec le proxy HTTP sur le port 8000 grâce à la bibliothèque CPR.

Son fonctionnement repose sur cinq étapes :

1. Récupération d'une tâche via HTTP GET.
2. Désérialisation du JSON.
3. Résolution du système linéaire.
4. Sérialisation du résultat.
5. Transmission du résultat via HTTP POST.

Une gestion des erreurs HTTP et des exceptions a également été intégrée.

### Configuration et compilation

Le fichier `CMakeLists.txt` fourni par l'enseignant permet de récupérer automatiquement les dépendances nécessaires.

Sous Windows :

```powershell
cmake -B build -S . -G Ninja -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ -DBUILD_SHARED_LIBS=OFF
```

```powershell
cmake --build build
```

L'option `BUILD_SHARED_LIBS=OFF` a permis de résoudre un problème d'édition de liens avec CPR sous Windows.

## 6. Validation de la chaîne de communication

Quatre terminaux ont été utilisés pour tester l'architecture complète.

### Terminal 1 : Manager Python

```powershell
uv run python manager.py
```

![Manager Python](images/tp4-manager.png)

### Terminal 2 : Proxy HTTP

```powershell
uv run python proxy.py
```

![Proxy HTTP](images/tp4-proxy.png)

### Terminal 3 : Minion C++

```powershell
.\build\low_level.exe
```

![Minion C++](images/tp4-minion-cpp.png)

### Terminal 4 : Boss Python

```powershell
uv run python boss.py
```

![Boss Python](images/tp4-boss.png)

### Résultats obtenus

| Tâche | Taille | Temps de résolution (s) |
|---|---:|---:|
| Task 0 | 388 | 0,0051805 |
| Task 1 | 2238 | 0,138478 |
| Task 2 | 1675 | 0,0729344 |
| Task 3 | 2723 | 0,243057 |
| Task 4 | 887 | 0,0227079 |

**Temps total mesuré par le Boss : 35,1197 secondes.**

Les cinq tâches ont été traitées avec succès et les cinq résultats ont été reçus par le Boss.

La somme des temps de résolution est d'environ 0,4824 seconde. Le temps total comprend également la génération des tâches, les communications, la sérialisation et les temps d'attente.

La chaîne de communication complète est donc validée.

## 7. Étude des performances

Trois benchmarks ont été réalisés. Chaque benchmark utilise une matrice de taille 2500 × 2500, cinq répétitions et une exécution d'échauffement.

L'erreur résiduelle est calculée à partir de la norme euclidienne de AX - B.

### 7.1. Influence du nombre de threads OpenMP

```powershell
.\build\low_level.exe --benchmark
```

| Threads | Temps moyen (s) | Accélération |
|---:|---:|---:|
| 1 | 0,472173 | ×1,00 |
| 2 | 0,289067 | ×1,63 |
| 4 | 0,218794 | ×2,16 |
| **8** | **0,164521** | **×2,87** |
| 16 | 0,167344 | ×2,82 |
| 20 | 0,178175 | ×2,65 |

![Benchmark OpenMP](images/tp4-benchmark-openmp.png)

**Analyse :**

La meilleure configuration testée correspond à huit threads, avec une accélération de 2,87 et une réduction du temps de calcul d'environ 65,16 %.

Au-delà de huit threads, les performances diminuent légèrement, potentiellement en raison des coûts de synchronisation et de gestion des threads.

L'erreur résiduelle reste identique pour toutes les configurations : 4,46596 × 10⁻¹¹.

### 7.2. Comparaison des solveurs Eigen

Quatre méthodes de résolution ont été comparées avec huit threads configurés.

```powershell
.\build\low_level.exe --benchmark-solvers
```

| Méthode | Temps moyen (s) | Erreur résiduelle |
|---|---:|---:|
| **PartialPivLU** | **0,166088** | 4,46596 × 10⁻¹¹ |
| FullPivLU | 3,861930 | 2,29965 × 10⁻¹¹ |
| HouseholderQR | 0,968114 | **2,00333 × 10⁻¹²** |
| ColPivHouseholderQR | 2,980600 | 4,04916 × 10⁻¹² |

![Comparaison des solveurs Eigen](images/tp4-benchmark-solvers.png)

**Analyse :**

PartialPivLU est la méthode la plus rapide, tandis que HouseholderQR présente la plus faible erreur résiduelle.

PartialPivLU est environ :

- 23,25 fois plus rapide que FullPivLU.
- 5,83 fois plus rapide que HouseholderQR.
- 17,95 fois plus rapide que ColPivHouseholderQR.

Toutes les méthodes présentent des erreurs résiduelles très faibles. PartialPivLU a donc été conservée dans le Minion C++.

### 7.3. Comparaison Python NumPy / C++ Eigen

Le script `benchmark_python.py` génère une tâche avec une graine aléatoire fixe et sauvegarde ses données dans un fichier JSON.

Ce fichier est ensuite chargé par le programme C++ afin de garantir l'utilisation de la même matrice A et du même vecteur B.

Les deux bibliothèques sont configurées pour utiliser un seul thread.

```powershell
uv run python benchmark_python.py
```

```powershell
.\build\low_level.exe --benchmark-comparison
```

| Bibliothèque | Temps moyen (s) | Erreur résiduelle |
|---|---:|---:|
| **NumPy** | **0,179372** | 1,319481 × 10⁻¹¹ |
| Eigen | 0,473636 | 1,03804 × 10⁻¹¹ |

![Comparaison NumPy et Eigen](images/tp4-benchmark-comparison.png)

**Analyse :**

NumPy est environ 2,64 fois plus rapide qu'Eigen dans les conditions de cette expérience, avec une réduction du temps de calcul d'environ 62,13 %.

Ce résultat s'explique notamment par l'utilisation de routines numériques compilées et optimisées dans NumPy, telles que LAPACK.

Il s'agit donc d'une comparaison entre deux bibliothèques numériques et non uniquement entre Python et C++.

### 7.4. Synthèse des performances

| Critère | Meilleur résultat observé |
|---|---|
| Nombre de threads OpenMP | 8 threads |
| Accélération OpenMP | ×2,87 |
| Solveur Eigen le plus rapide | PartialPivLU |
| Erreur résiduelle minimale | HouseholderQR |
| Comparaison NumPy / Eigen | NumPy (×2,64) |

Ces résultats restent propres aux conditions expérimentales utilisées : une seule taille de matrice, cinq répétitions et une configuration matérielle donnée. Le nombre réel de threads utilisés par NumPy n'a pas été vérifié indépendamment.

## 8. Modes d'exécution

| Commande | Fonctionnement |
|---|---|
| `.\build\low_level.exe` | Minion C++ |
| `.\build\low_level.exe --benchmark` | Benchmark OpenMP |
| `.\build\low_level.exe --benchmark-solvers` | Comparaison des solveurs Eigen |
| `.\build\low_level.exe --benchmark-comparison` | Comparaison NumPy / Eigen |

## 9. Conclusion

Ce TP a permis d'intégrer un Minion C++ dans l'architecture distribuée Python grâce à un proxy HTTP et au format JSON.

La classe Task C++ et la chaîne de communication complète ont été validées.

L'étude des performances a montré l'intérêt du parallélisme avec OpenMP, l'efficacité du solveur PartialPivLU et l'importance des optimisations des bibliothèques numériques.

Les objectifs fonctionnels du TP4 ont ainsi été atteints.
