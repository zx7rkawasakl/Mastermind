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
        if((*(prop + i) < 48) || (*(prop + i) > 48 + VALUE)) // Si le caractère n'est pas un chiffre compris entre 0 et VALUE (inclus) alors la proposition est invalide.
        {
            return 0;
        }
    }
    return 1;
}

char* compute_result(char solution[],char proposition[],char result[]){
    int pile=0;            //rang d'ecriture dans result
    int k=0;
    char tab[PIN+1]="0";
    int test=0;
    for (int i =0; i<PIN; i++)
    {
        *(result +i) = 95;
    }
    for(int i=0; i<PIN;i++) //Test de bonne valeur à la bonne position.
    {
        if (solution[i]==proposition[i])
        {
            result[pile]='X';
            pile++;
            tab[i]=solution[i];
        }
    }
    for(int i=0; i<PIN;i++)
    {
        for (int j=0; j<PIN;j++)
        {
            if (solution[i]==proposition[j]) //Test de bonne valeur à une mauvaise position
            {
                for(int l=0; l < PIN; l++)
                {
                    if (tab[l]==solution[i]) //Si la valeur que l'on test à déja été déclaré comme bonne bien placée alors elle ne peut pas faire l'objet d'un test pour bonne mal placée.
                    {
                        test=1;
                    }
                }
                if (test==0)
                {
                    result[pile+k]='O';
                    k++;
                }
            test=0;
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
        if (*(result + i) == 88)
        {
            cpt_X++;
        }
        else if (*(result + i) == 79)
        {
            cpt_O++;
        }
    }
    return 10*cpt_X + cpt_O;
}


/*int div_eul()
{

}*/

int machine_eliminate(char proposition[], char solution[], char result[])
{
    int cand[NB_COMB];
    for (int i = 0; i < NB_COMB; i++)
    {
    cand[i] = 1;
    }
    char* P = machine_random(proposition);
    int s = compute_score(compute_result(solution,proposition,result));
    int essai = 1;
    while ((s != 40) && (essai < CHANCES))
    {
        for (int i = 0; i < NB_COMB ;i++)
        {
            //char C = ;
            if (compute_score(compute_result(C,proposition,result)) != s)
            {
                cand[i] = 0;
            }
        }
        //P = ;
        s = compute_score(compute_result(solution,proposition,result));
        essai++;
    }
    return 0;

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
