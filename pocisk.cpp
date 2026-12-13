#include "pocisk.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <thread>
#include <math.h>
#include <optional>
#include <array>

void pocisk::spawn(sf::Vector2f startPos, double katStopnie, float szybkosc) {
    zniszczony = false;

    float r = 3.f;
    this->setRadius(r);
    this->setOrigin({ r, r });
    this->setPosition(startPos);
    this->setFillColor(sf::Color::White);

  
    predkosc = sf::Vector2f(szybkosc, sf::degrees(static_cast<float>(katStopnie)));
}

void pocisk::ruch(float width, float height) {
    if (zniszczony) return;

    this->move(predkosc);


    sf::Vector2f pos = this->getPosition();
    if (pos.x < 0.f || pos.x > width || pos.y < 0.f || pos.y > height) {
        zniszczony = true;
    }
}

void pocisk::trafienie() {
    zniszczony = true;
}

void pocisk::draw(sf::RenderTarget& target) {
    if (!zniszczony) {
        target.draw(*this);
    }
}