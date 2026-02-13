#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Evenement {
    char date[20];
    char heure[20];
    char lieu[20];
    char titre[30];
    char description[30];
    char categorie[20];
    struct Evenement *suiv;
    struct Evenement *prec;
} event;

event *creer_event(char *date, char *heure, char *lieu, char *titre, char *description, char *categorie){
    event *e1=(event*)malloc(sizeof(event));
    strcpy(e1->date,date);
    strcpy(e1->heure,heure);
    strcpy(e1->lieu,lieu);
    strcpy(e1->titre,titre);
    strcpy(e1->description,description);
    strcpy(e1->categorie,categorie);
    e1->prec =e1->suiv =NULL;
    return e1;
}

event *ajout_debut(event *tete, event *n){
    if(!tete)
        return n;
    n->suiv = tete;
    tete->prec = n;
    return n ;
}

event *ajout_Fin(event *tete, char *date, char *heure, char *lieu, char *titre, char *description, char *categorie){
    if(!tete)
        return tete=creer_event(date,heure,lieu,titre,description,categorie);
    else{
        event *tmp = tete;
         while(tmp->prec){
            tmp = tmp->prec;
         }
         tmp->suiv = creer_event(date,heure,lieu,titre,description,categorie);
    return tete;
    }
}

event *ajout_Apres_event(event *tete, char *date, char *heure, char *lieu, char *titre, char *description, char *categorie, char *categorie_R){
    if(!tete)
        return NULL;
    else{
        event *tmp = tete;
        while(tmp){
            if(strcmp(tmp->categorie,categorie_R)==0){
                event* e1 = creer_event(date,heure,lieu,titre,description,categorie);
                e1->suiv = tmp->suiv;
                e1->prec = tmp;
                if (tmp->suiv) tmp->suiv->prec = e1;
                    tmp->suiv = e1;
            }
        }
    return tete = tmp;
    }
}

void modifier_event(event *tete, char *titre_R) {
    event *tmp = tete;
    while (tmp!=NULL){
        if (strcmp(tmp->titre, titre_R) == 0) {
            printf("\n\nNouvelles valeurs :\n");

            printf("Nouvelle date: ");
            scanf(" %s", tmp->date);

            printf("Nouvelle heure: ");
            scanf(" %s", tmp->heure);

            printf("Nouveau lieu: ");
            scanf(" %s", tmp->lieu);

            printf("Nouveau titre: ");
            scanf(" %s", tmp->titre);

            printf("Nouvelle description: ");
            scanf(" %s", tmp->description);

            printf("Nouvelle categorie: ");
            scanf(" %s", tmp->categorie);

            printf("Evenement modifie.\n");
            return;
        }
        tmp = tmp->suiv;
    }

    printf("Evenement non trouve.\n");
}

void Afficher_event(event *tete){
    if(!tete)
        return ;
    event *tmp = tete;
    int i=1;
    printf("\nLISTE DES EVENEMENTS ! \n\n");
    while(tmp){
        printf("EVENEMENT NUMERO %d\n", i);
        printf("Date       : %s\n", tmp->date);
        printf("Heure      : %s\n", tmp->heure);
        printf("Lieu       : %s\n", tmp->lieu);
        printf("Titre      : %s\n", tmp->titre);
        printf("Description: %s\n", tmp->description);
        printf("Categorie  : %s\n", tmp->categorie);
        printf("------------------------------------------\n");
        tmp = tmp->suiv;
        i++;
    }
    printf("\nFIN DE LA LISTE DES EVENEMENTS !\n");
}

void Afficher_event_Par_Categorie(event *tete, char *categorie){
    if(!tete)
        return ;
    event *tmp = tete;
    int i=1;
    printf("\nLISTE DES EVENEMENTS ! \n\n");
    while(tmp){
        if(strcmp(tmp->categorie,categorie)==0){
        printf("EVENEMENT NUMERO %d\n", i);
        printf("Date       : %s\n", tmp->date);
        printf("Heure      : %s\n", tmp->heure);
        printf("Lieu       : %s\n", tmp->lieu);
        printf("Titre      : %s\n", tmp->titre);
        printf("Description: %s\n", tmp->description);
        printf("Categorie  : %s\n", tmp->categorie);
        printf("------------------------------------------\n");
        }
        tmp = tmp->suiv;
        i++;
    }
    printf("\nFIN DE LA LISTE DES EVENEMENTS !\n");
}

event *Rechercher_Par_date(event *tete, char *date){
    if(!tete)
        return NULL;
    event *tmp = tete;
    while(tmp){
        if(strcmp(tmp->date,date)==0){
         printf("Voici l\'evenement : \n");
         printf("Date : %s\nLieu: %s \nTitre : %s\nHeure : %s \nDescription : %s\nCategorie : %s\n\n ",tmp->date,tmp->lieu,tmp->titre,tmp->heure,tmp->description,tmp->categorie);
         return tmp;
        }
        tmp = tmp->suiv;
    }
        return NULL;
}

event *Rechercher_Par_lieu(event *tete, char *lieu){
    if(!tete)
        return NULL;
    event *tmp = tete;
    while(tmp){
        if(strcmp(tmp->lieu,lieu)==0){
         printf("Voici l\'evenement : \n");
         printf("Date : %s\nLieu: %s \nTitre : %s\nHeure : %s \nDescription : %s\nCategorie : %s\n\n ",tmp->date,tmp->lieu,tmp->titre,tmp->heure,tmp->description,tmp->categorie);
         return tmp;
        }
        tmp = tmp->suiv;
    }
        return NULL;
}

event *Rechercher_Par_titre(event *tete, char *titre){
    if(!tete)
        return NULL;
    event *tmp = tete;
    while(tmp){
        if(strcmp(tmp->titre,titre)==0){
         printf("Voici l\'evenement : \n");
         printf("Date : %s\nLieu: %s \nTitre : %s\nHeure : %s \nDescription : %s\nCategorie : %s\n\n ",tmp->date,tmp->lieu,tmp->titre,tmp->heure,tmp->description,tmp->categorie);
         return tmp;
        }
        tmp = tmp->suiv;
    }
        return NULL;
}

event *Supprimer_event(event *tete, char *titre) {
    if (!tete) {
        printf("La liste est vide.\n");
        return NULL;
    }
    event *tmp = tete;
    while (tmp != NULL && strcmp(tmp->titre, titre) != 0) {
        tmp = tmp->suiv;
    }
    if (!tmp) {
        printf("Evenement introuvable \n\n");
        return tete;
    }
    if (tmp->prec == NULL) {
        tete = tmp->suiv;
        if (tete != NULL) {
            tete->prec = NULL;
        }
    } else {
        tmp->prec->suiv = tmp->suiv;
        if (tmp->suiv != NULL) {
            tmp->suiv->prec = tmp->prec;
        }
    }
    free(tmp);
    printf("Evenement supprime avec succes !!\n\n");
    return tete;
}

void echangerDonnees(event* a, event* b) {
    event temp;
    strcpy(temp.date, a->date);
    strcpy(temp.heure, a->heure);
    strcpy(temp.lieu, a->lieu);
    strcpy(temp.titre, a->titre);
    strcpy(temp.description, a->description);
    strcpy(temp.categorie, a->categorie);

    strcpy(a->date, b->date);
    strcpy(a->heure, b->heure);
    strcpy(a->lieu, b->lieu);
    strcpy(a->titre, b->titre);
    strcpy(a->description, b->description);
    strcpy(a->categorie, b->categorie);

    strcpy(b->date, temp.date);
    strcpy(b->heure, temp.heure);
    strcpy(b->lieu, temp.lieu);
    strcpy(b->titre, temp.titre);
    strcpy(b->description, temp.description);
    strcpy(b->categorie, temp.categorie);
}

void trier_event(event* tete, int critere) {
    if (!tete) return;
    int i;
    event* ptr;
    event* fin = NULL;

    do {
        i = 0;
        ptr = tete;

        while (ptr->suiv != fin) {
            int cmp = 0;

            if (critere == 1)
                cmp = strcmp(ptr->date, ptr->suiv->date);
            else if (critere == 2)
                cmp = strcmp(ptr->heure, ptr->suiv->heure);
            else if (critere == 3)
                cmp = strcmp(ptr->categorie, ptr->suiv->categorie);

            if (cmp > 0) {
                echangerDonnees(ptr, ptr->suiv);
                i = 1;
            }
            ptr = ptr->suiv;
        }
        fin = ptr;
    } while (i);
}

void main() {
    event *s = NULL;
    int choix, nbr, choixAjout, choixrech, choixtri;
    char da1[20],l1[30],t1[30],heure[20],de1[30],h1[20],cat[20];
    char t2[30], t3[30], c1[20];
    char l4[30],d4[30],t4[30];
    char categorie[20];

    do {
        printf("\nMENU PRINCIPAL\n");
        printf("1. Ajout d\'un evenement\n");
        printf("2. Modification d\'un evenement\n");
        printf("3. Suppression d\'un evenement\n");
        printf("4. Recherche d\'un evenement\n");
        printf("5. Afficher les evenements\n");
        printf("6. Affichage des evenements par categories \n");
        printf("7. Options de tri personnalisees\n");
        printf("8. MENU PRINCIPAL \n");
        printf("9. Quitter \n\n");
        printf("Entrez votre choix : ");
        scanf("%d", &choix);
        switch (choix) {
            case 1:
                do {
                    printf("\nEvenement \n");
                    printf("Date (format : jj-mois-aaaa) : ");
                    scanf("%s",da1);
                    printf("Lieu : ");
                    scanf("%s",l1);
                    printf("Titre : ");
                    scanf("%s",t1);
                    printf("Heure (format : hh-mn-ss) : ");
                    scanf("%s",h1);
                    printf("Description : ");
                    scanf("%s",de1);
                    printf("Categorie : ");
                    scanf("%s",cat);
                    s = creer_event(da1,l1,t1,h1,de1,cat);

                    printf("\n\nMENU D\'AJOUT :\n");
                    printf("1. Ajout au debut\n");
                    printf("2. Ajout a la fin\n");
                    printf("3. Ajout apres un evenement specifique\n");
                    printf("4. Retour au menu precedent \n\n");
                    printf("Choix : ");
                    scanf("%d", &choixAjout);
                    getchar();
                    switch(choixAjout) {
                        case 1: s = ajout_debut(s,s);
                                printf("Evenement ajouter avec succes !!\n\n");
                                break;;

                        case 2: s = ajout_Fin(s,da1,l1,t1,h1,de1,cat);
                                printf("Evenement ajouter avec succes !!\n\n");
                                break;

                        case 3: printf("Categorie apres laquelle ajouter : ");
                                scanf("%s", c1);
                                getchar();
                                s = ajout_Apres_event(s,da1,l1,t1,h1,de1,cat,c1);
                                printf("Evenement ajouter avec succes !!\n\n");
                                break;

                        case 4:break;

                        default: printf("Choix invalide ! Veuillez réessayer.\n");
                    }
                } while(choixAjout != 4);
                break;

            case 2:
                printf("Saisir le titre :");
                scanf("%s", t2);
                modifier_event(s,t2);
                break;

            case 3:
                printf("Saisir le titre : ");
                scanf("%s", t3);
                s = Supprimer_event(s,t3);
                break;

            case 4:
                do {
                    printf("\n\nMENU DE RECHERCHE :\ n");
                    printf("1. Recherche par lieu \n");
                    printf("2. Recherche par date \n");
                    printf("3. Recherche par titre\n");
                    printf("4. Retour au menu precedent \n\n");
                    printf("Choix : ");
                    scanf("%d", &choixrech);
                    getchar();
                    switch(choixrech) {
                        case 1:
                                printf("Saisir le lieu : ");
                                scanf("%s",l4);
                                Rechercher_Par_lieu(s,l4);
                                break;

                        case 2:
                                printf("Saisir la date (format : jj-mois_aaaa) : ");
                                scanf("%s",d4);
                                Rechercher_Par_date(s,d4);
                                break;

                        case 3:
                                printf("Saisir le titre : ");
                                scanf("%s",t4);
                                Rechercher_Par_titre(s,t4);
                                break;

                        case 4: break;

                        default: printf("Choix invalide ! Veuillez réessayer.\n");
                    }
                } while(choixrech != 4);
                break;

            case 5:
                Afficher_event(s);
                break;

            case 6:
                printf("Saisir la categorie : ");
                scanf("%s",categorie);
                Afficher_event_Par_Categorie(s,categorie);
                break;

            case 7:
                do {
                    printf("\n\nMENU DE TRI : \n\n");
                    printf("1. Tri par date \n");
                    printf("2. Tri par heure \n");
                    printf("3. Tri par categorie \n");
                    printf("4. Retour au menu precedent \n\n");
                    printf("Choix : ");
                    scanf("%d", &choixtri);
                    getchar();
                    switch(choixtri){
                        case 1:
                                trier_event(s,choixtri);
                                break;

                        case 2:
                                trier_event(s,choixtri);
                                break;

                        case 3:
                                trier_event(s,choixtri);
                                break;

                        case 4: break;

                        default: printf("Choix invalide ! Veuillez réessayer.\n");
                    }
                } while(choixtri != 4);
                break;

            case 8:
                break;

            case 9:
                printf("Fermeture du programme \n\n");
                break;

            default:
                printf("Choix invalide !\n");
                break;
        }
    } while (choix != 9);

    free(s);
}
