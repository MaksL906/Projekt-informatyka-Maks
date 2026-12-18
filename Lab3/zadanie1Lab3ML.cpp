#include <iostream>
#include <thread>
#include <chrono>

class Pilka{

    private:
        int x;
        int y;
        int vx;
        int vy;
        int r;

    public:
        Pilka(int sx,int sy,int svx,int svy,int sr);
        void przesun();
        void odbijX();
        void odbijY();
        bool kolizjaSciana();
        int getX(){return x;}
        int getY(){return y;}
        int getVx(){return vx;}
        int getVy(){return vy;}
        int getR(){return r;}

};

Pilka::Pilka(int sx,int sy,int svx,int svy,int sr){

    if(sx >= 0 && sx <=640){
        x = sx;
    }else{
        x = 100;
    }   
   y = sy;
   vx = svx;
   vy = svy;
   r = sr;

}

void Pilka::przesun(){
    x= x + vx;
    y= y + vy;
}

void Pilka::odbijX(){
    vx=-vx;

}

void Pilka::odbijY(){
    vy=-vy;

}

bool Pilka::kolizjaSciana(){
    bool kolizja = false;
     if(getX() - r < 0 || getX() + r > 640){
            odbijX();
            kolizja = true;
        }

        if(getY() - r < 0 || getY() + r > 480){
            odbijY();
            kolizja = true;
        }

    return kolizja;
}

int main() {
    bool czy_kolizja;

    std::cout << "Demonstracja A \n"; 
    Pilka p1(100, 100, -10, 10, 20);
    for(int i=0;i<100;i++){
        p1.przesun();
        czy_kolizja = p1.kolizjaSciana();

        std::cout << "Krok " << i+1 << ": x=" << p1.getX() << ", y=" << p1.getY() << ", vx=" << p1.getVx() << ", vy=" << p1.getVy();
        if(czy_kolizja == true)
        {
            std::cout << " HIT X-WALL ";
        }
        std::cout <<"\n";
    }

    std::cout << "\n Demonstracja B \n";
    Pilka p2(100, 50, 0, -10, 20);
    for(int i=0; i<100; i++){
        p2.przesun();
        czy_kolizja = p2.kolizjaSciana();

        std::cout << "Krok " << i+1 << ": x=" << p2.getX() << ", y=" << p2.getY() << ", vx=" << p2.getVx() << ", vy=" << p2.getVy();
        if(czy_kolizja == true)
        {
            std::cout << " HIT Y-WALL";
        }
        std::cout << "\n";
    }

    std::cout << "\n Demonstracja C \n";
    Pilka p3(50, 70, -10, -10, 20);
    for(int i=0; i<100; i++){
        p3.przesun();
        czy_kolizja = p3.kolizjaSciana();

        std::cout << "Krok " << i+1 << ": x=" << p3.getX() << ", y=" << p3.getY() << ", vx=" << p3.getVx() << ", vy=" << p3.getVy();
        if(czy_kolizja == true)
        {
            if(p3.getX() - p3.getR() <= 0 || p3.getX() + p3.getR() >= 640){
                std::cout << " HIT X-WALL";
            }
            if(p3.getY() - p3.getR() <= 0 || p3.getY() + p3.getR() >= 480){
                std::cout << " HIT Y-WALL";
            }
        }
        std::cout << "\n";
    }


    return 0;
}
