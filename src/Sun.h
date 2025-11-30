#pragma once
#include <SFML/Graphics.hpp>
#include <box2d/box2d.h>

class Sun {
public:
    Sun(b2World& world, float x, float y, float radius =40.0f, float mass = 5000.0f, float pixelScale = 1.0f);
    
    void setTexture(const sf::Texture& texture);
    void draw(sf::RenderWindow& window);
    void drawDebug(sf::RenderWindow& window);
    b2Body* getBody() const { return body; }
    float getRadius() const { return radius; }

private:
    b2Body* body;
    sf::CircleShape visual;
    float radius;
    float pixelScale;
};
