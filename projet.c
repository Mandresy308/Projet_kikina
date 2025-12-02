
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ncurses.h>
#include<unistd.h>
#include<time.h>
#include"projet.h"

char **allouer2D(int nbcolone, int nbligne) /*allouer 2D ana tableau de tableau de chaine de caractères */
{
        int i;
        char **tab;
        tab= malloc( nbligne * sizeof (char *) );
        for(i=0 ; i<=nbligne ; i++)
        {
            *( tab + i )= malloc ( nbcolone * sizeof(char)); 

        }
        return tab;
}

void initial()
{
    initscr();
    cbreak();
    noecho();
}

void ajout(char * buffer, int y, int x, int n)
{
    int i;
    mvwinnstr(stdscr, y, x, buffer, n);
    for(i=22;i<n;i++)
    {
        if((buffer[i] == ' ') && (buffer[i+1] ==' ')  && (buffer[i+2] == ' '))
        {
            buffer[i]='\0';
        }
    }
}
void alou_hafa(Hafa *h)
{
    h->nom_prenom = malloc(255);
    h->date_de_naissance = malloc(15);
    h->profession = malloc(100);
    h->adress = malloc(200);
}


void alou_zaza(Zaza *z) 
{
    z->nom = malloc(100);
    z->prenom = malloc(255);
    z->date_de_naissance = malloc(15);
    z->lieu = malloc(100);
    z->heure = malloc(20);
    z->nom_fic=malloc(100);
    z->nom_responsable = malloc(100);
    z->manambara = malloc(100);
    z->sex = malloc(100);
}

int ajout_hafa(Hafa * hafa, int y)
{
    int a=0;
    ajout(hafa->nom_prenom, y, 22,254);
    ajout(hafa->date_de_naissance, y+1, 22,15);
    ajout(hafa->lieu, y+2, 22,15);
    ajout(hafa->profession, y+3, 22,100);
    ajout(hafa->adress, y+4, 22,200);  
    a=teste_date(hafa->date_de_naissance);
    return(a);
}
int ajout_zaza(Zaza * zaza, int y)
{
    int a,b;
    ajout(zaza->nom, y, 22,100);
    ajout(zaza->prenom, y+1, 22,255);
    ajout(zaza->date_de_naissance, y+2, 22,15);
    ajout(zaza->heure, y+3, 22,20);
    ajout(zaza->lieu, y+4, 22,100);
    ajout(zaza->manambara ,23, 22,100);
    ajout(zaza->sex,4,22,100);
    a=teste_date(zaza->date_de_naissance);
    b=teste_heure(zaza->heure);
    if(a==1 || b==1)
    {
        return(1);
    }
    else
    {
        return(0);
    }
}
void movement(int * ligne_dinganina,int n)
{
    int ch,x,y,i;
    move(2,22 );
    getyx(stdscr, y, x);
    keypad(stdscr, TRUE);
    do
    {
        ch = getch() ;
            switch(ch)
            {
                case KEY_UP:
                    if(y>2)
                    {
                        y--;

                        for(i=0;i<n;i++)
                        {
                            if(y==ligne_dinganina[i])
                            {
                                y--;
                            }
                        }
                    }
                    break;
                case KEY_DOWN: y = ( y < LINES - 1) ? y+1 : y;
                    for(i=0;i<n;i++)
                    {
                        if(y==ligne_dinganina[i])
                        {
                            y++;
                        }
                    }
                break;
                case KEY_LEFT: 
                    if(x>22)
                    {
                        if(((y==5) && (x==25 || x==28)) || ((y==6) && (x==25 || x==28)))
                        {
                            x--;
                        }
                        x--;
                    }
                    break;
                case KEY_RIGHT:
                    if(x< COLS -1)
                    {
                        x++;
                        if(((y==5) && (x==24 || x==27)) || ((y==6) && (x==24 || x==27)))
                        {
                            x++;
                        }
                    }
                break;
                    case '\n':
                    y++;
                    x=22;
                    break;
                default:
                    getyx(stdscr, y, x);
                     if(((y==5) && (x==24 || x==27)) || ((y==6) && (x==24 || x==27)))
                        {
                            x++;
                        }
                    refresh();
                    if(ch != ( KEY_DOWN || KEY_LEFT || KEY_RIGHT || KEY_UP || '\n'))
                    {
                        if((ch == KEY_BACKSPACE ||  ch == 127 || ch == 8) && (x>22))
                        {
                            mvaddch(y, x - 1, ' ');
                            move(y, x--); 
                        }
                        else    if(( ch >= 32 && ch <= 126))
                                {
                                    mvaddch(y, x , ch);
                                    move(y,x++);
                                }
                    }

                break;
            }
           
        move(y,x); 
    }
    while( (ch) !=  KEY_F(10)  );

}
void affichage()
{
    mvprintw(0, 16, " COMPLETEZ LA FORMULAIRE ");
    mvprintw(2, 2, "Nom               : ");
    mvprintw(3, 2, "Prenom            : ");
    mvprintw(4, 2, "Sexe              : ");
    mvprintw(5, 2, "Date de naissance : ");
    mvprintw(6, 2, "Heure             : ");
    mvprintw(7, 2, "lieu              : ");
    mvprintw(9, 1, "Père");
    mvprintw(10, 3, "Nom et prenom    :" );
    mvprintw(11,3, "Date de naissance:" );
    mvprintw(12,3, "Lieu             : ");
    mvprintw(13,3, "Profession       :" );
    mvprintw(14,3, "Adress           : ");
    mvprintw(16,1, "Mère");
    mvprintw(17,3, "Nom et prenom    : ");
    mvprintw(18,3, "Date de naissance: ");
    mvprintw(19,3, "Lieu             : ");
    mvprintw(20,3, "profession       : ");
    mvprintw(21,3, "Adress           : ");
    mvprintw(5, 22, "--/--/----");
    mvprintw(6, 22, "--h--m");
    mvprintw(11, 22, "--/--/----");
    mvprintw(18, 22, "--/--/----");
    mvprintw(22,1, "Celui qui fait la declaration :");
    mvprintw(23,1, "Nom              : ");   
}

void affichage_reponse(Zaza * zaza,Hafa* pere,Hafa * mere,int n)
{
    if(n==0)
    {
        mvprintw(0, 16, "Merci à vous ");
    }
    else if(n==1)
        {
            mvprintw(0, 16, "Veuiller verifier les dates et l'heure");

        }
        

    mvprintw(2, 2, "Nom               : %s",zaza->nom);
    mvprintw(3, 2, "Prenom            : %s",zaza->prenom);
    mvprintw(4, 2, "Sexe              : %s",zaza->sex);
    mvprintw(5, 2, "Date de naissance : %s",zaza->date_de_naissance);
    mvprintw(6, 2, "Heure             : %s",zaza->heure);
    mvprintw(7, 2, "lieu              : %s",zaza->lieu);
    mvprintw(9, 1, "Père");
    mvprintw(10, 3, "Nom et prenom    : %s",pere->nom_prenom);
    mvprintw(11,3, "Date de naissance: %s",pere->date_de_naissance );
    mvprintw(12,3, "Lieu             : %s",pere->lieu );
    mvprintw(13,3, "Profession       : %s",pere->profession);
    mvprintw(14,3, "Adress           : %s",pere->adress);
    mvprintw(16,1, "Mère");
    mvprintw(17,3, "Nom et prenom    : %s",mere->nom_prenom);
    mvprintw(18,3, "Date de naissance: %s",mere->date_de_naissance);
    mvprintw(19,3, "Lieu             : %s",mere->lieu );
    mvprintw(20,3, "profession       : %s",mere->profession);
    mvprintw(21,3, "Adress           : %s",mere->adress);
    mvprintw(22,1, "Celui qui fait la declaration : %s",zaza->manambara);
}
int conver(char * text, int * i,int nb)
{
    int n=0,j;
    char m;
    for(j=0;j<nb;j++)
    {
        if(text[*i]>='0' && text[*i] <='9')
        {
            n=n*10;
            switch(text[*i])
            {
                case '0':
                    n=n+0;
                    break;
                case '1':
                    n=n+1;
                    break;
                case '2':
                    n=n+2;
                    break;
                case '3':
                    n=n+3;
                    break;
                case '4':
                    n=n+4;
                    break;
                case '5':
                    n=n+5;
                    break;
                case '6':
                    n=n+6;
                    break;
                case '7':
                    n=n+7;
                    break;
                case '8':
                    n=n+8;
                    break;
                case '9':
                    n=n+9;
                    break;
                default:
                    break;
            } 
            (*i)++;
        }
    }
    return(n);
}
int convertion(char * text)
{
    int m=strlen(text);
    int n;
    int i=0;
    n=conver(text, &i,m);
    return(n);
}
void convertir(int nb ,char *nombre) //manova int ho cahr *
{
    char temp;
    int ito,n=0,i;
    do
    {
        ito=nb % 10;
        switch(ito)
        {
            case 0:
                nombre[n++]='0';
                break;
            case 1:
                nombre[n++]='1';
                break;
            case 2:
                nombre[n++]='2';
                break;
            case 3:
                nombre[n++]='3';
                break;
            case 4:
                nombre[n++]='4';
                break;
            case 5:
                nombre[n++]='5';
                break;
            case 6:
                nombre[n++]='6';
                break;
            case 7:
                nombre[n++]='7';
                break;
            case 8:
                nombre[n++]='8';
                break;
            case 9:
                nombre[n++]='9';
                break;
            default :
            break;
        }
        nb = nb / 10;
    }
    while(nb !=0);
    nombre[n]='\0';
    n=strlen(nombre);
    n--;
    i=0;
    while(i<n)
    {
        temp=nombre[i];
        nombre[i]=nombre[n];
        nombre[n]=temp;
        i++;
        n--;
    }
}

char * transforme_0_10(int nb,int n)
{
    char **nombre;
    nombre=allouer2D(10,7);
    if(n==0 && nb==1)
    {
        return("iraika");
    }
    nombre[0]="";
    nombre[1]="iray";
    nombre[2]="roa";
    nombre[3]="telo";
    nombre[4]="efatra";
    nombre[5]="dimy";
    nombre[6]="enina";
    nombre[7]="fito";
    nombre[8]="valo";
    nombre[9]="sivy";
    return(nombre[nb]);  
}

char * transforme_dizaine(int nb)
{
    int dizaine,unite;
    char * nbr;
    char *nombre =malloc(100*sizeof(char));
    char * diz=malloc(100*sizeof(char));
    nbr=malloc(100*sizeof(char));
    if(nb<10)
    {
        return(transforme_0_10(nb,1));
    }
    else    
    {
                dizaine=nb/10;
                unite=nb-(dizaine*10);
                if((dizaine == 1) || (dizaine ==4 )|| (dizaine == 5 )||(dizaine ==  6 )||(dizaine ==  9))
                {
                    switch(dizaine)
                    {
                    case 1:
                        nombre=transforme_0_10(unite,0);
                        strcpy(nbr,nombre);
                        if(unite!=0)
                        {
                            strcat(nbr," amby");
                        }
                        strcat(nbr," folo");
                        return (nbr);
                        break;
                    case 4:
                        nombre=transforme_0_10(unite,0);
                        strcpy(nbr,nombre);
                        if(unite!=0)
                        {
                            strcat(nbr," amby");
                        }
                        strcat(nbr," efapolo");
                        return (nbr);
                        break;
                    case 5:
                        nombre=transforme_0_10(unite,0);
                        strcpy(nbr,nombre);
                        if(unite!=0)
                        {
                            strcat(nbr," amby");
                        }
                        strcat(nbr," dimampolo");
                        return (nbr);
                        break;
                    case 6:
                        nombre=transforme_0_10(unite,0);
                        strcpy(nbr,nombre);
                        if(unite!=0)
                        {
                            strcat(nbr," amby");
                        }
                        strcat(nbr," enimpolo");
                        return (nbr);
                        break;
                    case 9:
                        nombre=transforme_0_10(unite,0);
                        strcpy(nbr,nombre);
                        if(unite!=0)
                        {
                            strcat(nbr," amby");
                        }
                        strcat(nbr," sivifolo");
                        return (nbr);
                        break;
                    default :
                        break;
                    }
                }
                else
                {
                    nombre=transforme_0_10(unite,0);
                    diz=transforme_0_10(dizaine,1);
                    strcpy(nbr,nombre);
                    if(unite!=0)
                    {
                        strcat(nbr," amby ");
                    }
                    strcat(nbr,diz);
                    strcat(nbr,"polo");
                    return(nbr);
                }
    }
}

char * transforme_centaine(int nb)
{
    char *nbr=malloc(100*sizeof(char));
    char  * cent=malloc(100*sizeof(char));
    char  * nombre=malloc(100*sizeof(char));

    int dizaine,centaine;
    if(nb<100)
    {
        return(transforme_dizaine(nb));
    }
    else
    {
        centaine=nb/100;
        dizaine=nb-(centaine*100);
        if((centaine==1 )|| (centaine == 4 )||(centaine ==  5 )|| (centaine == 6 ))
        {
            switch(centaine)
            {
                case 1:
                    nombre=transforme_dizaine(dizaine);
                    strcpy(nbr,nombre);
                    if(dizaine!=0)
                    {
                        strcat(nbr," amby");
                    }
                    strcat(nbr," zato");
                    return (nbr);
                    break;
                case 4:
                    nombre=transforme_dizaine(dizaine);
                    strcpy(nbr,nombre);
                    if(dizaine!=0)
                    {
                        strcat(nbr," sy");
                    }
                    strcat(nbr," efajato");
                    return (nbr);
                    break;
                case 5:
                    nombre=transforme_dizaine(dizaine);
                    strcpy(nbr,nombre);
                    if(dizaine!=0)
                    {
                        strcat(nbr," sy");
                    }
                    strcat(nbr," dimanjato");
                    return (nbr);
                    break;
                case 6:
                    nombre=transforme_dizaine(dizaine);
                    strcpy(nbr,nombre);
                    if(dizaine!=0)
                    {
                        strcat(nbr," sy");
                    }
                    strcat(nbr," eninjato");
                    return (nbr);
                    break;
                default :
                    break;
            }
        }
        else
        {
            nombre=transforme_dizaine(dizaine);
            strcpy(nbr,nombre);
            cent=transforme_0_10(centaine,1);
            if(dizaine!=0)
            {
                strcat(nbr," sy ");
            }
            strcat(nbr,cent);
            strcat(nbr,"njato");
            return(nbr);    
        }
        
    }
}

char * transforme_mil(int nb)
{
    int mille,centaine;
    char * nbr=malloc(255*sizeof(char));
    char  * mil=malloc(255*sizeof(char));
    char  * nombre=malloc(100*sizeof(char));

    if(nb<1000)
    {
        return(transforme_centaine(nb));
    }
    else
    {
        mille=nb/1000;
        centaine=nb-(mille*1000);
        if(mille==1)
        {
            nombre=transforme_centaine(centaine);
            strcpy(nbr,nombre);
            if(centaine!=0)
            {
                strcat(nbr," sy");
                strcat(nbr," arivo");
                return (nbr);
            }
        }
        else
        {
            nombre=transforme_centaine(centaine);
            strcpy(nbr,nombre);
            mil=transforme_0_10(mille,1);
            if(centaine!=0)
            {
                strcat(nbr," sy ");
            }
            strcat(nbr,mil);
            strcat(nbr," arivo");
            return(nbr);
        }

    }

}

void * tranforme_heure(char * heure) // manova an'le 00h00m ho soratra teny gasy lava be
{
    int i,lera,min;
    char *hor=malloc(3*sizeof(char));
    char *minitra=malloc(3*sizeof(char));
    char * resultat=malloc(255*sizeof(char));
    char * minute=malloc(255*sizeof(char));
    char * ora=malloc(255*sizeof(char));
    hor[0]=heure[0];
    hor[1]=heure[1];
    minitra[0]=heure[3];
    minitra[1]=heure[4];
    min=convertion(minitra);
    lera=convertion(hor);
    minute=transforme_dizaine(min);
    ora=transforme_dizaine(lera);
    strcpy(resultat,ora);
    strcat(resultat," ora sy ");
    strcat(resultat,minute);
    strcat(resultat," minitra");
    return(resultat);
}

char * get_mois(int nb) // manome ny volana ho soratra (oha:janoary,...)
{
    char **mois;
    mois=allouer2D(11,12);
    mois[0]="Janoary";
    mois[1]="Febroary";
    mois[2]="Martsa";
    mois[3]="Aprily";
    mois[4]="Mey";
    mois[5]="Jona";
    mois[6]="Jolay";
    mois[7]="Aogositra";
    mois[8]="Septambra";
    mois[9]="Oktobra";
    mois[10]="Novambra";
    mois[11]="Desambra";
    return(mois[nb-1]);
}
char * tranforme_date(char * date)
{
    int j,m,a,i,n;
    int index1=0,index2=0;
    char* resultat=malloc(255*sizeof(char));
    char**dat;
    char **dat1;
    n=strlen(date);
    dat=allouer2D(5,3);
    dat1=allouer2D(255,3);
    for(i=0;i<n;i++)
    {
        if(date[i]!='/')
        {
            dat[index1][index2++]=date[i];
        }
        if(date[i]=='/')
        {
            index1++;
            index2=0;
        }
    }
    j=convertion(dat[0]);
    m=convertion(dat[1]);
    a=convertion(dat[2]);
    dat1[0]=transforme_dizaine(j);
    dat1[1]=get_mois(m);
    dat1[2]=transforme_mil(a);
    strcpy(resultat,dat1[0]);
    strcat(resultat," ");
    strcat(resultat,dat1[1]);
    strcat(resultat," ");
    strcat(resultat,dat1[2]);
    return(resultat);
}

char * date_et_heure() //mmmaka ora androany 
{
    char **date=allouer2D(255,3);
    char **heure=allouer2D(255,3);
    char *resultat=malloc(255*sizeof(char));
    time_t now;
    struct tm *local;

    // Obtenir l'heure actuelle
    time(&now);

    // Convertir en heure locale
    local = localtime(&now);

    // Afficher la date et l'heure
    printf("Date et heure actuelles : %02d/%02d/%d %02d:%02d:%02d\n",
           local->tm_mday,
           local->tm_mon + 1,          // mois commence à 0
           local->tm_year + 1900,      // années depuis 1900
           local->tm_hour,
           local->tm_min,
           local->tm_sec);
    
    date[0]=transforme_dizaine(local->tm_mday);
    date[1]=get_mois(local->tm_mon+1);
    date[2]=transforme_mil(local->tm_year+1900);
    strcpy(resultat,date[0]);
    strcat(resultat," ");
    strcat(resultat,date[1]);
    strcat(resultat," ");
    strcat(resultat,date[2]);
    strcat(resultat," tamin'ny ");

    
    heure[1]=transforme_dizaine(local->tm_min);
    if(local->tm_hour<=12)
    {
        if(local->tm_hour==0)
        {
            local->tm_hour=12;
            heure[0]=transforme_dizaine(local->tm_hour);
            strcat(resultat,heure[0]);
            strcat(resultat," ora sy ");
            strcat(resultat,heure[1]);
            strcat(resultat," minitra alina ");
        }
        else
        {
            heure[0]=transforme_dizaine(local->tm_hour);
            strcat(resultat,heure[0]);
            strcat(resultat," ora sy ");
            strcat(resultat,heure[1]);
            strcat(resultat," minitra alina ");
            if(local->tm_hour==12)
            {
                strcat(resultat," atoandro ");
            }
            else    if(local->tm_hour==0)
                    {
                        strcat(resultat," maraina ");
                    }
        }
    }
    else
    {
        local->tm_hour=local->tm_hour-12;
        heure[0]=transforme_dizaine(local->tm_hour);
        strcat(resultat,heure[0]);
        strcat(resultat," ora sy ");
        strcat(resultat,heure[1]);
        strcat(resultat," minitra ");
        if(local->tm_hour>=8)
        {
            strcat(resultat," alina");

        }
        else
        {
            strcat(resultat," hariva ");
        }
    }
    return(resultat);
}
int  teste_heure(char * heure)
{
    int i,lera,min;
    char *hor=malloc(3*sizeof(char));
    char *minitra=malloc(3*sizeof(char));
    hor[0]=heure[0];
    hor[1]=heure[1];
    minitra[0]=heure[3];
    minitra[1]=heure[4];
    min=convertion(minitra);
    lera=convertion(hor);
    if(min>59)
    {
        return(1);
    }
    if(lera>23)
    {
        return(1);
    }
    return(0);
}
int teste_date(char * date)
{
    int j,m,a,i,n;
    int index1=0,index2=0;
    char* resultat=malloc(255*sizeof(char));
    char**dat;
    time_t now;
    struct tm *local;
    n=strlen(date);
    dat=allouer2D(5,3);

    for(i=0;i<n;i++)
    {
        if(date[i]!='/')
        {
            dat[index1][index2++]=date[i];
        }
        if(date[i]=='/')
        {
            index1++;
            index2=0;
        }
    }
    printf("j=%s\n",dat[0]);
    printf("m=%s\n",dat[1]);
    printf("a=%s\n",dat[2]);
    j=convertion(dat[0]);
    m=convertion(dat[1]);
    a=convertion(dat[2]);
   

    // Obtenir l'heure actuelle
    time(&now);

    // Convertir en heure locale
    local = localtime(&now);

    // Afficher la date et l'heure
    printf("Date et heure actuelles : %02d/%02d/%d %02d:%02d:%02d\n",
           local->tm_mday,
           local->tm_mon + 1,          // mois commence à 0
           local->tm_year + 1900,      // années depuis 1900
           local->tm_hour,
           local->tm_min,
           local->tm_sec);
    printf("j=%d\n",j);
    printf("m=%d\n",m);
    printf("a=%d\n",a);
    if(j>31 || a == 0)
    {
        return(1);
    }
    if(m>13 ||  m == 0)
    {  
        return(1);
    }
    if(a>local->tm_year + 1900)
    {
        return(1); 
    }

    return(0);
}

void nom_du_fic_id(char * date, char * nom_du_fichier ,char * registre) //le anarana le fichier id ho foronnn
{
    int i=0,n=0,m=0,nbligne=0,ligne=0,champ=0;
    char c;
    char nom[100],texte[255];
    FILE *file;
    for(i=6;i<10;i++)
    {
        nom_du_fichier[nbligne++]=date[i];
    }
    nom_du_fichier[nbligne]='\0';
    nbligne=0;
    i=0;
    strcpy(registre,"naissance_");
    strcat(registre,nom_du_fichier);
    strcpy(nom,"id_");
    strcat(nom,nom_du_fichier);
    file=fopen(registre,"r");
    if(file==NULL)
    {
        strcat(nom,"_");
        strcat(nom,"0");
        strcpy(nom_du_fichier,nom);
        return;
    }
    else
    {
        while(fgets(texte,sizeof(texte),file)!= NULL)
        {
            nbligne++;
        }
         fclose(file);
        file=fopen(registre,"r");
        while ((c = fgetc(file)) != EOF)
        {
            if(ligne==nbligne-1)
            {
                if(c=='\t')
                {
                    champ++;
                    continue;
                }
                if(champ==3)
                {
                    nom_du_fichier[i++]=c;
                }
            }
            if(c=='\n')
            {
                ligne++;
            }
        }
        fclose(file);
        n=i;
        nom_du_fichier[i]='\0';
        for(i=8;i<n;i++)
        {
            c=nom_du_fichier[m];
            nom_du_fichier[m++]=nom_du_fichier[i];
            nom_du_fichier[i]=c;
        }
        nom_du_fichier[m]='\0';
        m=convertion(nom_du_fichier);
        printf("m= %d\n",m);
        m++;
        convertir(m ,nom_du_fichier);
        strcat(nom,"_");
        strcat(nom,nom_du_fichier);
        strcpy(nom_du_fichier,nom);
    }
   
}
void creation_fichier_id(char * nom_fichier, int nbligne )
{
    int y=22,i;
    char texte[255] = {0};
    FILE * file;
    file=fopen(nom_fichier,"w");
    for(i=0;i<nbligne;i++)
    { 
        ajout(texte, y, 0, 255);
        fprintf(file, "%s\n",texte);
        y++;
    }
    fclose(file);
}
void creation_act_id(char * nom_du_fichier, Zaza * ankizy, Hafa * pere, Hafa * mere )
{
    FILE *file;
    char * texte;
    char * texte1;
    texte=malloc(800*sizeof(char));
    texte1=malloc(800*sizeof(char));
    strcpy(texte,"Tamin'ny ");
    strcat(texte,tranforme_date(ankizy->date_de_naissance));
    strcat(texte," tamin'ny ");
    strcat(texte,tranforme_heure(ankizy->heure));
    strcat(texte,"no teraka tao ");
    strcat(texte,ankizy->lieu);
    strcat(texte,"Commune Urbaine Antananarivo Borriboritany voalohany: ");
    strcat(texte,ankizy->nom);
    strcat(texte," ");
    strcat(texte,ankizy->prenom);
    strcat(texte,",");
    strcat(texte,ankizy->sex);
    strcat(texte,",zanak'i ");
    strcat(texte,pere->nom_prenom);
    strcat(texte,",");
    strcat(texte,pere->profession);
    strcat(texte,",");
    strcat(texte,"teraka tao ");
    strcat(texte,pere->lieu);
    strcat(texte," tamin'ny ");
    strcat(texte,tranforme_date(pere->date_de_naissance));
    strcat(texte,",");
    strcat(texte,"monina ao ");
    strcat(texte,pere->adress);
    strcat(texte," sy ");
    strcat(texte,mere->nom_prenom);
    strcat(texte,",");
    strcat(texte,mere->profession);
    strcat(texte,",");
    strcat(texte,"teraka tao ");
    strcat(texte,mere->lieu);
    strcat(texte," tamin'ny ");
    strcat(texte,tranforme_date(mere->date_de_naissance));
    strcat(texte,",");
    strcat(texte,"monina ao ");
    strcat(texte,mere->adress);
    strcat(texte,"\n\n");

    strcpy(texte1,"Nosoraatana androany ");
    strcat(texte1,date_et_heure());// date nanoratana azy
    strcat(texte1,",araka ny fanambarana nataon'i ");
    strcat(texte1,ankizy->manambara);
    strcat(texte1,"izay miara manao sonia aminay,");
    strcat(texte1,ankizy->nom_responsable);
    strcat(texte1,",mpiandraikitra ny soram-piankohonana ao amin'ny Commune Urbaine d'Antananarivo-Boriboritany Voalohany,rehefa novakina taminy ity soratra ity .\n\n");

    strcat(texte1,"              ----------- MANARAKA NY SONYA ------------");
    
    file=fopen(nom_du_fichier,"w");
    fputs(texte,file);
    fputs(texte,file);
    fputs(texte1,file);
    fclose(file);
    


}
void registre_naissance(char * nom_fichier,Zaza * ankizy)
{
    int y=0;
    int ligne=0;
    char texte[255] = {0};
    FILE * file;
    strcpy(texte,ankizy->nom);
    strcat(texte,"\t");
    strcat(texte,ankizy->prenom);
    strcat(texte,"\t");
    strcat(texte,ankizy->date_de_naissance);
    strcat(texte,"\t");
    strcat(texte,ankizy->nom_fic);
    file=fopen(nom_fichier,"a+");
    fprintf(file, "%s\n",texte);
    fclose(file);
}

void enregistrer_naissance()
{
    char naissance[100];
    int ch,x,y,n,te=0;
    int a1,a2,a3,a4=1;
    int lgn[8]={7,8,13,14,19,20,26,27};
    Zaza ankizy;
    Hafa pere,mere;
    alou_hafa(&pere);
    alou_hafa(&mere);
    alou_zaza(&ankizy);
    initial();
    do
    {
        if(a4==1)
        {
            affichage();
        }
        else
        {
            affichage_reponse(&ankizy,&pere,&mere,1);
        }
        movement(lgn,8);
        a1=ajout_zaza(&ankizy,2);
        a2=ajout_hafa(&pere, 9);
        a3=ajout_hafa(&mere, 15);
        a4=0;
    }
    while(a1 !=0 || a2 !=0 || a3!=0);
    
    clear();
    refresh();
    affichage_reponse(&ankizy, &pere, &mere,0);
    refresh();
    nom_du_fic_id( ankizy.date_de_naissance,ankizy.nom_fic,naissance);
    printw("fichier creer");
    getch();
    creation_act_id(ankizy.nom_fic,&ankizy,&pere,&mere );
    clear();
    printw("fichier creer");
    getch();
    registre_naissance(naissance,&ankizy);
    printw("fichier creer");
    getch();
    endwin();
}