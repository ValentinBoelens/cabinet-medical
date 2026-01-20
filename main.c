
#include "fonction.h"

void gestion_AfficherPratDispoParSpe(CentreMedical* centre){
    char nomSpe[30];
    printf("\nSpécialité : ");
    viderBuffer();
    fgets(nomSpe, sizeof(nomSpe), stdin);
    nettoyerSaisieFgets(nomSpe, sizeof(nomSpe));
    capitaliserNom(nomSpe);
    afficherPratDispoParSpe(centre, nomSpe);
}

int saisirChoix(void) {
    int n;
    if (scanf("%d", &n) != 1) {
        viderBuffer();
        return -1;
    }
    return n;
}

Booleen ouvrirSessionPrat(CentreMedical *centre, Praticien **prat){
    char nomPrat[30];
    char nomSpe[30];
    int index;

    if(!saisirEtVerifierSpecialite(centre, nomSpe, &index)){
        printf("\nErreur : spécialité inconnue\n");
        return FALSE;
    }
    printf("\nSaisir le nom du praticien : ");
    fgets(nomPrat, sizeof(nomPrat), stdin);
    nettoyerSaisieFgets(nomPrat, sizeof(nomPrat));
    capitaliserNom(nomPrat);
    *prat = rechercherPraticienParNom(centre->specialites[index]->listePrat, nomPrat);
    if(*prat == NULL){
        printf("\nErreur : Aucun Dr. %s en %s\n", nomPrat, nomSpe);
        return FALSE;
    }
    printf("\nCONNEXION\n");
    return TRUE;
}

void gestion_SupprimerPatient(Praticien *prat){
    char noSecu[16];
    Patient *pat;
    viderBuffer();
    printf("\nSaisir numéro de sécurité social : ");
    fgets(noSecu, sizeof(noSecu), stdin);
    nettoyerSaisieFgets(noSecu, sizeof(noSecu));
    if(!supprimerPatientParNSS(prat, noSecu)){
        printf("\nPatient %s non trouvé, suppression impossible\n", pat->nom);
        return;
    }
    printf("\nPatient : %s supprimé de la patientèle\n");
}

void gestion_afficherPatPasVenusDepuis(Praticien *prat){
    Date d = saisirDate();
    afficherPatientsPasVenusDepuis(prat, d);
}

void gestion_nettoyagePatientele(Praticien *prat){
    Date d = saisirDate();
    supprimerPatientsPasVenusDepuis(prat, d);
}







void globale_secretaire(CentreMedical *centre){
    int choix;

    while(1){
        system("clear");
        afficherMenuSecretaire();
        choix = saisirChoix();

        switch(choix){
            case 0:
                return;
            case 1:
                system("clear");
                ajouterPraticienCentre(centre);
                attendreEntree();
                break;
            case 2:
                system("clear");
                supprimerPraticienCentre(centre);
                attendreEntree();
                break;
            case 3:
                system("clear");
                afficherSpeTriLexico(centre);
                attendreEntree();
                break;
            case 4:
                system("clear");
                gestion_AfficherPratDispoParSpe(centre);
                attendreEntree();
                break;
            case 5:
                system("clear");
                afficherCentre(centre);
                attendreEntree();
                break;
            case 6:
                system("clear");
                gererArriveePatient(centre);
                attendreEntree();
                break;
            default:
                printf("\nChoix invalide, veuillez réessayer\n");
                system("sleep 1");
        }
    }
}



void globale_praticien(CentreMedical *centre){
    int choix;
    Praticien *prat=NULL;
    system("clear");
    if(!ouvrirSessionPrat(centre, &prat))
        return;
    
    while(1){
        system("clear");
        printf("\nSESSION EN COURS : Dr. %s", prat->nom);
        afficherMenuPraticien();
        choix = saisirChoix();

        switch(choix){
            case 0:
                printf("\nDECONNEXION");
                return;
            case 1:
                system("clear");
                appelerPatient(prat);
                attendreEntree();
                break;
            case 2:
                system("clear");
                affichPatientelLexico(prat);
                attendreEntree();
                break;
            case 3:
                system("clear");
                affichePatienteleDate(prat);
                attendreEntree();
                break;
            case 4:
                system("clear");
                gestion_afficherPatPasVenusDepuis(prat);
                attendreEntree();
                break;
            case 5:
                system("clear");
                gestion_SupprimerPatient(prat);
                attendreEntree();
                break;
            case 6:
                system("clear");
                gestion_nettoyagePatientele(prat);
                attendreEntree();
                break;
            default:
                printf("\nChoix invalide, veuillez réessayer\n");
                system("sleep 1");
        }
    }
}


void globale(void){
    CentreMedical *centre;
    centre = chargementCentre("centreTest.txt");
    int choix;
    while(1){
        system("clear");
        afficherMenuPrincipal();
        choix = saisirChoix();

        switch(choix){
            case 0:
                sauvegardeCentre(centre, "centreTest.txt");
                printf("\nDonnées sauvegardées\n");
                return;
            case 1:
                globale_secretaire(centre);
                break;
            case 2:
                globale_praticien(centre);
                break;
            default:
                printf("\nChoix invalide, veuillez réessayer.\n");
                system("sleep 1");
        }
    }
}



int main(void){
    globale();
    return 0;
}

