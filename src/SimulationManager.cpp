#include "SimulationManager.h"
#include <algorithm>
#include <unordered_set>
#include <random>
#include <cmath>

extern std::mt19937 gen;

SimulationManager::SimulationManager(float gameWidth, float gameHeight, float pixelScale)
    : gameWidth(gameWidth), gameHeight(gameHeight), pixelScale(pixelScale) {
}

void SimulationManager::checkCollisions(Sun& sun) {
    checkSunCollision(sun);
    checkPlanetCollisions();
    removeOutOfBoundsPlanets();
}

void SimulationManager::updateParticles(float deltaTime) {
    for (auto& particle : particles) {
        particle.update(deltaTime);
    }
    
    std::vector<Particle> aliveParticles;
    for (const auto& particle : particles) {
        if (!particle.isDead()) {
            aliveParticles.push_back(particle);
        }
    }
    particles = std::move(aliveParticles);
}

void SimulationManager::drawParticles(sf::RenderWindow& window) {
    for (auto& particle : particles) {
        particle.draw(window);
    }
}

void SimulationManager::checkSunCollision(Sun& sun) {
    auto it = planets.begin();
    while (it != planets.end()) {
        Planet* planet = it->get();
        if (planet->isCollidingWith(sun.getBody(), sun.getRadius())) {
            b2Vec2 pos = planet->getBody()->GetPosition();
            sf::Vector2f screenPos(pos.x / pixelScale, pos.y / pixelScale);
            createExplosion(screenPos, planet->getColor(), 30);
            it = planets.erase(it);
        }
        else {
            ++it;
        }
    }
}

void SimulationManager::checkPlanetCollisions() {
    std::unordered_set<size_t> toRemove;

    for (size_t i = 0; i < planets.size(); ++i) {
        for (size_t j = i + 1; j < planets.size(); ++j) {
            if (planets[i]->isCollidingWith(planets[j]->getBody(), planets[j]->getRadius())) {
                b2Vec2 pos1 = planets[i]->getBody()->GetPosition();
                b2Vec2 pos2 = planets[j]->getBody()->GetPosition();
                b2Vec2 midPoint = 0.5f * (pos1 + pos2);
                sf::Vector2f screenPos(midPoint.x / pixelScale, midPoint.y / pixelScale);

                sf::Color color1 = planets[i]->getColor();
                sf::Color color2 = planets[j]->getColor();
                sf::Color mixedColor(
                    (color1.r + color2.r) / 2,
                    (color1.g + color2.g) / 2,
                    (color1.b + color2.b) / 2
                );

                createExplosion(screenPos, mixedColor, 80);

                toRemove.insert(i);
                toRemove.insert(j);
            }
        }
    }

    for (size_t idx : toRemove) {
        planets.erase(planets.begin() + idx);
    }
}

void SimulationManager::removeOutOfBoundsPlanets() {
    float minX = 0.0f;
    float minY = 0.0f;
    float maxX = gameWidth * pixelScale;
    float maxY = gameHeight * pixelScale;

    auto it = planets.begin();
    while (it != planets.end()) {
        Planet* planet = it->get();
        if (planet->isOutOfBounds(minX, minY, maxX, maxY)) {
            b2Vec2 pos = planet->getBody()->GetPosition();
            sf::Vector2f screenPos(pos.x / pixelScale, pos.y / pixelScale);
            createExplosion(screenPos, planet->getColor(), 25);
            it = planets.erase(it);
        }
        else {
            ++it;
        }
    }
}

void SimulationManager::createExplosion(sf::Vector2f position, sf::Color color, int count) {
    std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * 3.14159f);
    std::uniform_real_distribution<float> speedDist(50.0f, 200.0f);
    std::uniform_real_distribution<float> lifeDist(0.5f, 1.5f);

    for (int i = 0; i < count; ++i) {
        float angle = angleDist(gen);
        float speed = speedDist(gen);
        sf::Vector2f velocity(std::cos(angle) * speed, std::sin(angle) * speed);

        sf::Color particleColor = color;
        particleColor.r = std::min(255, static_cast<int>(color.r * (0.8f + 0.4f * static_cast<float>(rand()) / RAND_MAX)));
        particleColor.g = std::min(255, static_cast<int>(color.g * (0.8f + 0.4f * static_cast<float>(rand()) / RAND_MAX)));
        particleColor.b = std::min(255, static_cast<int>(color.b * (0.8f + 0.4f * static_cast<float>(rand()) / RAND_MAX)));

        particles.emplace_back(position, velocity, particleColor, lifeDist(gen));
    }
}
