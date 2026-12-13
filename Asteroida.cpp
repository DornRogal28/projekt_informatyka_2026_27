#include "Asteroida.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <thread>
#include <math.h>
#include <optional>
#include <array>

void Asteroida::trafienie() {
    if (zniszczony == true) {
        return;
    }
    hp--;
    if (hp == 0) {
        zniszczony = true;
    }
}
void Asteroida::draw(sf::RenderTarget& target) {
    if (zniszczony == false) {
        target.draw(*this);
    }
}

void Asteroida::ruch() {
    this->move(predkosc);
}

void Asteroida::spawn(sf::Vector2f startPos, sf::Vector2f cel, float szybkosc, int r, int L) {
    hp = L;
    zniszczony = false;

    this->setRadius(static_cast<float>(r));
    this->setOrigin({ static_cast<float>(r), static_cast<float>(r) });
    this->setPosition(startPos);
    this->setFillColor(sf::Color::White);

    sf::Vector2f kierunek = cel - startPos;
    if (kierunek != sf::Vector2f(0.f, 0.f)) {
        predkosc = kierunek.normalized() * szybkosc;
    }
    else {
        predkosc = { 0.f, 0.f };
    }
}
bool Asteroida::czykolizja(sf::Vector2f punktDziala) const {
    if (zniszczony) {
        return false;
    }

    sf::Vector2f roznica = this->getPosition() - punktDziala;

    float odleglosc = std::hypot(roznica.x, roznica.y);

    return odleglosc <= this->getRadius();
}