#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <thread>
#include <math.h>
#include <optional>
#include <array>


class Dzialo {

private:
    double x, y;
    double kat;
    int vop;
    int vol;
    int hp = 3;
    int r;
    sf::CircleShape kolo;
    sf::RectangleShape lufa;


public:
    Dzialo(double sx, double sy, double skat, int svop, int svol, int sr, int shp = 3)
        : x(sx), y(sy), kat(skat), vop(svop), vol(svol), r(sr), hp(shp)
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
    void trafienie();
    int getHp() const { return hp; }
    bool czyZyje() const { return hp > 0; }
};