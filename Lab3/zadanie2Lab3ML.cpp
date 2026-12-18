#include <iostream>
#include <thread>
#include <chrono>

class Paletka{

    private:
        int x;
        int y;
        int szerokosc;
        int vx;

    public:
        Paletka(int sx,int sy,int sszerokosc,int svx);
        void przesunLewo();
        void przesunPrawo();
        void ograniczRuch(int width);
        int getX(){return x;}
        int getY(){return y;}
        int getSzerokosc(){return szerokosc;}

};

Paletka::Paletka(int sx,int sy,int sszerokosc,int svx){

    if(sx >= 0 && sx <= 640){
        x = sx;
    }else{
        x = 320;
    }
    y = sy;
    szerokosc = sszerokosc;
    vx = svx;

}

void Paletka::przesunLewo(){
    x = x - vx;
}

void Paletka::przesunPrawo(){
    x = x + vx;
}

void Paletka::ograniczRuch(int width){
    if(x - szerokosc/2 < 0){
        x = szerokosc/2;
    }

    if(x + szerokosc/2 > width){
        x = width - szerokosc/2;
    }
}

int main() {
    Paletka pal(320, 450, 80, 10);

    for(int i=0; i<100; i++){
        if(i < 35){
            pal.przesunLewo();
        }else{
            pal.przesunPrawo();
        }

        pal.ograniczRuch(640);

        std::cout << "Krok " << i+1 << ": x=" << pal.getX() << ", y=" << pal.getY() << ", szerokosc=" << pal.getSzerokosc();

        if(pal.getX() - pal.getSzerokosc()/2 <= 0)
        {
            std::cout << " LEWA GRANICA";
        }

        if(pal.getX() + pal.getSzerokosc()/2 >= 640)
        {
            std::cout << " PRAWA GRANICA";
        }

        std::cout << "\n";
    }

    return 0;
}
