#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct{
    char czas[30];
    float temperatura;
    float wilgotnosc;
    float cisnienie;
}Pomiar;

typedef struct{
    int id;
    char nazwa[40];
    char lokalizacja[50];
}Stacja;

typedef struct{
    Stacja stacja;
    Pomiar pomiar;
}Rekord;

int main(){

    Stacja st[3] = {{1, "StacjaPomiarowa1", "GDWrzeszcz"}, {2, "Stacja2", "GDZaspa"}, {3, "Stacja3", "GDSrodmiescie"}};
    Rekord dane_pomiarowe[50];
    time_t currentTime;
    float Tsr = 0;
    float Tmin = 0;
    int N = 15;

    srand(time(NULL));

    
    for(int i=0; i<N;i++){
        dane_pomiarowe[i].stacja = st[i%3];
        dane_pomiarowe[i].pomiar.temperatura = rand()%60-30;
        dane_pomiarowe[i].pomiar.cisnienie = 970 + rand()%60;
        dane_pomiarowe[i].pomiar.wilgotnosc = 30 + rand()%60;
        time(&currentTime);
        strcpy(dane_pomiarowe[i].pomiar.czas, ctime(&currentTime));
        int n = strlen(dane_pomiarowe[i].pomiar.czas);
        dane_pomiarowe[i].pomiar.czas[n-1]=0;
        
    }

    for(int i=0; i<N;i++){
        printf("%d  %s  %s\n",dane_pomiarowe[i].stacja.id, dane_pomiarowe[i].stacja.nazwa, dane_pomiarowe[i].stacja.lokalizacja);
        printf("%s ",dane_pomiarowe[i].pomiar.czas);
        printf("t:%.2f  p:%.2f  h:%.2f\n", dane_pomiarowe[i].pomiar.temperatura, dane_pomiarowe[i].pomiar.cisnienie, dane_pomiarowe[i].pomiar.wilgotnosc);
    }

    for(int i=0; i<N;i++){
        Tsr = Tsr + dane_pomiarowe[i].pomiar.temperatura;
    }
    Tsr = Tsr/N;

    printf("Srednia temperatury:  %f\n", Tsr);

    Tmin = dane_pomiarowe[0].pomiar.temperatura;
    for(int i=0; i<N;i++){
        if (dane_pomiarowe[i].pomiar.temperatura<Tmin){
            Tmin = dane_pomiarowe[i].pomiar.temperatura;
        }
        
    }
    
    return 0;
}