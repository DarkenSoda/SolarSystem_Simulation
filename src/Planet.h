#pragma once
#include <SFML/Graphics.hpp>
#include <box2d/box2d.h>
#include <deque>

class Planet {
public:
    Planet(b2World& world, float x, float y, b2Vec2 initialVelocity, 
           float radius = 10.0f, float mass = 100.0f, sf::Color color = sf::Color::Green, float pixelScale = 1.0f);
    
    void setTexture(const sf::Texture& texture);
    void applyGravitationalForce(b2Body* sunBody, float gravitationalConstant);
    void update();
    void drawTrail(sf::RenderWindow& window);
    void draw(sf::RenderWindow& window);
    void drawDebug(sf::RenderWindow& window);
    b2Body* getBody() const { return body; }
    float getRadius() const { return radius; }
    sf::Color getColor() const { return color; }

    bool isCollidingWith(b2Body* otherBody, float otherRadius) const;
    bool isOutOfBounds(float minX, float minY, float maxX, float maxY) const;
    
    
private:
    b2Body* body;
    float radius;
    float pixelScale;

    sf::Color color;
    sf::CircleShape visual;    

    std::deque<sf::Vector2f> trailPoints;
    static const size_t maxTrailPoints = 750;
};
