#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct{
    char czas[30];
    float moc_w;
}ProbaMocy;

int main(){

    ProbaMocy p[8];
    time_t currentTime;
    int N = 8;
    float dt = 15;
    float E = 0;
    float Psr = 0;
    float Esr = 0;

    srand(time(NULL));

    for(int i=0; i<N;i++){
        p[i].moc_w = 100 + rand()%700;
        time(&currentTime);
        strcpy(p[i].czas, ctime(&currentTime));
        int n = strlen(p[i].czas);
        p[i].czas[n-1]=0;
    }

    for(int i=0; i<N;i++){
        printf("%d  %s  P:%.2f W\n", i+1, p[i].czas, p[i].moc_w);
    }

    for(int i=0; i<N-1;i++){
        E = E + ((p[i].moc_w + p[i+1].moc_w)/2) * (dt/60) * (1.0/1000);
    }

    for(int i=0; i<N;i++){
        Psr = Psr + p[i].moc_w;
    }
    Psr = Psr/N;

    Esr = Psr * (N-1) * (dt/60) * (1.0/1000);

    printf("Energia obliczona metoda trapezow: %f kWh\n", E);
    printf("Energia ze sredniej mocy: %f kWh\n", Esr);

    return 0;
}