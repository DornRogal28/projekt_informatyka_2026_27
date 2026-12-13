#pragma once
#include <SFML/Graphics.hpp>

class pocisk : public sf::CircleShape {
private:
    bool zniszczony = true;
    sf::Vector2f predkosc{ 0.f, 0.f };

public:
    pocisk() = default;

    void spawn(sf::Vector2f startPos, double katStopnie, float szybkosc);
    void ruch(float width, float height);
    void trafienie();
    void draw(sf::RenderTarget& target);

    bool GETzniszczony() const { return zniszczony; }
};