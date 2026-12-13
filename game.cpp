#include "Game.h"
#include <cstdlib>

Game::Game()
    : gracz(320, 240, 0, 2, 2, 10),
    wrogowie(15),
    pociski(30),
    wynik("C:/Windows/Fonts/arial.ttf")
{
}

void Game::reset() {
    gracz = Dzialo(320, 240, 0, 2, 2, 10);
    wrogowie.assign(15, Asteroida());
    pociski.assign(30, pocisk());
    wynik.reset();
    indeksWroga = 0;
    indeksPocisku = 0;
    zegarSpawn.restart();
    zegarStrzalu.restart();
}

void Game::update() {
    
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        gracz.obrotLewo();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        gracz.obrotPrawo();
    }

    
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) && zegarStrzalu.getElapsedTime().asSeconds() >= 0.25f) {
        pociski[indeksPocisku].spawn({ width / 2.f, height / 2.f }, gracz.getKat(), 6.f);
        indeksPocisku = (indeksPocisku + 1) % 30;
        zegarStrzalu.restart();
    }

    
    if (zegarSpawn.getElapsedTime().asSeconds() >= 2.f) {
        float x = 0.f, y = 0.f;
        int krawedz = std::rand() % 4 + 1;

        if (krawedz == 1) { y = 0.f;    x = static_cast<float>(std::rand() % 640 + 1); }
        else if (krawedz == 2) { y = static_cast<float>(std::rand() % 480 + 1); x = 0.f; }
        else if (krawedz == 3) { y = 480.f;  x = static_cast<float>(std::rand() % 640 + 1); }
        else if (krawedz == 4) { y = static_cast<float>(std::rand() % 480 + 1); x = 640.f; }

        wrogowie[indeksWroga].spawn({ x, y }, { 320.f, 240.f }, 2.f, 15, 1);
        indeksWroga = (indeksWroga + 1) % 15;
        zegarSpawn.restart();
    }

    
    for (auto& p : pociski) {
        p.ruch(width, height);
        if (p.GETzniszczony()) continue;

        for (auto& wrog : wrogowie) {
            if (wrog.czykolizja(p.getPosition())) {
                wrog.trafienie();
                p.trafienie();
                if (wrog.GETzniszczony()) {
                    wynik.dodaj(100);
                }
                break;
            }
        }
    }

    
    for (auto& wrog : wrogowie) {
        wrog.ruch();
        if (wrog.czykolizja({ 320.f, 240.f })) {
            while (!wrog.GETzniszczony()) {
                wrog.trafienie();
            }
            gracz.trafienie();
        }
    }
}

void Game::render(sf::RenderTarget& target) {
    gracz.draw(target);
    for (auto& wrog : wrogowie) {
        wrog.draw(target);
    }
    for (auto& p : pociski) {
        p.draw(target);
    }
    wynik.draw(target);
}