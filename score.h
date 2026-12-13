#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class Score {
private:
    int punkty = 0;
    sf::Font czcionka;
    sf::Text tekst;

public:
    Score(const std::string& sciezkaCzcionki, sf::Vector2f pozycja = { 10.f, 10.f }, unsigned int rozmiar = 24);

    void dodaj(int ile = 100);
    void reset();
    void draw(sf::RenderTarget& target) const;

    int getPunkty() const { return punkty; }
};