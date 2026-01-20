#include "fonction.h"

//////////////////////
//Tableau Patientele//
//////////////////////

//A utiliser partout ou on crée un praticien
// initialise un tableau staique de pointeur sur des patients à la valeur NULL et une salle d'attente vide (file)
void initPraticien(Praticien *p, int nbMaxPat) {
    p->nbMaxPat = nbMaxPat;
    p->nbPat = 0;

    p->patientel =(Patient **)malloc(nbMaxPat * sizeof(Patient *));
    if (p->patientel == NULL) {
        printf("Erreur malloc patientel\n");
        exit(1);
    }

    for (int i = 0; i < nbMaxPat; i++)
        p->patientel[i] = NULL;

    p->salleDattente = salleAttVide();
}

int comparerDates(Date d1, Date d2) {
    if (d1.annee != d2.annee)
        return d1.annee - d2.annee;
    if (d1.mois != d2.mois)
        return d1.mois - d2.mois;
    return d1.jour - d2.jour;
}


// recherche dichotomique - position d'insertion dans une liste 
// triée par ordre décroissant (date la plus récente en premier)
int positionInsertionPatient(Patient **tab, int n, Patient *p) {
    int gauche = 0;
    int droite = n - 1;

    while (gauche <= droite) {
        int milieu = (gauche + droite) / 2;
        int cmp = comparerDates(tab[milieu]->derniere_visite, p->derniere_visite);

        if (cmp == 0)
            return milieu;
        if (cmp > 0)
            gauche = milieu + 1;
        else
            droite = milieu - 1;
    }
    return gauche;
}

//Ajouter patient dans tableau trié par date ordre décroissant

Booleen ajouterPatientDansPatientele(Praticien *p, Patient *pat) {
    if (p->nbPat >= p->nbMaxPat)
        return FALSE;

    int pos = positionInsertionPatient(p->patientel, p->nbPat, pat);

    for (int i = p->nbPat; i > pos; i--)
        p->patientel[i] = p->patientel[i - 1];

    p->patientel[pos] = pat;
    p->nbPat++;
    return TRUE;
}






// supprimer patient par num de securite sociale

Booleen supprimerPatientParNSS(Praticien *p, const char *numeroSecu) {
    for (int i = 0; i < p->nbPat; i++) {
        if (strcmp(p->patientel[i]->numero_sec_social, numeroSecu) == 0) {
            free(p->patientel[i]);
            for (int j = i; j < p->nbPat - 1; j++) {
                p->patientel[j] = p->patientel[j + 1];
            }
            p->nbPat--;
            return TRUE;
        }
    }
    return FALSE;
}




void viderBuffer(void){
	while(getchar() != '\n');
}

void nettoyerSaisieFgets(char *chaine, int taille) {
    if (strlen(chaine) > 0 && chaine[strlen(chaine) - 1] == '\n')
        chaine[strlen(chaine) - 1] = '\0';
}


///////////////////
//INITIALISATIONS//
///////////////////



FilePat salleAttVide(void)
{
    FilePat f;
    f.deb = NULL;
    f.fin = NULL;
    return f;
}


ListePrat listePraticiensVide(void)
{
    return NULL;
}

//////////////////
//FONCTIONS FILE//
//////////////////

Booleen estSalleAttVide(FilePat f){
    return (f.deb == NULL && f.fin == NULL);
}

FilePat enfiler(FilePat f, Patient p){
    MaillonPat *m;
    m = (MaillonPat*) malloc(sizeof(MaillonPat));
    if (m == NULL) {
        printf("Problème malloc\n");
        exit(1);
    }
    m->patient = p;
    m->suiv = NULL;
    if (estSalleAttVide(f)){
        f.deb = m;
        f.fin = m;
        return f;
    }
    f.fin->suiv = m;
    f.fin = m;
    return f;
}

FilePat defiler(FilePat f)
{
    MaillonPat *m;
    if (estSalleAttVide(f))
    {
        printf("opération interdite : file vide\n");
        exit(1);
    }
    if (f.fin == f.deb)
    {
        free(f.deb);
        return salleAttVide();
    }
    m = f.deb;
    f.deb = f.deb->suiv;
    free(m);
    return f;
}

void afficherFile(FilePat f){
    int i = 1;
    MaillonPat *courant = f.deb;

    if (courant == NULL) {
        printf("La file d'attente est vide\n\n");
        return;
    }

    while(courant != NULL){
        printf("No%d\t%s\t%s\t%d/%d/%d\n", 
				i,
              	courant->patient.nom,
               	courant->patient.numero_sec_social,
               	courant->patient.derniere_visite.jour,
               	courant->patient.derniere_visite.mois,
               	courant->patient.derniere_visite.annee);
        courant = courant->suiv;
        i++;
    }
    printf("\n");
}

int longueurSalleAtt(FilePat f){
    int nb=0;
    if(estSalleAttVide(f))
        return nb;
    while(f.deb != NULL){
        nb +=1;
        f.deb = f.deb->suiv;
    }
    return nb;
}

Patient recupererPatient(FilePat f){
    if(estSalleAttVide(f)){
        printf("\nxxx Erreur : salle d'attente vide xxx\n");
        exit(1);
    }
    return f.deb->patient;
}



void affichePatienteleDate(Praticien *prat){
    if (prat->nbPat == 0){
        printf("\nLa patientèle est vide\n");
    }
    printf("\n\nListe des patients (ordre lexicographique)\n");
    printf("\n  %-33s%-17s%-15s\n", "Nom","No Secu.","Der. visite");
    printf("  =============================================================\n");
    for (int i = 0; i < prat->nbPat; i++) {
    printf("  %-30s │ %-15s │ %02d/%02d/%04d\n",
           prat->patientel[i]->nom,
           prat->patientel[i]->numero_sec_social,
           prat->patientel[i]->derniere_visite.jour,
           prat->patientel[i]->derniere_visite.mois,
           prat->patientel[i]->derniere_visite.annee);

    printf("  ─────────────────────────────────────────────────────────────\n");
    }
}

///////////////////////////////
//FONCTIONS PRATICIENS LISTES//
///////////////////////////////

Booleen estListePratVide(ListePrat l){
    return l == NULL;
}

ListePrat supprimerPratEnTete(ListePrat l)
{
    MaillonPrat *m;
    if (estListePratVide(l))
    {
        printf("opération interdite : liste vide\n");
        exit(1);
    }
    m = l->suiv;
    free(l);
    return m;
}

ListePrat supprimerPrat(ListePrat l, char* nom)
{
    if(l == NULL)
    {
        return l;
    }
    if (strcmp(nom, l->prat.nom) == 0)
    {
        return supprimerPratEnTete(l);
    }
    l->suiv = supprimerPrat(l->suiv, nom);
    return l;
}

ListePrat ajouterPratEnTete(ListePrat l, Praticien prat){
    MaillonPrat *m;

    m = (MaillonPrat*) malloc(sizeof(MaillonPrat));
    if (m == NULL){
        printf("Problème malloc\n");
        exit(1);
    }
    m->prat = prat;
    m->suiv = l;
    return m;
}

int longueurListePrat(ListePrat l){
    int i=0;
    while(l != NULL){
        i++;
        l = l->suiv;
    }
    return i;
}

void afficherPraticiensSpe(ListePrat l, char* spe)
{	
	if(estListePratVide(l)){
		printf("Aucun praticien dans cette spécialité\n");
		return;
	}
    printf("\n  | %-30s%-30s%-17s|\n", "SPECIALITE", "NOM", "NB_PATIENTS");
    printf("==+==============================================================================+==\n");
    while(l != NULL)
    {
        printf("  | %-30sDr. %-30s%-2d/%-9d |\n", spe, l->prat.nom, l->prat.nbPat, l->prat.nbMaxPat);
        printf("--+------------------------------------------------------------------------------+--\n");
        l = l->suiv;
    }
}

void afficherCentre(CentreMedical *centre) {
    printf("=== Centre Médical ===\n");

    for (int i = 0; i < centre->nbSpecialites; i++) {
        printf("\nSpécialité : %s\n", centre->specialites[i]->nom);
        afficherPraticiensSpe(centre->specialites[i]->listePrat, centre->specialites[i]->nom);
    }
}

int saisirEntierPositif(void) {
    int n;
    while (1) {
        if (scanf("%d", &n) != 1 || n <= 0) {
            viderBuffer();
            printf("Erreur de saisie, entrer un entier positif : ");
            continue;
        }
        viderBuffer();
        return n;
    }
}


Praticien saisirPraticien(Booleen *confirm) {
    Praticien prat;

    printf("\nNom du praticien : ");
    fgets(prat.nom, sizeof(prat.nom), stdin);
    nettoyerSaisieFgets(prat.nom, sizeof(prat.nom));
    capitaliserNom(prat.nom);

    printf("\nSaisir le nombre de patients max : ");
    int nbMax = saisirEntierPositif();

    initPraticien(&prat, nbMax);

    if (saisieOui("\nValider la saisie ? (o/n) : "))
        *confirm = TRUE;
    else
        *confirm = FALSE;

    return prat;
}


int rechercherSpecialite(CentreMedical *centre, const char *nomSpe){
	for (int i=0; i<centre->nbSpecialites; i++){
		if(strcmp(centre->specialites[i]->nom, nomSpe) == 0)
			return i;
	}
	return -1;
}


void ajouterPratNouvSpe(CentreMedical *centre, char *nomSpe, Praticien prat){
    int pos = centre->nbSpecialites;
    if(pos >= MAX_SPECIALITES){
        printf("\nErreur : impossible d'ajouter une nouvelle spécialité\n");
    }

    centre->specialites[pos] = (Specialite*) malloc(sizeof(Specialite));
    if(centre->specialites[pos] == NULL){
        printf("\nProblème malloc\n");
        exit(1);
    }
	Specialite *nvSpe = centre->specialites[pos];

	strcpy(nvSpe->nom, nomSpe);
	nvSpe->listePrat = listePraticiensVide();
	nvSpe->listePrat = ajouterPratEnTete(nvSpe->listePrat, prat);
	centre->nbSpecialites++;
}

Booleen existePraticienDansSpe(ListePrat l, char *nom){
	while(l != NULL){
		if(strcmp(l->prat.nom, nom) == 0) 
			return TRUE;
		l = l->suiv;
	}
	return FALSE;
}

void ajouterPraticienCentre(CentreMedical *centre){
    Booleen saisieConfirme = FALSE;
    char nomSpe[30];
    int index;
    Praticien prat;

    printf("\nNom de la spécialité : ");
    viderBuffer();
    fgets(nomSpe, 30, stdin);
    nettoyerSaisieFgets(nomSpe, sizeof(nomSpe));
    capitaliserNom(nomSpe);

    index = rechercherSpecialite(centre, nomSpe);
    if (index == -1 && centre->nbSpecialites >= MAX_SPECIALITES) {
        printf("Ajout impossible d'une nouvelle spécialité : maximum déjà atteint\n");
        return;
    }

    prat = saisirPraticien(&saisieConfirme);

    if (!saisieConfirme) {
        printf("\n==Saisie praticien annulée==\n");
        return;
    }

    if (index == -1) {
        ajouterPratNouvSpe(centre, nomSpe, prat);
        printf("\nSpecialité : %s ajoutée\n", nomSpe);
        printf("Dr. %s ajouté\n", prat.nom);
        return;
    }

    if (existePraticienDansSpe(centre->specialites[index]->listePrat, prat.nom)) {
        printf("==Un praticien du même nom existe déjà dans cette spécialité : vérifier la liste==\n");
        return;
    }

    centre->specialites[index]->listePrat = ajouterPratEnTete(centre->specialites[index]->listePrat, prat);
    printf("Dr. %s ajouté à la spécialité %s\n", prat.nom, nomSpe);
}



void supprimerSpecialite(CentreMedical *centre, int index){
    free(centre->specialites[index]);
	for (int i=index; i < centre->nbSpecialites-1; i++){
		centre->specialites[i] = centre->specialites[i+1];
	}
	centre->nbSpecialites--;
}


void supprimerPraticienCentre(CentreMedical *centre){
    char nomSpe[30];
    char nomPrat[30];
    int index;

    if(!saisirEtVerifierSpecialite(centre, nomSpe, &index)){
        printf("\nSpécialité inconnue, suppression impossible\n");
        return;
    }

    printf("Nom du praticien : ");
    fgets(nomPrat, 30, stdin);
    nettoyerSaisieFgets(nomPrat, sizeof(nomPrat));
    capitaliserNom(nomPrat);

    if(!existePraticienDansSpe(centre->specialites[index]->listePrat, nomPrat)){
        printf("\nAucun Dr. %s de spécialité %s : vérifier la saisie\n", nomPrat, nomSpe);
        return;
    }
    if(!saisieOui("\n\nValider la suppression ? (o/n) : ")){
        printf("\nSuppression annulée\n");
        return;
    }
    Praticien *prat = rechercherPraticienParNom(centre->specialites[index]->listePrat, nomPrat);
    if(prat == NULL){
        printf("\nErreur : praticien introuvable suppression impossible\n");
        exit(1);
    }
    libererPraticien(prat);
    centre->specialites[index]->listePrat = supprimerPrat(centre->specialites[index]->listePrat, nomPrat);
    printf("\nSuppression validée : Dr. %s en %s\n", nomPrat, nomSpe);

    if(estListePratVide(centre->specialites[index]->listePrat)){
        supprimerSpecialite(centre, index);
        printf("Plus aucun praticien en %s : spécialité supprimée\n", nomSpe);
    }
}

void afficherSpeTriLexico(CentreMedical *centre){
	triEchangeSpeLexico(centre->specialites, centre->nbSpecialites);
	printf("\n=== CENTRE MÉDICAL : %2d/%d spécialité(s) ===\n", centre->nbSpecialites, MAX_SPECIALITES);

printf("────────────────────────────────────────────\n");

for (int i = 0; i < centre->nbSpecialites; i++) {
    printf("  - %s\n", centre->specialites[i]->nom);
}

printf("────────────────────────────────────────────\n\n");

}

/////////////////////////
//FONCTIONS TRI FUSION//
////////////////////////

void copier(Patient* T[], int i, int j ,Patient* R[])
{
    int re=0;
    for(i;i<j;i++)
    {
        R[re]=T[i];
        re++;
    }
}
void fusion(Patient* R[], int n, Patient* S[], int m, Patient* T[])
{
    int i=0,j=0,k=0;
    while(i<n && j<m)
    {
        if(strcmp(R[i]->nom, S[j]->nom) <= 0)
        {
            T[k] = R[i];
            i = i+1;
            k= k+1;
        }
        else
        {
            T[k]=S[j];
            j = j+1;
            k=k+1;
        }
    }
    while(i<n)
    {
        T[k]=R[i];
        i = i+1;
        k = k+1;
    }
    while(j<m)
    {
        T[k]=S[j];
        k = k+1;
        j = j+1;
    }
}

void trieFusion(Patient* T[], int n)
{
    if(n<=1)
        return;
    Patient **R , **S;
    R=(Patient **)malloc((n/2)*sizeof(Patient*));
    S=(Patient **)malloc((n-n/2)*sizeof(Patient*));
    if(R==NULL||S==NULL)
    {
        printf("Erreur malloc\n");
        exit(1);
    }
    copier(T,0,n/2,R);
    copier(T,n/2,n,S);
    trieFusion(R,n/2);
    trieFusion(S,n-n/2);
    fusion(R,n/2,S,n-n/2,T);
    free(R);
    free(S);
}


void affichPatientelLexico(Praticien *prat)
{   
    Patient **copie = malloc(prat->nbPat* sizeof(Patient *));
    if (copie == NULL) {
        printf("Problème malloc\n");
        exit(1);
    }
    for (int i = 0; i < prat->nbPat; i++) {
        copie[i] = prat->patientel[i];
    }

    trieFusion(copie, prat->nbPat);

    if (prat->nbPat == 0){
        printf("\nLa patientèle est vide\n");
    }
    printf("\n\nListe des patients (ordre lexicographique)\n");
    printf("\n  %-33s%-17s%-15s\n", "Nom","No Secu.","Der. visite");
    printf("  =============================================================\n");
    for (int i = 0; i < prat->nbPat; i++) {
    printf("  %-30s │ %-15s │ %02d/%02d/%04d\n",
           copie[i]->nom,
           copie[i]->numero_sec_social,
           copie[i]->derniere_visite.jour,
           copie[i]->derniere_visite.mois,
           copie[i]->derniere_visite.annee);

    printf("  ─────────────────────────────────────────────────────────────\n");
}

    free(copie);

}
/////////////////////////////
//FONCTIONS TRI PAR ECHANGE//
/////////////////////////////

void triEchangeSpeLexico(Specialite *tab[], int n){
	int idx_pge;
	while(n>1){
		idx_pge = plusGrand(tab, n);
		echanger(tab, idx_pge, n-1);
		n = n-1;
	}
}

void echanger(Specialite *tab[], int i, int j){
	Specialite aux;
	aux = *tab[i];
	*tab[i] = *tab[j];
	*tab[j] = aux;
}

int plusGrand(Specialite *tab[], int n){
	int idx_pge = 0;
	int i;
	for(i=1; i < n; i++){
		if(strcmp(tab[i]->nom, tab[idx_pge]->nom) > 0)
			idx_pge = i;
	}
	return idx_pge;
}


//affiche praticiens disponibles dans une spé donnée à l'arrivee d'un patient non suivi
// ou informe qu'aucun praticien n'est dispo dans cette spécialité
Booleen afficherPraticiensDispo(ListePrat l, const char *nomSpe){
	Booleen trouve = FALSE;
	printf("\n  | %-30s%-30s%-17s|\n", "SPECIALITE", "NOM", "NB_PATIENTS");
    printf("==+==============================================================================+==\n");
	while(l != NULL){
		if(l->prat.nbPat < l->prat.nbMaxPat) {
    		printf("  | %-30sDr. %-30s%-2d/%-9d |\n", nomSpe, l->prat.nom, l->prat.nbPat, l->prat.nbMaxPat);
        	printf("--+------------------------------------------------------------------------------+--\n");
			trouve = TRUE;
		}
		l = l->suiv;
	}
	if(!trouve){
		printf("\nAucun praticien %s n'accepte de nouveau patient\n", nomSpe);
	}
    return trouve;

}

//Affiche les praticiens disponible dans une specialité donnée avec controle de l'existence de la spécialité
void afficherPratDispoParSpe(CentreMedical *centre, const char *nomSpe){
    int index;
    index = rechercherSpecialite(centre, nomSpe);
    if(index == -1){
        printf("\nSpécialité inexistante\n");
        return;
    }
    printf("\n== Praticiens disponibles en %s ==\n", nomSpe);
    afficherPraticiensDispo(centre->specialites[index]->listePrat, nomSpe);
}


Date creerDate(int jour, int mois, int annee){
    Date d;
    d.jour = jour;
    d.mois = mois;
    d.annee = annee;
    return d;
}

Date dateNulle(void){
    return creerDate(0, 0, 0);
}

Patient creerPatient(const char *nom, const char *numSecu, Date derniereVisite){
    Patient pat;

    strcpy(pat.nom, nom);
    strcpy(pat.numero_sec_social, numSecu);
    pat.derniere_visite = derniereVisite;

    return pat;
}

int majuscule(int c) {
    if (c >= 'a' && c <= 'z')
        return c - 32;
    return c;
}

int minuscule(int c) {
    if (c >= 'A' && c <= 'Z')
        return c + 32;
    return c;
}

void capitaliserNom(char *nom) {
    if (nom[0] != '\0')
        nom[0] = majuscule(nom[0]);

    for (int i = 1; nom[i] != '\0'; i++) {
        if (nom[i - 1] == ' ' || nom[i - 1] == '-' || nom[i - 1] == '\'')
            nom[i] = majuscule(nom[i]);
        else
            nom[i] = minuscule(nom[i]);
    }
}


Patient saisirPatient(void){
    char nom[50];
    char numSecu[16];

    printf("Nom du patient : ");
    fgets(nom, sizeof(nom), stdin);
    nettoyerSaisieFgets(nom, sizeof(nom));
    capitaliserNom(nom);


    printf("Numéro de sécurité sociale : ");
    fgets(numSecu, sizeof(numSecu), stdin);
    nettoyerSaisieFgets(numSecu, sizeof(numSecu));

    return creerPatient(nom, numSecu, dateNulle());
}


Booleen patientDansPatientele(Praticien *prat, const char* num_secu) {
    for(int i = 0; i < prat->nbPat; i++){
        if (strcmp(prat->patientel[i]->numero_sec_social, num_secu) == 0)
            return TRUE;
    }
    return FALSE;
}

Booleen saisieOui(const char message[]) {
    char c;
    while (1) {
        printf("%s", message);
        if (scanf(" %c", &c) == 1) {
            while (getchar() != '\n');
            if (c == 'o' || c == 'O') 
                return TRUE;
            if (c == 'n' || c == 'N') 
                return FALSE;
        }
        printf("Réponse invalide, veuillez entrer 'o' ou 'n'.\n");
    }
}

MaillonPrat *chercherPraticienDispo(ListePrat l){
	while(l != NULL){
		if(l->prat.nbPat < l->prat.nbMaxPat)
			return l;
		l=l->suiv;
	}
	return NULL;
}

Praticien *rechercherPraticienParNom(ListePrat l, char *nomPrat){
    char cpNomPrat[30];
    strcpy(cpNomPrat, nomPrat);
    capitaliserNom(cpNomPrat);
    while (l != NULL){
        if(strcmp(l->prat.nom, cpNomPrat) == 0)
            return &(l->prat);
        l = l->suiv;
    }
    return NULL;
}

Booleen saisirEtVerifierSpecialite(CentreMedical *centre, char *nomSpe, int *index){
    printf("\nVeuillez saisir la spécialité : ");
    viderBuffer();
    fgets(nomSpe, 30, stdin);
    nettoyerSaisieFgets(nomSpe, sizeof(nomSpe));
    capitaliserNom(nomSpe);

    *index = rechercherSpecialite(centre, nomSpe);
    if(*index == -1){
        return FALSE;
    }
    return TRUE;
}

Booleen tenterAjoutPatient(Praticien *prat, Patient pat, const char *nomPrat){
    if(patientDansPatientele(prat, pat.numero_sec_social)
                                                    || prat->nbPat < prat->nbMaxPat){                                               
        prat->salleDattente = enfiler(prat->salleDattente, pat);
        printf("\n=== Patient ajouté en salle d'attente du praticien %s ===\n", nomPrat);
        return TRUE;
    }
    return FALSE;
}

Booleen gererPatientSuivi(Specialite *spe, Patient pat){
    char nomPrat[30];
    Praticien *prat;

    while(1){
        printf("\nNom du praticien : ");
        fgets(nomPrat, sizeof(nomPrat), stdin);
        nettoyerSaisieFgets(nomPrat, sizeof(nomPrat));
        capitaliserNom(nomPrat);

        prat = rechercherPraticienParNom(spe->listePrat, nomPrat);

        if(prat == NULL){
            printf("\nxxx Praticien %s non trouvé en %s xxx\n", nomPrat, spe->nom);

            if(saisieOui("Réessayer ? (o/n) : "))
                continue;

            if(saisieOui("\nChercher un autre praticien disponible ? (o/n)"))
                return FALSE;

            printf("\nxxx Patient non pris en charge xxx\n");
            return TRUE;
        }

        if(tenterAjoutPatient(prat, pat, nomPrat)){
            return TRUE;
        }

        printf("\nxxx Le patient n'est pas suivi par le praticien %s, et ce praticien est complet xxx\n", nomPrat);

        if(saisieOui("\nChercher un autre praticien disponible ? (o/n) : "))
            return FALSE;

        printf("\nxxx Patient non pris en charge xxx\n");
        return TRUE;
    }
}

void gererPatientNonSuivi(Specialite *spe, char *nomSpe, Patient pat){    
    char nomPrat[30];
    Praticien *prat;
    Booleen trouve;
    while(1){
        printf("\nPraticiens disponibles en %s\n", nomSpe);
        trouve =afficherPraticiensDispo(spe->listePrat, nomSpe);
        if (!trouve) return;
        printf("Nom du praticien choisi : ");
        fgets(nomPrat, sizeof(nomPrat), stdin);
        nettoyerSaisieFgets(nomPrat, sizeof(nomPrat));
        capitaliserNom(nomPrat);

        prat = rechercherPraticienParNom(spe->listePrat, nomPrat);

        if(prat == NULL){
            if(saisieOui("\nxxx Saisie incorrect xxx\n\n Réessayer ? (o/n) : "))
                continue;
            return;
        }

        if(prat->nbPat >= prat->nbMaxPat){
            printf("\nxxx Erreur, ce praticien n'accepte pas de nouveau patient xxx\n");
            if(saisieOui("\nEssayer avec un autre praticien ? (o/n) : "))
                continue;
            return;
        }

        prat->salleDattente = enfiler(prat->salleDattente, pat);
        printf("\n=== Patient ajouté en salle d'attente du praticien %s ===\n", nomPrat);
        
        return;
    }
}



void gererArriveePatient(CentreMedical *centre){
    char nomSpe[30];
    int index;
    Patient pat;

    if(!saisirEtVerifierSpecialite(centre, nomSpe, &index)){
        printf("\nxxx Spécialité indisponible, orienter le patient vers un autre centre xxx\n");
        return;
    }

    pat = saisirPatient();

    if(saisieOui("\nLe patient est-il suivi par un praticien du centre ? (o/n) : ")){
        if(gererPatientSuivi(centre->specialites[index], pat))
            return;
    }

    gererPatientNonSuivi(centre->specialites[index], nomSpe, pat);
}

Patient *rechercherPatientParNumSecu(Praticien *prat, const char *numSecu){
    for (int i=0; i<prat->nbPat; i++){
        if(strcmp(prat->patientel[i]->numero_sec_social, numSecu) == 0)
            return prat->patientel[i];
    }
    return NULL;
}

Date saisirDate() {
    Date d;
    while (1) {
        printf("\nSaisir la date (jj/mm/aaaa) : ");
        if (scanf("%d/%d/%d", &d.jour, &d.mois, &d.annee) == 3
                                                    && d.jour >= 1 && d.jour <= 31
                                                    && d.mois >= 1 && d.mois <= 12
                                                    && d.annee >= 2000 && d.annee <= ANNEE_EN_COURS) {
            return d;
        } else {
            printf("\nSaisie invalide, veuillez réessayer\n");
            viderBuffer();
        }
    }
}

void MAJDateDerVisite(Praticien *prat, const char *numSecu) {
    Patient *patient = rechercherPatientParNumSecu(prat, numSecu);

    printf("\nDate de dernière visite : %02d/%02d/%d\n",
           patient->derniere_visite.jour,
           patient->derniere_visite.mois,
           patient->derniere_visite.annee);

    Patient *copie = (Patient *)malloc(sizeof(Patient));
    if (copie == NULL) {
        printf("Problème malloc\n");
        exit(1);
    }
    *copie = *patient;
    supprimerPatientParNSS(prat, numSecu);
    copie->derniere_visite = saisirDate();
    ajouterPatientDansPatientele(prat, copie);

    printf("\nDate de dernière visite mise à jour\n");
}


void appelerPatient(Praticien *prat) {
    if (estSalleAttVide(prat->salleDattente)) {
        printf("\nAucun patient dans votre salle d'attente, Dr. %s. Que diriez-vous d'un petit café...?\n", prat->nom);
        return;
    }

    Patient infoPat = recupererPatient(prat->salleDattente);
    prat->salleDattente = defiler(prat->salleDattente);

    printf("\nPatient appelé : %s\n", infoPat.nom);

    if(patientDansPatientele(prat, infoPat.numero_sec_social)){

        MAJDateDerVisite(prat, infoPat.numero_sec_social);

    }
    else if (saisieOui("\nPremière consultation : ajouter le patient à votre patientèle ? (o/n) : ")) {
                Patient *nouveau = (Patient*)malloc(sizeof(Patient));
                if (nouveau == NULL) {
                    printf("Problème malloc\n");
                    exit(1);
                }
                *nouveau = infoPat;
                nouveau->derniere_visite=saisirDate();
                printf("\nDate enregistrée\n");

                if (!ajouterPatientDansPatientele(prat, nouveau)) {
                    printf("Erreur : impossible d'ajouter le patient à la patientèle\n", nouveau->nom);
                    free(nouveau);
                    exit(1);
                }
                printf("\nPatient ajouté à la patientèle\n");
        }
    printf("\nFin de la consultation\n");
}


void afficherPatientsPasVenusDepuis(Praticien *prat, Date dateRef) {
    int trouve = 0;
    printf("\nPatient qui ne sont pas venus depuis le %02d/%02d/%04d\n\n",
                                        dateRef.jour, dateRef.mois, dateRef.annee);
    printf("\n%-35s%-20s%-15s\n", "Nom","No Secu.","Derniere visite");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < prat->nbPat; i++) {
        if (comparerDates(prat->patientel[i]->derniere_visite, dateRef) < 0) {
    
            printf("%-35s%-20s%0d/%0d/%d\n", 
                    prat->patientel[i]->nom, 
                    prat->patientel[i]->numero_sec_social, 
                    prat->patientel[i]->derniere_visite.jour, 
                    prat->patientel[i]->derniere_visite.mois, 
                    prat->patientel[i]->derniere_visite.annee);

            trouve = 1;
        }
    }
    if (!trouve) {
        printf("\n\nAucun patient correspondant au critères\n");
    }
}




void supprimerPatientsPasVenusDepuis(Praticien *prat, Date dateRef) {
    int i = 0;
    int nbASupprimer;

    while (i < prat->nbPat && comparerDates(prat->patientel[i]->derniere_visite, dateRef) >= 0) {
        i++;
    }

    if (i == prat->nbPat) {
        printf("\nAucun patient correspondant au critère\n");
        return;
    }

    nbASupprimer = prat->nbPat - i;
    printf("\nConfirmer la suppression de %d patient ? (o/n) : ", nbASupprimer);
    if(!saisieOui("")) return;

    for (int j = i; j < prat->nbPat; j++) {
        free(prat->patientel[j]);
    }
    printf("\nSuppression confirmée\n");
    prat->nbPat = prat->nbPat - nbASupprimer;
}

void attendreEntree(void){
    printf("\nPresser <Entrer> pour continuer\n");
    viderBuffer();
    getchar();
}

///////////////////
//AFFICHAGE MENUS//
///////////////////
void afficherMenuPrincipal(void){
    printf("\n+----------------------------+\n");
    printf("|        MENU PRINCIPAL      |\n");
    printf("+----------------------------+\n");
    printf("| 1 - Gestion Secrétaire     |\n");
    printf("| 2 - Gestion Praticien      |\n");
    printf("|                            |\n");
    printf("| 0 - Quitter                |\n");
    printf("+----------------------------+\n");
    printf(" Choix : ");
}

void afficherMenuSecretaire(void){
    printf("\n+--------------------------------------------+\n");
    printf("|               MENU SECRETAIRE              |\n");
    printf("+--------------------------------------------+\n");
    printf("| 1 - Ajouter un nouveau praticien           |\n");
    printf("| 2 - Supprimer un praticien                 |\n");
    printf("| 3 - Afficher les spécialités du centre     |\n");
    printf("| 4 - Afficher prat. disponible selon spé.   |\n");
    printf("| 5 - Afficher le centre                     |\n");
    printf("| 6 - Gérer l'arrivée d'un patient           |\n");
    printf("|                                            |\n");
    printf("| 0 - Retour au menu principal               |\n");
    printf("+--------------------------------------------+\n");
    printf(" Choix : ");
}

void afficherMenuPraticien(void){
    printf("\n+-----------------------------------------+\n");
    printf("|             MENU PRATICIEN              |\n");
    printf("+-----------------------------------------+\n");
    printf("| 1 - Appeler le prochain patient         |\n");
    printf("| 2 - Afficher patientèle (lex)           |\n");
    printf("| 3 - Afficher patientèle (chron)         |\n");
    printf("| 4 - Afficher patients non vus depuis... |\n");
    printf("| 5 - Supprimer un patient (num. sécu.)   |\n");
    printf("| 6 - Nettoyage patientèle                |\n");
    printf("|                                         |\n");
    printf("| 0 - Retour au menu principal            |\n");
    printf("+-----------------------------------------+\n");
    printf(" Choix : ");
}

/////////////////////
//CHARGEMENT CENTRE//
/////////////////////
Patient lire1PatientValeur(FILE *f){
    Patient p;

    fgets(p.nom, 30, f);
    nettoyerSaisieFgets(p.nom, 30);

    fgets(p.numero_sec_social, 16, f);
    nettoyerSaisieFgets(p.numero_sec_social, 16);

    fscanf(f, "%d %d %d",
           &p.derniere_visite.jour,
           &p.derniere_visite.mois,
           &p.derniere_visite.annee);
    fgetc(f);

    return p;
}

Patient *lire1PatientPtr(FILE *f){
    Patient *p = (Patient*)malloc(sizeof(Patient));
    if(p == NULL){
        printf("\nProblème malloc\n");
        exit(1);
    }
    *p = lire1PatientValeur(f);
    return p;
}

void lirePatientele(FILE *f, Praticien *prat){
    for(int i = 0; i < prat->nbPat; i++){
        prat->patientel[i] = lire1PatientPtr(f);
    }
}

FilePat lireSalleDatt(FILE *f){
    FilePat salle = salleAttVide();
    int nbPat;

    fscanf(f, "%d", &nbPat);
    fgetc(f);

    for(int i = 0; i < nbPat; i++){
        Patient p = lire1PatientValeur(f);
        salle = enfiler(salle, p);
    }

    return salle;
}


Praticien lire1Praticien(FILE *f){
    Praticien prat;
    int nbPat;
    fgets(prat.nom, 30, f);
    nettoyerSaisieFgets(prat.nom, 30);

    fscanf(f, "%d %d", &nbPat, &prat.nbMaxPat);
    fgetc(f);

    initPraticien(&prat, prat.nbMaxPat);
    prat.nbPat = nbPat;

    lirePatientele(f, &prat);
    prat.salleDattente = lireSalleDatt(f);

    return prat;
}

ListePrat lireListePrat(FILE *f, int nbPrat){
    ListePrat l = listePraticiensVide();

    for(int i = 0; i < nbPrat; i++){
        Praticien p = lire1Praticien(f);
        l = ajouterPratEnTete(l, p);
    }

    return l;
}


Specialite *lireSpecialite(FILE *f) {
    int nbPrat;
    Specialite *spe =(Specialite *)malloc(sizeof(Specialite));
    if(spe == NULL)
    {
        printf("problème malloc\n");
        exit(1);
    } 
    fgets(spe->nom, 30, f);
    nettoyerSaisieFgets(spe->nom, 30);

    fscanf(f, "%d", &nbPrat);
    fgetc(f);

    spe->listePrat=lireListePrat(f, nbPrat);
    return spe;
}



CentreMedical* lireCentre(FILE *f) {
    CentreMedical *centre;
    centre=(CentreMedical *)malloc(sizeof(CentreMedical));
    if (centre == NULL)
    {
        printf("problème malloc\n");
        exit(1);
    }
    fscanf(f, "%d", &(centre->nbSpecialites));
    fgetc(f);
    
    for (int i = 0; i < centre->nbSpecialites; i++) {
        centre->specialites[i] = lireSpecialite(f);
    }
    return centre;
}

CentreMedical* chargementCentre(char* nomfich)
    {
        FILE * fe = fopen(nomfich,"r");
        if(fe==NULL) 
        {
            printf("\nproblème ouverture fichier en lecture\n");
            exit(1);
        }
        CentreMedical *centre = lireCentre(fe);
        fclose(fe);

        return centre;
    }



/////////////////////
//SAUVEGARDE CENTRE//
/////////////////////
int sauvegardeCentre(CentreMedical *centre, const char *nomFichier){
    FILE* fs = fopen(nomFichier, "w");
    if(fs == NULL){
        printf("Problème d'ouverture en ecriture du fichier");
        exit(1);
    }
    ecrireCentre(fs, centre);
    
    fclose(fs);
    libererCentre(centre);
    return 1;
}

void ecrire1Patient(FILE *fs, Patient *p){
    fprintf(fs, "%s\n", p->nom);
    fprintf(fs, "%s\n", p->numero_sec_social);
    fprintf(fs, "%d %d %d\n", p->derniere_visite.jour,
                                p->derniere_visite.mois,
                                p->derniere_visite.annee);
}

void ecrirePatientele(FILE *fs, Praticien *prat){
    for(int i = 0; i<prat->nbPat; i++){
        ecrire1Patient(fs, prat->patientel[i]);
    }
}

void ecrireSalleDatt(FILE *fs, FilePat SalleAtt){
    int nbPat = longueurSalleAtt(SalleAtt);
    fprintf(fs, "%d\n", nbPat);
    if(estSalleAttVide(SalleAtt)) 
        return;
    while (SalleAtt.deb != NULL){
        ecrire1Patient(fs, &(SalleAtt.deb->patient));
        SalleAtt.deb = SalleAtt.deb->suiv;
    }
}

void ecrire1Praticien(FILE *fs, Praticien *prat){
    fprintf(fs, "%s\n", prat->nom);
    fprintf(fs, "%d %d\n", prat->nbPat, prat->nbMaxPat);
    ecrirePatientele(fs, prat);
    ecrireSalleDatt(fs, prat->salleDattente);
}

void ecrireListePrat(FILE *fs, Specialite *spe, int nbPrat){
    int i=0;
    ListePrat l = spe->listePrat; 
    while (i < nbPrat && l != NULL){
        ecrire1Praticien(fs, &(l->prat));
        l = l->suiv;
        i++;
    }
}

void ecrire1Specialite(FILE *fs, Specialite *spe){
    int nbPrat = longueurListePrat(spe->listePrat);
    fprintf(fs, "%s\n", spe->nom);
    fprintf(fs, "%d\n", nbPrat);
    ecrireListePrat(fs, spe, nbPrat);
}

void ecrireCentre(FILE *fs, CentreMedical* centre){
    fprintf(fs, "%d\n", centre->nbSpecialites);
    for(int i=0; i < centre->nbSpecialites; i++){
        ecrire1Specialite(fs, centre->specialites[i]);
    }
}



//////////////////////
//LIBERATION MEMOIRE//
//////////////////////
void libererPatient(Patient *pat) {
    free(pat);
}

void libererPraticien(Praticien *prat) {

    for (int i = 0; i < prat->nbPat; i++) {
        free(prat->patientel[i]);
    }
    free(prat->patientel);

    MaillonPat *m = prat->salleDattente.deb;
    
    while (m != NULL){
        MaillonPat *tmp = m->suiv;
        free(m);
        m = tmp;
    }
}

void libererListePraticien(ListePrat l){
    while(l != NULL){
        MaillonPrat *tmp = l->suiv;
        libererPraticien(&(l->prat));
        free(l);
        l = tmp;
    }
}

void libererSpecialite(Specialite *spe){
    libererListePraticien(spe->listePrat);
    free(spe);
}

void libererCentre(CentreMedical *centre){
    for(int i=0 ; i < centre->nbSpecialites; i++){
        libererSpecialite(centre->specialites[i]);
    }
    free(centre);
}



