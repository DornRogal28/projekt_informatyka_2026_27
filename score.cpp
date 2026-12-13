#include "Score.h"
#include <stdexcept>

Score::Score(const std::string& sciezkaCzcionki, sf::Vector2f pozycja, unsigned int rozmiar)
    : tekst(czcionka) 
{
    if (!czcionka.openFromFile(sciezkaCzcionki)) {
        throw std::runtime_error("Nie udalo sie zaladowac czcionki: " + sciezkaCzcionki);
    }

    tekst.setCharacterSize(rozmiar);
    tekst.setFillColor(sf::Color::White);
    tekst.setPosition(pozycja);
    tekst.setString("Punktacja: 0");
}

void Score::dodaj(int ile) {
    punkty += ile;
    tekst.setString("Score: " + std::to_string(punkty));
}

void Score::reset() {
    punkty = 0;
    tekst.setString("Score: 0");
}

void Score::draw(sf::RenderTarget& target) const {
    target.draw(tekst);
}