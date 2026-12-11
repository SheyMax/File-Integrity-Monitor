# FMI - File Integrity Monitor

Un utilitaire léger en C permettant de surveiller l'intégrité des fichiers et répertoires sous Linux en utilisant l'algorithme SHA-256.

## Fonctionnalités

* **Scan récursif** : indexation automatique des fichiers d'un répertoire et de ses sous-répertoires.
* **Hachage SHA-256** : calcul des empreintes via la bibliothèque OpenSSL (`libcrypto`).
* **Baseline** : génération d'un fichier de référence (`baseline.txt`) contenant les chemins et empreintes initiaux.
* **Surveillance périodique** : vérification à intervalle configurable et alerte dans le terminal en cas de modification détectée.

## Prérequis et Compilation

Le projet nécessite `gcc` ainsi que les en-têtes de développement OpenSSL (`libssl-dev` sous Debian/Ubuntu).

```bash
gcc main.c scanner.c hasher.c baseline.c detector.c -o fim -lcrypto
```

## Utilisation

Lancer l'exécutable :

```bash
./fim
```

Le menu interactif permet de :
1. Sélectionner les fichiers ou dossiers à surveiller.
2. Configurer l'intervalle de vérification en secondes (1s par défaut).
3. Générer la baseline et démarrer la surveillance (`CTRL + C` pour arrêter).

## Limites actuelles

* **Périmètre de détection** : l'outil détecte uniquement la modification du contenu des fichiers déjà présents lors de l'initialisation (l'ajout, la suppression ou le renommage de fichiers ne sont pas encore gérés).
* **Entrées utilisateur** : les chemins de fichiers contenant des espaces ne sont pas supportés par le menu actuel.
* **Gestion des erreurs** : la suppression d'un fichier pendant la surveillance peut entraîner un arrêt du programme.
* **Méthode de détection** : la vérification repose sur une scrutation périodique (`sleep`) plutôt que sur des événements système.

## Améliorations prévues (V2)

* Utilisation de l'API Linux `inotify` pour une surveillance événementielle en temps réel.
* Gestion complète du cycle de vie des fichiers (création, modification, suppression, changement de permissions).
* Ajout d'un `Makefile` et support des arguments en ligne de commande.
* Gestion propre de l'interruption (`SIGINT`) pour la libération de la mémoire.
* Export des logs dans un format standard (Syslog / JSON) et sécurisation de la baseline.