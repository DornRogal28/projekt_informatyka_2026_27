#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <thread>
#include <math.h>
#include <optional>
#include <array>
#include <cmath>

class Asteroida : public sf::CircleShape {
private:
    int hp;
    bool zniszczony;
    sf::Vector2f predkosc;
public:
    Asteroida() = default;

    Asteroida(sf::Vector2f startPos, sf::Vector2f cel, float szybkosc, int r, int L)
        :hp(L), zniszczony(false){
        this->setPosition(startPos);
        this->setRadius(r);
        this->setFillColor(sf::Color::White);
        setOrigin({ static_cast<float>(r), static_cast<float>(r) });

        sf::Vector2f kierunek = cel - startPos;
        predkosc = kierunek.normalized() * szybkosc;
    }
    void trafienie();
    void ruch();
    bool GETzniszczony() const { return zniszczony; };
    int GEThp() const { return hp; };
    void draw(sf::RenderTarget& target);
    void spawn(sf::Vector2f startPos, sf::Vector2f cel, float szybkosc, int r, int L);
    bool czykolizja(sf::Vector2f punktDziala) const;
};      