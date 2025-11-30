#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "Planet.h"
#include "Sun.h"
#include "Particle.h"

class SimulationManager {
public:
    SimulationManager(float gameWidth, float gameHeight, float pixelScale);
    
    void checkCollisions(Sun& sun);
    void updateParticles(float deltaTime);
    void drawParticles(sf::RenderWindow& window);
    
    std::vector<std::unique_ptr<Planet>>& getPlanets() { return planets; }
    std::vector<Particle>& getParticles() { return particles; }

private:
    void checkSunCollision(Sun& sun);
    void checkPlanetCollisions();
    void removeOutOfBoundsPlanets();
    void createExplosion(sf::Vector2f position, sf::Color color, int count);

    std::vector<std::unique_ptr<Planet>> planets;
    std::vector<Particle> particles;
    
    float gameWidth;
    float gameHeight;
    float pixelScale;
};
