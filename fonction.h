#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/** Valeur par défaut pour l'année courante utilisée dans l'application */
#define ANNEE_EN_COURS 2026

/** Nombre maximum de spécialités supportées par le centre */
#define MAX_SPECIALITES 20



/** \file fonction.h
 *  \brief centre médical : structures et prototypes
 */



/** Booleen simple (FALSE/TRUE) */
typedef enum {FALSE, TRUE} Booleen;


/** \brief Représente une date (jour/mois/année)
 */
typedef struct {
    int jour;   /**< jour (1-31) */
    int mois;   /**< mois (1-12) */
    int annee;  /**< année (ex: 2026) */
} Date;


/** \brief Informations d'un patient
 *
 * Contient le nom, le numéro de sécurité sociale (chaîne) et
 * la date de la dernière visite.
 */
typedef struct {
    char nom[30];
    char numero_sec_social[16];
    Date derniere_visite;
} Patient;



/** \brief Maillon pour la file de patients
 *  \details Contient un \c Patient (valeur) et un pointeur vers le maillon suivant.
 */
typedef struct maillonPat {
    Patient patient;
    struct maillonPat *suiv;
} MaillonPat, *ListePat;

/** \brief File d'attente (salle d'attente)
 *  \details Représentée par deux pointeurs \c deb (tête) et \c fin (queue) vers des maillons \c MaillonPat.
 */
typedef struct {
    MaillonPat *deb;
    MaillonPat *fin;
} FilePat;


/** \brief Représentation d'un praticien
 *
 * - `nom` : nom du praticien
 * - `nbMaxPat` : capacité maximale de la patientèle
 * - `nbPat` : nombre courant de patients
 * - `patientel` : tableau de pointeurs vers Patient (trié)
 * - `salleDattente` : file d'attente des patients
 */
typedef struct {
    char nom[30];
    int nbMaxPat;
    int nbPat;
    Patient **patientel;
    FilePat salleDattente;
} Praticien;


/** \brief Maillon pour la liste chaînée de praticiens
 *  \details Contient une structure \c Praticien (valeur) et un pointeur vers le maillon suivant.
 */
typedef struct maillonPrat {
    Praticien prat;
    struct maillonPrat *suiv;
} MaillonPrat, *ListePrat;

/** \brief Représentation d'une spécialité
 *  \details Contient le nom de la spécialité et la liste des praticiens qui l'exercent.
 */
typedef struct {
    char nom[30];
    ListePrat listePrat;
} Specialite;


/** \brief Structure représentant le centre médical
 *
 * Contient un tableau de pointeurs vers des `Specialite` et le
 * nombre de spécialités actuellement présentes dans le centre.
 */
typedef struct {
    Specialite *specialites[MAX_SPECIALITES];
    int nbSpecialites;
} CentreMedical;





/** Fonctions utilitaires pour tableaux de patients (tri, fusion) */
/** \brief Copie une tranche du tableau T[i..j] dans R
 *  \param T tableau source de pointeurs vers Patient
 *  \param i indice de début (inclus)
 *  \param j indice de fin (inclus)
 *  \param R tableau destination (doit être préalloué)
 */
void copier(Patient* T[], int i, int j ,Patient* R[]);

/** \brief Fusionne deux sous-tableaux triés S et T dans R
 *  \param R tableau résultat (doit contenir au moins n+m éléments)
 *  \param n taille du tableau R source initiale
 *  \param S premier tableau trié
 *  \param m taille du tableau S
 *  \param T second tableau trié
 */
void fusion(Patient* R[], int n, Patient* S[], int m, Patient* T[]);

/** \brief Trie un tableau de patients par fusion
 *  \param T tableau de pointeurs vers Patient
 *  \param n nombre d'éléments
 */
void trieFusion(Patient* T[], int n);

/** Fonctions pour la file (salle d'attente) */
/** \brief Crée une file vide
 *  \return FilePat initialisée
 */
FilePat salleAttVide(void);

/** \brief Indique si une file est vide
 *  \param f la file
 *  \return TRUE si vide, FALSE sinon
 */
Booleen estSalleAttVide(FilePat f);

/** \brief Ajoute un patient en fin de file
 *  \param f file courante
 *  \param p patient (copie)
 *  \return file mise à jour
 */
FilePat enfiler(FilePat f, Patient p);

/** \brief Retire le premier élément de la file
 *  \param f file courante
 *  \return file mise à jour
 */
FilePat defiler(FilePat f);

/** \brief Affiche le contenu de la file (console)
 *  \param f file à afficher
 */
void afficherFile(FilePat f);

/** \brief Récupère le patient en tête de file (sans le supprimer)
 *  \param f file
 *  \return Patient en tête
 */
Patient recupererPatient(FilePat f);

/** \brief Crée et retourne une liste de praticiens vide (NULL)
 *  \return ListePrat vide
 */
ListePrat listePraticiensVide(void);

/** \brief Teste si une liste de praticiens est vide
 *  \param l liste à tester
 *  \return TRUE si vide, FALSE sinon
 */
Booleen estListePratVide(ListePrat l);

/** \brief Ajoute un praticien en tête de liste
 *  \param l liste existante
 *  \param prat praticien à insérer
 *  \return nouvelle tête de liste
 */
ListePrat ajouterPratEnTete(ListePrat l, Praticien prat);

/** \brief Supprime le praticien en tête de liste
 *  \param l liste existante (non vide)
 *  \return nouvelle tête de liste
 */
ListePrat supprimerPratEnTete(ListePrat l);

/** \brief Supprime le praticien dont le nom correspond
 *  \param l liste de praticiens
 *  \param nom nom du praticien à supprimer
 *  \return liste mise à jour
 */
ListePrat supprimerPrat(ListePrat l, char* nom);

/** \brief Affiche les praticiens d'une spécialité
 *  \param l liste de praticiens
 *  \param spe nom de la spécialité (chaine)
 */
void afficherPraticiensSpe(ListePrat l, char* spe);

/** \brief Affiche les spécialités et praticiens du centre
 *  \param centre pointeur vers le centre médical
 */
void afficherCentre(CentreMedical *centre);

/** Fonctions de gestion des praticiens et du centre */
/** \brief Saisie interactive d'un praticien
 *  \param confirm pointeur booléen renseigné à TRUE si l'utilisateur confirme
 *  \return le praticien saisi (initialisé)
 */
Praticien saisirPraticien(Booleen *confirm);

/** \brief Ajoute un praticien au centre (interaction incluse)
 *  \param centre pointeur vers le centre médical
 */
void ajouterPraticienCentre(CentreMedical *centre);

/** \brief Indique si un praticien existe dans la liste
 *  \param l liste de praticiens
 *  \param nom nom recherché
 *  \return TRUE si trouvé, FALSE sinon
 */
Booleen existePraticienDansSpe(ListePrat l, char *nom);

/** \brief Supprime un praticien du centre (interaction incluse)
 *  \param centre pointeur vers le centre médical
 */
void supprimerPraticienCentre(CentreMedical *centre);

/** \brief Libère les ressources associées à un praticien
 *  \param prat pointeur vers le praticien
 */
void libererPraticien(Praticien *prat);

/** \brief Recherche un praticien par son nom dans une liste
 *  \param l liste de praticiens
 *  \param nomPrat nom recherché
 *  \return pointeur vers le praticien ou NULL
 */
Praticien *rechercherPraticienParNom(ListePrat l, char *nomPrat);

/** \brief Affiche les praticiens disponibles pour une spécialité
 *  \param l liste de praticiens
 *  \param nomSpe nom de la spécialité
 */
Booleen afficherPraticiensDispo(ListePrat l, const char *nomSpe);

/** \brief Affiche les praticiens disponibles d'une spécialité dans le centre
 *  \param centre pointeur vers le centre médical
 *  \param nomSpe nom de la spécialité
 *  \return TRUE si succes, FALSE sinon
 */
void afficherPratDispoParSpe(CentreMedical *centre, const char *nomSpe);


/* Fonctions pour gérer les spécialités */
/** \brief Recherche l'index d'une spécialité dans le centre
 *  \param centre pointeur vers le centre
 *  \param nomSpe nom de la spécialité recherchée
 *  \return index (>=0) si trouvée, -1 sinon
 */
int rechercherSpecialite(CentreMedical *centre, const char *nomSpe);

/** \brief Supprime une spécialité à l'index donné
 *  \param centre pointeur vers le centre
 *  \param index index de la spécialité à supprimer
 */
void supprimerSpecialite(CentreMedical *centre, int index);

/** \brief Affiche les spécialités triées lexicographiquement
 *  \param centre pointeur vers le centre
 */
void afficherSpeTriLexico(CentreMedical *centre);

/* Fonctions utilitaires pour trier les spécialités */
/** \brief Tri par échange des spécialités (ordre lexicographique)
 *  \param tab tableau de pointeurs vers Specialite
 *  \param n nombre d'éléments
 */
void triEchangeSpeLexico(Specialite *tab[], int n);

/** \brief Échange deux éléments d'un tableau de spécialités
 *  \param tab tableau
 *  \param i indice 1
 *  \param j indice 2
 */
void echanger(Specialite *tab[], int i, int j);

/** \brief Indique si un élément est plus grand que les autres selon le critère
 *  \param tab tableau de spécialités
 *  \param n nombre d'éléments
 *  \return indice de l'élément "plus grand" ou -1
 */
int plusGrand(Specialite *tab[], int n);



/* Fonctions pour créer / gérer les patients */
/** \brief Crée un Patient à partir des éléments fournis
 *  \param nom nom du patient
 *  \param numSecu numéro de sécurité sociale (chaîne)
 *  \param derniereVisite date de dernière visite
 *  \return Patient struct rempli
 */
Patient creerPatient(const char *nom, const char *numSecu, Date derniereVisite);

/** \brief Lance une saisie interactive d'un patient
 *  \return Patient saisi
 */
Patient saisirPatient(void);

/** \brief Gère l'arrivée d'un patient dans le centre (interaction)
 *  \param centre pointeur vers le centre médical
 */
void gererArriveePatient(CentreMedical *centre);

/** \brief Tente d'ajouter un patient à la patientèle d'un praticien
 *  \param prat pointeur vers le praticien
 *  \param pat patient à ajouter
 *  \param nomPrat nom du praticien (pour message)
 *  \return TRUE si ajouté, FALSE sinon
 */
Booleen tenterAjoutPatient(Praticien *prat, Patient pat, const char *nomPrat);

/** \brief Saisie et vérification d'une spécialité
 *  \param centre pointeur vers le centre
 *  \param nomSpe buffer pour stocker le nom saisi
 *  \param index pointeur pour stocker l'index trouvé
 *  \return TRUE si spécialité existante (ou ajoutée), FALSE sinon
 */
Booleen saisirEtVerifierSpecialite(CentreMedical *centre, char *nomSpe, int *index);

/** \brief Gére un patient suivi (ajoute à la patientèle si possible)
 *  \param spe spécialité
 *  \param pat patient
 *  \return TRUE si succes
 */
Booleen gererPatientSuivi(Specialite *spe, Patient pat);

/** \brief Gère un patient non suivi (création de praticien/nouvelle spe si nécessaire)
 *  \param spe spécialité (peut être NULL si non trouvée)
 *  \param nomSpe nom de la spécialité
 *  \param pat patient
 */
void gererPatientNonSuivi(Specialite *spe, char *nomSpe, Patient pat);

/** \brief Gère l'arrivée d'un patient (alias) */
void gererArriveePatient(CentreMedical *centre);


/* Fonctions de consultation et modification de la patientèle */
/** \brief Met à jour la date de dernière visite d'un patient
 *  \param prat praticien
 *  \param numSecu numéro de sécurité sociale du patient
 */
void MAJDateDerVisite(Praticien *prat, const char *numSecu);

/** \brief Appelle (retire de la file) le prochain patient pour le praticien
 *  \param prat praticien
 */
void appelerPatient(Praticien *prat);

/** \brief Recherche un patient par numéro de sécurité sociale
 *  \param prat praticien
 *  \param numSecu numéro recherché
 *  \return pointeur vers Patient ou NULL
 */
Patient *rechercherPatientParNumSecu(Praticien *prat, const char *numSecu);

/** \brief Supprime un patient par numéro de sécurité sociale
 *  \param p praticien
 *  \param numeroSecu numéro de sécurité sociale
 *  \return TRUE si supprimé, FALSE sinon
 */
Booleen supprimerPatientParNSS(Praticien *p, const char *numeroSecu);

/** \brief Affiche la patientèle triée par date
 *  \param prat praticien
 */
void affichePatienteleDate(Praticien *prat);

/** \brief Affiche la patientèle triée lexicographiquement
 *  \param prat praticien
 */
void affichPatientelLexico(Praticien *prat);

/** \brief Affiche les patients n'ayant pas visité depuis une date de référence
 *  \param prat praticien
 *  \param dateRef date de référence
 */
void afficherPatientsPasVenusDepuis(Praticien *prat, Date dateRef);

/** \brief Supprime les patients n'ayant pas visité depuis dateRef
 *  \param prat praticien
 *  \param dateRef date de référence
 */
void supprimerPatientsPasVenusDepuis(Praticien *prat, Date dateRef);


/* Utilitaires pour la saisie et la gestion de chaînes/dates */
/** \brief Vide le buffer stdin jusqu'au prochain '\n' */
void viderBuffer(void);

/** \brief Nettoie une chaîne lue par fgets (supprime le '\n')
 *  \param chaine buffer contenant la chaîne
 *  \param taille taille du buffer
 */
void nettoyerSaisieFgets(char *chaine, int taille);

/** \brief Met en majuscule la première lettre du nom (et minuscule le reste)
 *  \param nom chaîne modifiée en place
 */
void capitaliserNom(char *nom);

/** \brief Saisie d'une date (interactive)
 *  \return Date saisie
 */
Date saisirDate();

/** \brief Crée une Date à partir des composants
 *  \param jour jour
 *  \param mois mois
 *  \param annee année
 *  \return Date construite
 */
Date creerDate(int jour, int mois, int annee);

/** \brief Renvoie une date nulle (0/0/0)
 *  \return Date nulle
 */
Date dateNulle(void);

/** \brief Demande une saisie oui/non à l'utilisateur
 *  \param message message affiché
 *  \return TRUE si oui, FALSE sinon
 */
Booleen saisieOui(const char message[]);
void attendreEntree(void);


/* Menus d'interaction (affichage) */
/** \brief Affiche le menu principal */
void afficherMenuPrincipal(void);

/** \brief Affiche le menu secrétaire */
void afficherMenuSecretaire(void);

/** \brief Affiche le menu praticien */
void afficherMenuPraticien(void);

/* Entrée / sortie (sauvegarde / chargement) */
/** \brief Écrit un patient dans le flux (format interne)
 *  \param fs flux de sortie
 *  \param p pointeur vers le patient
 */
void ecrire1Patient(FILE *fs, Patient *p);

/** \brief Écrit la patientèle d'un praticien dans le flux
 *  \param fs flux de sortie
 *  \param prat pointeur vers le praticien
 */
void ecrirePatientele(FILE *fs, Praticien *prat);

/** \brief Écrit la file d'attente d'un praticien dans le flux
 *  \param fs flux de sortie
 *  \param SalleAtt file d'attente à écrire
 */
void ecrireSalleDatt(FILE *fs, FilePat SalleAtt);

/** \brief Écrit les informations principales d'un praticien
 *  \param fs flux de sortie
 *  \param prat pointeur vers le praticien
 */
void ecrire1Praticien(FILE *fs, Praticien *prat);

/** \brief Écrit les premiers \c nbPrat praticiens d'une spécialité dans le flux
 *  \param fs flux de sortie
 *  \param spe pointeur vers la spécialité
 *  \param nbPrat nombre de praticiens à écrire
 */
void ecrireListePrat(FILE *fs, Specialite *spe, int nbPrat);

/** \brief Écrit une spécialité (nom et praticiens) dans le flux
 *  \param fs flux de sortie
 *  \param spe pointeur vers la spécialité
 */
void ecrire1Specialite(FILE *fs, Specialite *spe);

/** \brief Écrit le centre complet dans le flux
 *  \param fs flux
 *  \param centre pointeur vers le centre
 */
void ecrireCentre(FILE *fs, CentreMedical* centre);

/** \brief Sauvegarde le centre dans le fichier nommé
 *  \param centre pointeur vers le centre
 *  \param nomFichier nom du fichier de sauvegarde
 *  \return 1 si succès, 0 sinon
 */
int sauvegardeCentre(CentreMedical *centre, const char *nomFichier);

/** \brief Lit un patient à partir d'un flux (format interne)
 *  \param f flux d'entrée
 *  \return Patient lu (valeur)
 */
Patient lire1PatientValeur(FILE *f);

/** \brief Lit un patient à partir d'un flux et renvoie un pointeur alloué
 *  \param f flux d'entrée
 *  \return pointeur vers un Patient alloué (malloc) - à libérer par l'appelant
 */
Patient *lire1PatientPtr(FILE *f);

/** \brief Lit une file d'attente depuis le flux
 *  \param f flux d'entrée
 *  \return FilePat initialisée contenant les patients lus
 */
FilePat lireSalleDatt(FILE *f);

/** \brief Lit un praticien (nom, nbPat, nbMax, patientèle et file)
 *  \param f flux d'entrée
 *  \return Praticien initialisé (valeur)
 */
Praticien lire1Praticien(FILE *f);

/** \brief Lit \c nbPrat praticiens et construit une liste
 *  \param f flux d'entrée
 *  \param nbPrat nombre de praticiens à lire
 *  \return ListePrat contenant les praticiens lus
 */
ListePrat lireListePrat(FILE *f, int nbPrat);

/** \brief Lit une spécialité (nom puis praticiens)
 *  \param f flux d'entrée
 *  \return pointeur vers Specialite (malloc) - à libérer par l'appelant
 */
Specialite *lireSpecialite(FILE *f);

/** \brief Lit un centre depuis le flux
 *  \param f flux d'entrée
 *  \return pointeur vers CentreMedical (malloc) ou NULL
 */
CentreMedical* lireCentre(FILE *f);

/** \brief Charge le centre depuis un fichier
 *  \param nomfich chemin du fichier
 *  \return pointeur vers CentreMedical (malloc) ou NULL
 */
CentreMedical* chargementCentre(char* nomfich);

/* Libération mémoire */
/** \brief Libère la mémoire allouée pour un patient
 *  \param pat pointeur vers le patient (malloc)
 */
void libererPatient(Patient *pat);

/** \brief Libère les ressources allouées pour un praticien
 *  \param prat pointeur vers le praticien (libère la patientèle et la file)
 */
void libererPraticien(Praticien *prat);

/** \brief Libère tous les praticiens d'une liste
 *  \param l liste de praticiens (chaque praticien est libéré et les maillons aussi)
 */
void libererListePraticien(ListePrat l);

/** \brief Libère une spécialité (praticiens + structure)
 *  \param spe pointeur vers la spécialité (malloc)
 */
void libererSpecialite(Specialite *spe);

/** \brief Libère l'ensemble du centre médical (spécialités et praticiens)
 *  \param centre pointeur vers le centre (malloc)
 */
void libererCentre(CentreMedical *centre);
