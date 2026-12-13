#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class Menu {
private:
    int selectedItemIndex = 0;
    sf::Font czcionka;
    std::vector<sf::Text> opcje;

public:
    Menu(float width, float height, const std::string& sciezkaCzcionki = "C:/Windows/Fonts/arial.ttf");

    void moveUp();
    void moveDown();
    int getSelectedItem() const { return selectedItemIndex; }
    void draw(sf::RenderTarget& target) const;
};