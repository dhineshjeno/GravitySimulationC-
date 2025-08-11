#include <SFML/Graphics.hpp>
#include <cmath>
#include <vector>

struct Particle {
    sf::CircleShape shape;
    sf::Vector2f velocity;

    Particle(float x, float y, float radius, sf::Vector2f vel, sf::Color color) {
        shape.setRadius(radius);
        shape.setFillColor(color);
        shape.setOrigin(radius, radius);
        shape.setPosition(x, y);
        velocity = vel;
    }

    void update(float dt, sf::Vector2f center, float G, float mass) {
        sf::Vector2f pos = shape.getPosition();
        sf::Vector2f dir = center - pos;
        float distSq = dir.x * dir.x + dir.y * dir.y;
        if (distSq < 1.f) return;

        float dist = std::sqrt(distSq);
        sf::Vector2f dirNorm = dir / dist;

        float force = G * mass / distSq;

        
        velocity += dirNorm * force * dt;

    
        shape.move(velocity * dt);
    }
};

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Gravity Simulation");

    
    sf::Vector2f sunPos(400.f, 300.f);
    float sunMass = 5000.f;
    sf::CircleShape sun(20.f);
    sun.setFillColor(sf::Color::Yellow);
    sun.setOrigin(20.f, 20.f);
    sun.setPosition(sunPos);

    
    std::vector<Particle> particles;
    particles.emplace_back(500.f, 300.f, 5.f, sf::Vector2f(0.f, -60.f), sf::Color::Blue);
    particles.emplace_back(600.f, 300.f, 5.f, sf::Vector2f(0.f, -50.f), sf::Color::Blue);
    particles.emplace_back(300.f, 300.f, 5.f, sf::Vector2f(0.f, 70.f), sf::Color::Blue);
    particles.emplace_back(400.f, 100.f, 5.f, sf::Vector2f(80.f, 0.f), sf::Color::Blue);
    particles.emplace_back(400.f, 500.f, 5.f, sf::Vector2f(-80.f, 0.f), sf::Color::Blue);

    
    const float G = 500.f; 
    sf::Clock clock;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        float dt = clock.restart().asSeconds();

        
        for (auto &p : particles) {
            p.update(dt, sunPos, G, sunMass);
        }

        window.clear();
        window.draw(sun);
        for (auto &p : particles) {
            window.draw(p.shape);
        }
        window.display();
    }

    return 0;
}
