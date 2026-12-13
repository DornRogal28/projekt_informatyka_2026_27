#include "Menu.h"
#include <stdexcept>

Menu::Menu(float width, float height, const std::string& sciezkaCzcionki) {
    if (!czcionka.openFromFile(sciezkaCzcionki)) {
        throw std::runtime_error("Nie udalo sie zaladowac czcionki w Menu!");
    }

    std::vector<std::string> nazwy = { "Nowa gra", "Wyjscie" };

    for (size_t i = 0; i < nazwy.size(); ++i) {
        sf::Text tekst(czcionka);
        tekst.setString(nazwy[i]);
        tekst.setCharacterSize(32);
        tekst.setFillColor(i == 0 ? sf::Color::Red : sf::Color::White);

        sf::FloatRect bounds = tekst.getLocalBounds();
        tekst.setOrigin({ bounds.position.x + bounds.size.x / 2.f, bounds.position.y + bounds.size.y / 2.f });
        tekst.setPosition({ width / 2.f, height / (nazwy.size() + 1) * (i + 1) });

        opcje.push_back(tekst);
    }
}

void Menu::moveUp() {
    if (selectedItemIndex - 1 >= 0) {
        opcje[selectedItemIndex].setFillColor(sf::Color::White);
        selectedItemIndex--;
        opcje[selectedItemIndex].setFillColor(sf::Color::Red);
    }
}

void Menu::moveDown() {
    if (selectedItemIndex + 1 < static_cast<int>(opcje.size())) {
        opcje[selectedItemIndex].setFillColor(sf::Color::White);
        selectedItemIndex++;
        opcje[selectedItemIndex].setFillColor(sf::Color::Red);
    }
}

void Menu::draw(sf::RenderTarget& target) const {
    for (const auto& opcja : opcje) {
        target.draw(opcja);
    }
}