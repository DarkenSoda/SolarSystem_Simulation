#include "Planet.h"

Planet::Planet(b2World& world, float x, float y, b2Vec2 initialVelocity,
    float radius, float mass, sf::Color color, float pixelScale)
    : radius(radius), color(color), pixelScale(pixelScale) {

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

    body->SetLinearVelocity(initialVelocity);

    float visualRadius = radius / pixelScale;
    visual.setRadius(visualRadius);
    visual.setFillColor(color);
    visual.setOrigin({ visualRadius, visualRadius });
    visual.setScale({ 1.5f, 1.5f });

}

void Planet::setTexture(const sf::Texture& texture) {
    visual.setTexture(&texture);
}

void Planet::applyGravitationalForce(b2Body* sunBody, float gravitationalConstant) {
    b2Vec2 direction = sunBody->GetPosition() - body->GetPosition();
    float distance = direction.Length();

    if (distance > 1.0f) {
        direction.Normalize();
        float forceMagnitude = (gravitationalConstant * sunBody->GetMass() * body->GetMass()) / (distance * distance);
        b2Vec2 force = forceMagnitude * direction;
        body->ApplyForceToCenter(force, true);
    }
}

void Planet::update() {
    b2Vec2 pos = body->GetPosition();
    trailPoints.push_back(sf::Vector2f(pos.x / pixelScale, pos.y / pixelScale));

    if (trailPoints.size() > maxTrailPoints) {
        trailPoints.pop_front();
    }
}

void Planet::drawTrail(sf::RenderWindow& window) {
    for (size_t i = 1; i < trailPoints.size(); ++i) {
        float fade = static_cast<float>(i) / trailPoints.size();
        int alpha = static_cast<int>(fade * 255);
        sf::Vertex v1, v2;
        v1.position = trailPoints[i - 1];
        v1.color = sf::Color(color.r, color.g, color.b, alpha);
        v2.position = trailPoints[i];
        v2.color = sf::Color(color.r, color.g, color.b, alpha);

        sf::Vertex line[2] = { v1, v2 };
        window.draw(line, 2, sf::PrimitiveType::Lines);
    }
}

void Planet::draw(sf::RenderWindow& window) {
    b2Vec2 pos = body->GetPosition();
    visual.setPosition({ pos.x / pixelScale, pos.y / pixelScale });
    window.draw(visual);
}

void Planet::drawDebug(sf::RenderWindow& window) {
    b2Vec2 pos = body->GetPosition();
    sf::CircleShape debugCircle(radius / pixelScale);
    debugCircle.setFillColor(sf::Color::Transparent);
    debugCircle.setOutlineColor(sf::Color::Green);
    debugCircle.setOutlineThickness(2.0f);
    debugCircle.setOrigin({ radius / pixelScale, radius / pixelScale });
    debugCircle.setPosition({ pos.x / pixelScale, pos.y / pixelScale });
    window.draw(debugCircle);
}

bool Planet::isCollidingWith(b2Body* otherBody, float otherRadius) const {
    b2Vec2 diff = body->GetPosition() - otherBody->GetPosition();
    float distance = diff.Length();
    return distance < (radius + otherRadius);
}

bool Planet::isOutOfBounds(float minX, float minY, float maxX, float maxY) const {
    b2Vec2 pos = body->GetPosition();
    return (pos.x - radius < minX || pos.x + radius > maxX ||
            pos.y - radius < minY || pos.y + radius > maxY);
}
