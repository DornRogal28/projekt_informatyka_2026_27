#include "Dzialo.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <thread>
#include <math.h>
#include <optional>
#include <array>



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
void Dzialo::trafienie() {
    if (hp > 0) {
        hp--;
    }
    if (hp == 2) {
        kolo.setFillColor(sf::Color::Yellow);
        lufa.setFillColor(sf::Color::Yellow);
    }
    else if (hp == 1) {
        kolo.setFillColor(sf::Color::Red);
        lufa.setFillColor(sf::Color::Red);
    }
}