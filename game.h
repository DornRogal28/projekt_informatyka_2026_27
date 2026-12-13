#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Asteroida.h"
#include "Dzialo.h"
#include "pocisk.h"
#include "Score.h"

class Game {
private:
    const float width = 640.f;
    const float height = 480.f;

    Dzialo gracz;
    std::vector<Asteroida> wrogowie;
    std::vector<pocisk> pociski;
    Score wynik;

    int indeksWroga = 0;
    int indeksPocisku = 0;
    sf::Clock zegarSpawn;
    sf::Clock zegarStrzalu;

public:
    Game();

    void reset();
    void update();
    void render(sf::RenderTarget& target);
    bool czyKoniecGry() const { return !gracz.czyZyje(); }
    int getScore() const { return wynik.getPunkty(); }
};