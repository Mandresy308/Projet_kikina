struct Zaza
{
    char * nom;
    char * prenom;
    char * date_de_naissance;
    char * lieu;
    char * heure;
    char * nom_fic;
    char * nom_responsable;
    char * manambara;
    char * sex;

};
typedef struct Zaza Zaza;
struct Hafa
{
    char * nom_prenom;
    char * date_de_naissance;
    char * lieu;
    char * profession;
    char * adress;
};
typedef struct Hafa Hafa;

#include<stdio.h>
#include<stdlib.h>
#include<ncurses.h>
#include <time.h>
char **allouer2D(int nbcolone, int nbligne); /*allouer 2D ana tableau de tableau de chaine de caractères */
void initial();
void ajout(char * buffer, int y, int x, int n);
void alou_hafa(Hafa * hafa);
void alou_zaza(Zaza * hafa);
int ajout_hafa(Hafa * hafa, int y);
int ajout_zaza(Zaza * hafa, int y);
void movement(int * ligne_dinganina,int n);
void affichage();
int conver(char * text, int * i,int nb);//ao anatin'ny convertion
int convertion(char * text);//misy conver manova char ho int 
void convertir(int nb ,char *nombre); //manova int ho cahr *
char * transforme_0_10(int nb,int n);
char * transforme_dizaine(int nb);
char * transforme_centaine(int nb);
char * transforme_mil(int nb);
void * tranforme_heure(char * heure); // manova an'le 00h00m ho soratra teny gasy lava be
char * get_mois(int nb) ;// manome ny volana ho soratra (oha:janoary,...)
char * tranforme_date(char * date);
int  teste_heure(char * heure);
int teste_date(char * date);

void nom_du_fic_id(char * date, char * nom_du_fichier ,char * registre); //le anarana le fichier id ho foronnn
//int teste_date(char * date);
//int teste_heure(char * heure);
void affichage_reponse(Zaza * zaza,Hafa* pere,Hafa * mere,int n);
void creation_fichier_id(char * nom_fichier, int nbligne );
void creation_act_id(char * nom_du_fichier, Zaza *ankizy,Hafa *pere,Hafa *mere );
void registre_naissance(char * nom_fichier,Zaza * ankizy);
void enregistrer_naissance();
