#include <SFML/Graphics.hpp>
#include <box2d/box2d.h>
#include <iostream>
#include <vector>
#include <memory>
#include <random>
#include "Time.h"
#include "SimulationManager.h"

const float PIXEL_SCALE = 1.0f;
const float G = 100.0f;
const float initialSpeed = 500.0f;
const float sizeScale = 15.0f;
const int maxPlanets = 7;
std::random_device rd;
std::mt19937 gen(rd());
std::uniform_real_distribution<float> massDist(200.0f, 400.0f);
std::uniform_real_distribution<float> speedMultiplier(1.0f, 2.0f);
std::uniform_int_distribution<int> colorDist(50, 255);
std::uniform_int_distribution<int> planetTextureDist(0, 7);

int main() {
    const float gameWidth = 800.0f;
    const float gameHeight = 800.0f;

    sf::RenderWindow window(sf::VideoMode({ 800, 800 }), "SolarSystem", sf::Style::Default);
    window.setFramerateLimit(60);

    sf::View view(sf::FloatRect({ 0.0f, 0.0f }, { gameWidth, gameHeight }));
    window.setView(view);

    sf::Texture backgroundTexture1, backgroundTexture2;
    if (!backgroundTexture1.loadFromFile("assets/Planet Pixel/background1.png")) {
        std::cerr << "Failed to load background texture 1!" << std::endl;
        return -1;
    }
    if (!backgroundTexture2.loadFromFile("assets/Planet Pixel/background2.png")) {
        std::cerr << "Failed to load background texture 2!" << std::endl;
        return -1;
    }

    sf::Sprite background(backgroundTexture1);

    sf::Vector2u bgSize = backgroundTexture1.getSize();
    sf::Vector2u windowSize = window.getSize();
    float scaleX = static_cast<float>(windowSize.x) / bgSize.x;
    float scaleY = static_cast<float>(windowSize.y) / bgSize.y;
    background.setScale({ scaleX, scaleY });

    float animationSpeed = 0.5f;
    float lastFrameTime = 0.0f;
    bool useFrame1 = true;

    sf::Texture planetSheetTexture;
    if (!planetSheetTexture.loadFromFile("assets/Planet Pixel/planet_Sheet.png")) {
        std::cerr << "Failed to load planet sprite sheet!" << std::endl;
        return -1;
    }

    std::vector<sf::Texture> planetTextures;
    sf::Vector2u sheetSize = planetSheetTexture.getSize();
    int planetSize = sheetSize.x / 3;

    for (int y = 0; y < 3; ++y) {
        for (int x = 0; x < 3; ++x) {
            sf::Texture planetTex;
            if (!planetTex.loadFromImage(planetSheetTexture.copyToImage(),
                true,
                sf::IntRect({ x * planetSize, y * planetSize }, { planetSize, planetSize }))) {
                std::cerr << "Failed to load planet texture from sprite sheet!" << std::endl;
                return -1;
            }
            planetTextures.push_back(std::move(planetTex));
        }
    }

    sf::Texture sunTexture = std::move(planetTextures[8]);
    planetTextures.pop_back();


    b2Vec2 gravity(0.0f, 0.0f);
    b2World world(gravity);

    Sun sun(world, 400.0f * PIXEL_SCALE, 400.0f * PIXEL_SCALE, 40.0f, 5000.0f, PIXEL_SCALE);
    sun.setTexture(sunTexture);
    
    SimulationManager simulation(gameWidth, gameHeight, PIXEL_SCALE);
    auto& planets = simulation.getPlanets();

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (event->is<sf::Event::Resized>()) {
                auto size = event->getIf<sf::Event::Resized>();
                float windowWidth = static_cast<float>(size->size.x);
                float windowHeight = static_cast<float>(size->size.y);

                float windowRatio = windowWidth / windowHeight;
                float viewRatio = gameWidth / gameHeight;

                sf::FloatRect viewport;
                if (windowRatio > viewRatio) {
                    // Window is wider than view
                    float viewportWidth = viewRatio / windowRatio;
                    viewport = sf::FloatRect({ (1.0f - viewportWidth) / 2.0f, 0.0f }, { viewportWidth, 1.0f });
                }
                else {
                    // Window is taller than view
                    float viewportHeight = windowRatio / viewRatio;
                    viewport = sf::FloatRect({ 0.0f, (1.0f - viewportHeight) / 2.0f }, { 1.0f, viewportHeight });
                }

                view.setViewport(viewport);
                window.setView(view);
            }

            if (!event->is<sf::Event::MouseButtonPressed>())
                continue;
            if (event->getIf<sf::Event::MouseButtonPressed>()->button != sf::Mouse::Button::Left)
                continue;
            if (planets.size() >= maxPlanets)
                continue;

            sf::Vector2i mousePixelPos = sf::Mouse::getPosition(window);
            sf::Vector2f mousePos = window.mapPixelToCoords(mousePixelPos);
            float x = mousePos.x * PIXEL_SCALE;
            float y = mousePos.y * PIXEL_SCALE;

            float mass = massDist(gen);
            float radius = mass / sizeScale;
            float speedMult = speedMultiplier(gen);
            sf::Color color(colorDist(gen), colorDist(gen), colorDist(gen));

            b2Vec2 toSun = sun.getBody()->GetPosition() - b2Vec2(x, y);
            float distance = toSun.Length();
            float orbitalSpeed = (initialSpeed * speedMult) / sqrtf(distance);
            b2Vec2 velocity(-toSun.y, toSun.x);
            velocity.Normalize();
            velocity *= orbitalSpeed;

            auto planet = std::make_unique<Planet>(world, x, y, velocity, radius, mass, color, PIXEL_SCALE);

            int texIndex = planetTextureDist(gen);
            planet->setTexture(planetTextures[texIndex]);

            planets.push_back(std::move(planet));

        }

        Utils::Time::Update();

        if (Utils::Time::time - lastFrameTime >= animationSpeed) {
            useFrame1 = !useFrame1;
            background.setTexture(useFrame1 ? backgroundTexture1 : backgroundTexture2);
            lastFrameTime = Utils::Time::time;
        }

        for (auto& planet : planets) {
            planet->applyGravitationalForce(sun.getBody(), G);
            planet->update();
        }

        world.Step(Utils::Time::fixedDeltaTime, 8, 3);

        simulation.checkCollisions(sun);
        simulation.updateParticles(Utils::Time::deltaTime);

        window.clear(sf::Color::Black);

        window.draw(background);

        for (auto& planet : planets) {
            planet->drawTrail(window);
        }

        sun.draw(window);
        for (auto& planet : planets) {
            planet->draw(window);
        }

        simulation.drawParticles(window);

        // debug colliders
        // sun.drawDebug(window);
        // for (auto& planet : planets) {
        //     planet->drawDebug(window);
        // }

        window.display();
    }

    return 0;
}
