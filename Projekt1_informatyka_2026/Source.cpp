#include <SFML/Graphics.hpp>
#include <iostream>
#include <thread>
#include <math.h>


class Dzialo {

private:
    double x, y;
    double kat;
    int vop;
    int vol;
    int r;
    sf::CircleShape kolo;      
    sf::RectangleShape lufa;  


public:
    Dzialo(double sx, double sy, double skat, int svop, int svol, int sr)
        : x(sx), y(sy), kat(skat), vop(svop), vol(svol), r(sr)
    {
        kolo.setRadius(static_cast<float>(r));
        kolo.setOrigin(sf::Vector2f(static_cast<float>(r), static_cast<float>(r)));
        kolo.setPosition(sf::Vector2f(static_cast<float>(x), static_cast<float>(y)));

        lufa.setSize(sf::Vector2f(static_cast<float>(r) * 2.f, static_cast<float>(r) * 0.5f));
        lufa.setOrigin(sf::Vector2f(0.f, static_cast<float>(r) * 0.25f));
        lufa.setPosition(sf::Vector2f(static_cast<float>(x), static_cast<float>(y)));
    }
    void obrotPrawo();
    void obrotLewo();
    void strzel();
    void draw(sf::RenderTarget& target);
    double getX() {
        return x;
    }
    double getY() {
        return y;
    }
    double getKat() {
        return kat;
    }
};


void Dzialo::obrotPrawo() {
    kat = kat + vop;
    lufa.setRotation(sf::degrees(static_cast<float>(kat)));
}

void Dzialo::obrotLewo() {
    kat = kat - vol;
    lufa.setRotation(sf::degrees(static_cast<float>(kat)));
}
void Dzialo::draw(sf::RenderTarget& target) {
    target.draw(kolo);
    target.draw(lufa);
}



class pocisk{
private:
    double kat;
    int v;
    int x;
    int y;
    int vx;
    int vy;
public:
    pocisk(double skat, int v, int sx, int sy, int svx, int svy);
    void kierunek();
    void przesun();
    int getX() {
        return x;
    }
    int getY() {
        return y;
    }
    int getKat() {
        return kat;
    }
};
pocisk::pocisk(double skat, int v, int sx, int sy, int svx, int svy) {

}
void pocisk::kierunek(){
    vx = std::cos(kat) * v;
    vx = std::sin(kat) * v;
}

int main() {


    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;
    sf::RenderWindow window(sf::VideoMode({ (unsigned)WIDTH, (unsigned)HEIGHT }), "Asteroids");
    window.setFramerateLimit(60);

    Dzialo gracz(320, 240, 0, 1, 1, 10);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            gracz.obrotLewo();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            gracz.obrotPrawo();
        }
        window.clear();
        gracz.draw(window);
        window.display();
    }
    return 0;
}