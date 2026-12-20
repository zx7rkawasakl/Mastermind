/*
 * NUMP1 - Projet Mastermind
 * Base de code fournie
 *
 * Compilation : gcc -Wall -o mastermind mastermind.c
 * Utilisation : ./mastermind              (propositions au clavier)
 *               ./mastermind game_1.txt   (deroule lu depuis un fichier)
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//Can be modified
#define VALUE    6
#define PIN      4
#define CHANCES  12
#define NB_COMB  puissance(VALUE,PIN)


int puissance(int i, int j)
{
    int p = 1;
    for (int a =0; a<j; a++)
    {
        p *= i;
    }
    return p;
}


int verif_proposition(char prop[])
{
    if (*(prop + PIN) != 0) // Si la proposition ne fait pas 4 caractère alors elle est invalide.
    {
        return 0;
    }
    for(int i = 0 ; i < PIN ; i++) // On verifie pour chacun des 4 caractère de la proposition.
    {
        if((*(prop + i) < 48) || (*(prop + i) >= 48 + VALUE)) // Si le caractère n'est pas un chiffre compris entre 0 et VALUE (inclus) alors la proposition est invalide.
        {
            return 0;
        }
    }
    return 1;
}

char* compute_result(char solution[],char proposition[],char result[]){
    int pile=0;   //rang d'ecriture dans result
    int sol_utilise[PIN] = {0};
    int prop_utilise[PIN] = {0};
    for (int i =0; i<PIN; i++)
    {
        *(result +i) = 95; // on initialise result à "____"
    }
    for(int i=0; i<PIN;i++) //Test de bonne valeur à la bonne position.
    {
        if (solution[i]==proposition[i])
        {
            result[pile]='X';
            pile++;
            sol_utilise[i] = 1;
            prop_utilise[i] = 1;
        }
    }
    for(int i=0; i<PIN;i++) // parcours de la proposition
    {
        if (prop_utilise[i] == 0)
        {
            for (int j=0; j<PIN;j++) // parcours de la solution
            {
                if (sol_utilise[j] == 0 && proposition[i] == solution[j]) //Si la valeur que l'on test à déja été déclaré comme bonne bien placée alors elle ne peut pas faire l'objet d'un test pour bonne mal placée.
                {
                    result[pile] = 'O';
                    pile++;
                    sol_utilise[j] = 1;
                    break;
                }
            }
        }
    }
    return result;
}

char* machine_random(char proposition[])
{
    for (int i = 0; i < PIN; i++)
    {
        *(proposition + i) = 48 + rand()%VALUE;
    }
    return proposition;
}

int compute_score(char result[])
{
    int cpt_O = 0;
    int cpt_X = 0;
    for (int i =0; i < PIN; i++)
    {
        if (*(result + i) == 88) // compte le nombre de X
        {
            cpt_X++;
        }
        else if (*(result + i) == 79) // compte le nombre de O
        {
            cpt_O++;
        }
    }
    return 10*cpt_X + cpt_O; // Calcul de la formule: S = 10 *|X| + |O|
}


char* indice_base_value(int i, char result[])
{
    for (int k = 0; k < PIN; k++)
    {
        int p = puissance(VALUE, PIN - 1 - k);
        *(result + k) = 48 + i / p;   // i = result[0] * VALUE^(PIN-1) + reste1; puis reste1 = result[1] * VALUE^(PIN-2) + reste2 etc...
        i = i % p;
    }
    *(result + PIN) = '\0';
    return result;
}

int machine_eliminate(char proposition[], char solution[], char result[])
{
    int cand[NB_COMB];
    for (int i = 0; i < NB_COMB; i++)
    {
    cand[i] = 1;
    }
    char* P = machine_random(proposition);
    int s = compute_score(compute_result(solution,P,result));
    int essai = 1;
    printf("Proposition  %s\n %s\n Calcul du score : %d\n Nombre d'essai restant : %d\n",  P, result, s, CHANCES-essai);
    int k = 0; // k permet de suivre la place du dernier candidat dont la valeur est 1
    while ((s != 40) && (essai < CHANCES))
    {
        for (int i = 0; i < NB_COMB ;i++)
        {
            if (*(cand + i) == 1) // on ne reprend pas les candidats deja eliminés precedement
            {
                char C[PIN + 1];
                if (compute_score(compute_result(indice_base_value(i,C),P,result)) != s)
                {
                    *(cand + i) = 0;
                }
                else
                {
                    k = i;
                }
            }
        }
        P = indice_base_value(k, proposition);
        s = compute_score(compute_result(solution,P,result));
        essai++;
        printf("Proposition  %s\n %s\n Calcul du score : %d\n Nombre d'essai restant : %d\n",  P, result, s, CHANCES-essai);
    }
    return essai;
}

int meilleure_proposition(int cand[])
{
    char P[PIN + 1];
    char C[PIN + 1];
    char res[PIN + 1];
    int nb_cand = 0;
    int k = 0;
    for (int i = 0; i < NB_COMB; i++)
    {
        if (*(cand + i) == 1) // recherche du dernier candidat
        {
            nb_cand++;
            k = i;
        }
    }
    if (nb_cand == 1) // si il reste 1 seul candidat alors on le renvoie
    {
        return k;
    }

    int TAB[NB_COMB][10 * PIN + 1]; // score max + 1 = 10 * PIN + 1
    for (int i = 0; i < NB_COMB; i++) // initialisation de notre tableau avec que des 0
    {
        for (int s = 0; s <= 10 * PIN; s++)
        {
            TAB[i][s] = 0;
        }
    }

    for (int i = 0; i < NB_COMB; i++) // calcule du score pour chaque combinaison P possible et chaque candidat C restant
    {
        indice_base_value(i, P);
        for (int j = 0; j < NB_COMB; j++)
        {
            if (*(cand + j) == 1) // on ne compte que les candidats encore possibles
            {
                int s = compute_score(compute_result(indice_base_value(j, C), P, res));
                TAB[i][s]++;
            }
        }
    }

    int MAX[NB_COMB];
    for (int i = 0; i < NB_COMB; i++) // recherche du MAX de TAB
    {
        MAX[i] = 0;
        for (int s = 0; s <= 10 * PIN; s++)
        {
            if (TAB[i][s] > MAX[i])
            {
                MAX[i] = TAB[i][s];
            }
        }
    }

    int meilleur = 0;
    for (int i = 1; i < NB_COMB; i++) // recherche du minimum de MAX
    {
        if ((MAX[i] < MAX[meilleur]) || (MAX[i] == MAX[meilleur] && *(cand + i) == 1 && *(cand + meilleur) == 0)) // si on a egalite on prend i si il est encore candidat car il peut etre la solution
        {
            meilleur = i;
        }
    }
    return meilleur;
}

int machine_optimal(char proposition[], char solution[], char result[]) //similaire a machine_eliminate mais en prenant cette fois le meilleur candidat
{
    int cand[NB_COMB];
    for (int i = 0; i < NB_COMB; i++)
    {
        cand[i] = 1;
    }
    char* P = indice_base_value(meilleure_proposition(cand), proposition);
    int s = compute_score(compute_result(solution, P, result));
    int essai = 1;
    printf("Proposition  %s\n %s\n Calcul du score : %d\n Nombre d'essai restant : %d\n",  P, result, s, CHANCES-essai);
    while ((s != 40) && (essai < CHANCES))
    {
        for (int i = 0; i < NB_COMB; i++)
        {
            if (*(cand + i) == 1)
            {
                char C[PIN + 1];
                if (compute_score(compute_result(indice_base_value(i, C), P, result)) != s)
                {
                    *(cand + i) = 0;
                }
            }
        }
        indice_base_value(meilleure_proposition(cand), proposition);
        s = compute_score(compute_result(solution, P, result));
        essai++;
        printf("Proposition  %s\n %s\n Calcul du score : %d\n Nombre d'essai restant : %d\n",  P, result, s, CHANCES-essai);
    }
    return essai;
}

int main(int argc, char* argv[]) {

    char solution[PIN+1] = "";
    char proposition[PIN+1] = "";
    char result[PIN+1] = "____"; // ex : "XO__" (X, then the O, then the _)
    FILE* input = stdin; //read on standard input (keyboard)

    int graine = time(NULL);
    srand(graine);
    for (int i = 0; i < PIN; i++)
    {
        *(solution + i) = 48 + rand()%VALUE;
    }
    
    if (argc > 1) { //If filename specified
        input = fopen(argv[1],"r");
        if (!input) {
            printf("File incorrect %s\n", argv[1]);
            return 1;
        }
    }

    printf("Solution: %s\n", solution);

    int essai = CHANCES;
    int mode_jeu = 1;

    printf("Choisissez votre mode de jeu,\n 1: Résolution manuelle\n 2: Résolution aléatoire\n 3: Résolution optimal (élimination)\n 4: Résolution optimal (élimination + meilleur candidat)\n");
    fscanf(input, "%d", &mode_jeu);


    if (mode_jeu == 3) // le mode de jeu est hors de notre boucle for car il effectue deja les itterations dans la fonction grace au while
    {
        int nb = machine_eliminate(proposition,solution,result);
        printf("Solution trouvée en : %d essai\n", nb);
    }
    else if (mode_jeu == 4)
    {
        int nb = machine_optimal(proposition,solution,result); // meme chose pour ce mode de jeu
        printf("Solution trouvée en : %d essai\n", nb);
    }
    else
    {
        for (int i=0; i<CHANCES; i++) {
    
            // fscanf returns the number of read elements: stop at the end of file
            if (mode_jeu == 1)
            {
                if (fscanf(input, "%s", proposition) != 1) 
                {
                    break;
                }
            }
            else if (mode_jeu == 2)
            {
                machine_random(proposition);
            }
        
        
            printf("Proposition : %s\n", proposition);

            while (verif_proposition(proposition) == 0)
            {
                printf("Proposition incorecte\n");
                fscanf(input, "%s", proposition);
            }
            essai--;
            if (argc > 1) 
            {//Read from file
                if (fscanf(input, "%s", result) != 1) 
                {
                    break;
                }
            printf("Result (file) : %s\n", result);
            }
        
            printf("%s\n", compute_result(solution,proposition,result));
        
            if ((*(result + PIN - 1 )) == 88) // Si le dernier caractère de la chaine de caractère 'result' est un 'X' alors le joueur a trouvé la bonne combinaison.
            {
                printf ("Victoire\n");
                break;
            }
            printf("Calcul du score : %d\n", compute_score(result));
            printf("Nombre d'essai restant: %d\n", essai);
        }

        if (argc>1) {
            fclose(input);
        }
        return 0;
    }
}
