#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int nbrInscription (int *N);
struct information* alloueInscription (int *N);
void recupInfo (struct information *listeInscription);
void stockageFichier (struct information *listeInscription, FILE *monFichier);
void confirmerInscription();
void rechercherDansFichiers(int choix, char *motRechercher);
void menuRecherche();
void menuPrincipal();
void libererInscription (struct information *listeInscription);

//structure de l'inscription
struct information
{
	char nom[50];
	char prenom[50];
	int age;
	char dateNaissance[50];
	char lieuNaissance[50];
	char adresse[50];
	char niveau[10];
};


//fonction nombre d'inscription
int nbrInscription (int *N)
{
	printf("--------------- BIENVENU DANS L'INSCRIPTION---------------\n");
	printf("\n");
	printf("Entrer le nombre d'inscription que vous voulez faire: ");
	scanf ("%d", N);

	//tester si N vaut au moins 1
	if (*N <= 0)
	{
		printf("Erreur, le nombre d'inscription a faire doit-etre au moins 1. Ressayez a nouveau.\n");
		exit(1);
	}
	return *N; 
}

//fonction allocation dynamique pour le tableau de structure
struct information* alloueInscription (int *N)
{
	struct information *memoireAlloue = NULL;
	memoireAlloue=malloc ((*N) * (sizeof(struct information)));

	//tester si l'on a bien recu l'adresse dans notre pointeur pour l'alloc dynamique 
	if (memoireAlloue == NULL)
	{
		printf("Erreur dans l'allocation dynamique de l'inscripton. Reessayez !\n");
		exit(1);
	}
	return memoireAlloue; 
}

// fonction recuperation information pour l'inscription
void recupInfo (struct information *listeInscription)
{

	printf("Remplissez avec vos informations les questions ci-dessous.\n");
	printf("Toutes les questions sont obligatoires !!!\n");
	printf("\n");
	printf("Entrer votre nom : ");
	scanf(" %49[^\n]", (*listeInscription).nom);
	printf("Prenom(s) : " );
	scanf(" %49[^\n]", (*listeInscription).prenom);
	printf("Age : ");
	scanf("%d", &(*listeInscription).age);
	printf("Date de naissance (exemple: 27/05/2026) : " );
	scanf(" %49[^\n]", (*listeInscription).dateNaissance);
	printf("Lieu de Naissance : ");
	scanf(" %49[^\n]", (*listeInscription).lieuNaissance);
	printf("Adresse : ");
	scanf(" %49[^\n]", (*listeInscription).adresse);
	printf("Niveau (L1 ou L2 ou L3 ou M1 ou M2): ");
	scanf(" %9[^\n]", (*listeInscription).niveau);
}

//fonction stockage de l'inscription dans un fichier
void stockageFichier (struct information *listeInscription, FILE *monFichier)
{
	char nomFichier[20] = "";

	// 1. On utilise strcmp pour comparer les chaînes de caractères
	if (strcmp(listeInscription->niveau, "L1") == 0) 
	{
		strcpy(nomFichier, "L1.txt");
	} 
	else if (strcmp(listeInscription->niveau, "L2") == 0) 
	{
		strcpy(nomFichier, "L2.txt");
	} 
	else if (strcmp(listeInscription->niveau, "L3") == 0) 
	{
		strcpy(nomFichier, "L3.txt");
	} 
	else if (strcmp(listeInscription->niveau, "M1") == 0) 
	{
		strcpy(nomFichier, "M1.txt");
	} 
	else if (strcmp(listeInscription->niveau, "M2") == 0) 
	{
		strcpy(nomFichier, "M2.txt");
	} 
	else {
		printf("Erreur ! Verifiez bien que les caracteres suivent les normes indiquees (exemple: L1 mais pas l1)\n");
		exit(1);
	}
 //ecriture dans le fichier requis
	monFichier = fopen(nomFichier, "a+");
	if (monFichier == NULL)
	{
		printf("Erreur dans la sauvegarde de vos donnees. Reessayez !\n");
		exit(1);
	}


	fprintf(monFichier, "Nom : %s\n", listeInscription->nom);
	fprintf(monFichier, "Prenom(s): %s\n", listeInscription->prenom);
	fprintf(monFichier, "Age: %d\n", listeInscription->age); 
	fprintf(monFichier, "Date de naissance: %s\n", listeInscription->dateNaissance);
	fprintf(monFichier, "Lieu de naissance: %s\n", listeInscription->lieuNaissance);
	fprintf(monFichier, "Adresse: %s\n", listeInscription->adresse);
	fprintf(monFichier, "Niveau: %s\n", listeInscription->niveau);
	fprintf(monFichier, "-------------------------------------------------\n");
	fprintf(monFichier, "-------------------------------------------------\n");
	
	fclose(monFichier);
}
	


//fonction confirmation
void confirmerInscription()
{
	printf("Votre inscription a bien ete effectuer !\n");
}



//fonction moteur recherche
 void rechercherDansFichiers(int choix, char *motRechercher) 
 {
    char *fichiers[] = {"L1.txt", "L2.txt", "L3.txt", "M1.txt", "M2.txt"};
    int nombreFichiers = 5;
    int trouver = 0;

    printf("----- RESULTATS DE LA RECHERCHE------\n");

    for (int f = 0; f < nombreFichiers; f++) {
        FILE *fichier = NULL;
        fichier = fopen(fichiers[f], "r");
        if (fichier == NULL) {
            continue; // si le fichier n'est pas enocre creer, simplement continuer la recherche
        }

        struct information temp;
        char tirets[100]; // ligne de séparation dans le fichier"--------"

        /*  fscanf essaie de lire le motif "Nom : hatramin'ny tsindry entree ny utilisateur"
           Si fscanf y arrive, il renvoie 1 (1 élément lu = success), boucle continue
        */
        while (fscanf(fichier, "Nom : %49[^\n]\n", temp.nom) == 1) {
            
            // extreire les variables 
            fscanf(fichier, "Prenom(s): %49[^\n]\n", temp.prenom);
            fscanf(fichier, "Age: %d\n", &temp.age);
            fscanf(fichier, "Date de naissance: %49[^\n]\n", temp.dateNaissance);
            fscanf(fichier, "Lieu de naissance: %49[^\n]\n", temp.lieuNaissance);
            fscanf(fichier, "Adresse: %49[^\n]\n", temp.adresse);
            fscanf(fichier, "Niveau: %9[^\n]\n", temp.niveau);
            
            // lire les tirets separant les inscriptions des etudiants dans les fichiers
            fscanf(fichier, "%99[^\n]\n", tirets);

            // verfication critere de recherche
            int correspondanceRecherche = 0;
            if (choix == 1 && strcmp(temp.nom, motRechercher) == 0) correspondanceRecherche = 1;
            else if (choix == 2 && strcmp(temp.adresse, motRechercher) == 0) correspondanceRecherche = 1;
            else if (choix == 3 && strcmp(temp.dateNaissance, motRechercher) == 0) correspondanceRecherche = 1;

            if (correspondanceRecherche) 
            {
                printf("[%s] %s %s, %d ans - Adresse: %s\n", temp.niveau, temp.nom, temp.prenom, temp.age, temp.adresse);
                trouver = 1;
            }
        }
        fclose(fichier);
    }

    if (!trouver) 
    {
        printf("Aucun etudiant ne correspond a '%s' dans nos fichiers.\n", motRechercher);
    }
    printf("---------------------------------------------------\n");
}

//fonction affichage menu de recherche 
void menuRecherche() 
{
    int choix = 0;
    char motRechercher[50] = "";

    printf("--------------RECHERCHE GLOBALE DANS LES ARCHIVES ---------------\n");
    printf("1. Rechercher par Nom\n");
    printf("2. Rechercher par Adresse\n");
    printf("3. Rechercher par Date de naissance\n");
    printf("Votre choix (seulement le numero correspondant au menu) : ");
    scanf("%d", &choix);

    printf("Entrez le texte exact a rechercher : ");
  	scanf(" %49[^\n]", motRechercher);

    //appel du fonction global de recherche
    rechercherDansFichiers(choix, motRechercher);
}


//fonction liberer allocation dynamique
void libererInscription (struct information *listeInscription)
{
	free (listeInscription);
}




int main(int argc, char const *argv[])
{
	int N=0, choixMenu =0;
	N = nbrInscription (&N);
	struct information* listeInscription;
	FILE *monFichier= NULL;
	listeInscription = alloueInscription(&N);
	
	
	for (int i = 0; i < N; ++i)
	{
		recupInfo(&listeInscription[i]);
		stockageFichier(&listeInscription[i], monFichier);
		confirmerInscription();
	}
	menuPrincipal(&choixMenu);
	libererInscription(listeInscription);


	return 0;
}
void menuPrincipal(int *choixMenu)
{
	printf("Souhaitez vous rechercher dans les archives existants ? (1 pour oui et 0 pour non)\n");
	scanf("%d", choixMenu);
	if (*choixMenu == 1)
	{
		menuRecherche();
	}
	else if (*choixMenu == 0)
	{
		exit(1);
	}
}



