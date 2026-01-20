# 🏥 Gestion de Centre Médical

Ce projet est une application de gestion de centre médical développée en langage **C**. Elle permet de piloter l'interaction entre une équipe de secrétariat, des praticiens spécialisés et leur patientèle.

L'application repose sur des structures de données dynamiques (listes chaînées, files, tableaux dynamiques) pour assurer une gestion fluide des rendez-vous et des dossiers patients.

## 🚀 Fonctionnalités principales

L'application est divisée en deux interfaces distinctes selon l'utilisateur :

### 📋 Espace Secrétariat

* **Gestion des praticiens** : Ajout et suppression de médecins dans le centre.
* **Organisation par spécialités** : Consultation des spécialités disponibles et des médecins rattachés.
* **Accueil des patients** : Enregistrement des arrivées et orientation vers la salle d'attente du praticien concerné (gestion des patients suivis ou nouveaux).
* **Disponibilités** : Affichage en temps réel des praticiens acceptant de nouveaux patients.

### 🩺 Espace Praticien

* **Gestion de la salle d'attente** : Appel du prochain patient via un système de file (FIFO).
* **Gestion de la patientèle** : Consultation de la liste des patients par ordre alphabétique ou par date de visite.
* **Suivi médical** : Mise à jour automatique des dates de consultation et nettoyage des dossiers anciens.
* **Recherche** : Accès rapide à une fiche patient via le numéro de sécurité sociale.

## 🛠️ Structure Technique

Le projet utilise des concepts avancés de programmation en C :

* **Listes chaînées** : Pour la gestion dynamique des praticiens par spécialité.
* **Files (Queues)** : Pour gérer l'ordre de passage en salle d'attente.
* **Tableaux de pointeurs** : Pour le stockage trié de la patientèle.
* **Algorithmes de tri** : Implémentation du **Tri Fusion** (lexicographique) et du **Tri par Échange**.
* **Persistance des données** : Sauvegarde et chargement automatique du centre via un fichier texte (`centreTest.txt`).

## 📂 Organisation des fichiers

* `main.c` : Point d'entrée de l'application et gestion des menus interactifs.
* `fonction.c` / `fonction.h` : Logique métier, structures de données et algorithmes.
* `centreTest.txt` : Base de données du centre au format texte.
* `Makefile` : Script de compilation automatisé.

## 💻 Installation et Lancement

### Prérequis

* Un compilateur C (`gcc`).
* L'outil `make` (optionnel, mais recommandé).

### Compilation

Ouvrez un terminal dans le dossier du projet et tapez :

```bash
make

```

### Exécution

Lancez ensuite l'exécutable généré :

```bash
./exe

```

### Nettoyage

Pour supprimer les fichiers exécutables :

```bash
make clean

```

---

## 👨‍💻 À propos

Ce projet a été réalisé dans le cadre d'un projet en binôme en BUT Informatique pour valider la maîtrise de l'allocation dynamique de mémoire, des structures de données complexes et de la manipulation de fichiers en C.

**Auteurs :** Valentin Boelens, Hugo Auriol Deasington
