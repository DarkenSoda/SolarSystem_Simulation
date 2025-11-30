#include "Sun.h"

Sun::Sun(b2World& world, float x, float y, float radius, float mass, float pixelScale)
    : radius(radius), pixelScale(pixelScale) {
    
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.position.Set(x, y);
    bodyDef.gravityScale = 0.0f;
    body = world.CreateBody(&bodyDef);
    
    b2CircleShape shape;
    shape.m_radius = radius;
    
    b2FixtureDef fixtureDef;
    fixtureDef.shape = &shape;
    fixtureDef.density = 1.0f;
    fixtureDef.isSensor = true;
    body->CreateFixture(&fixtureDef);
    
    b2MassData massData;
    massData.mass = mass;
    massData.center = b2Vec2(0.0f, 0.0f);
    massData.I = 0.5f * mass * radius * radius;
    body->SetMassData(&massData);
    
    float visualRadius = radius / pixelScale;
    visual.setRadius(visualRadius);
    visual.setFillColor(sf::Color::Yellow);
    visual.setOrigin({ visualRadius, visualRadius });
    visual.setScale({ 1.5f, 1.5f });
}

void Sun::setTexture(const sf::Texture& texture) {
    visual.setTexture(&texture);
}

void Sun::draw(sf::RenderWindow& window) {
    b2Vec2 pos = body->GetPosition();
    visual.setPosition({ pos.x / pixelScale, pos.y / pixelScale });
    window.draw(visual);
}

void Sun::drawDebug(sf::RenderWindow& window) {
    b2Vec2 pos = body->GetPosition();
    sf::CircleShape debugCircle(radius / pixelScale);
    debugCircle.setFillColor(sf::Color::Transparent);
    debugCircle.setOutlineColor(sf::Color::Red);
    debugCircle.setOutlineThickness(2.0f);
    debugCircle.setOrigin({ radius / pixelScale, radius / pixelScale });
    debugCircle.setPosition({ pos.x / pixelScale, pos.y / pixelScale });
    window.draw(debugCircle);
}
