#include <iostream>
#include <SFML/Graphics.hpp>
#include "solver.hpp"
#include "renderer.hpp"
#include <random>

//Random vector maker
sf::Vector2f randomVec2f(float min = -500.f, float max = 1000.f) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(min, max);

    return sf::Vector2f(dist(gen), 100);
}

int main()
{
    //Init tools
    sf::Clock clock;
    bool pressed = false;
    sf::ContextSettings settings;
    const uint32_t frame_rate = 60;
    sf::RenderWindow window(sf::VideoMode({ 1000, 1000 }), "Lightweight Unified Behavior Simulator LUBS");
    window.setFramerateLimit(frame_rate);

    Solver   solver;
    Renderer renderer{ window };

    //Settings
    const float spawn_delay = 0.25f;
    float rad = 10.0f;
    float restitution = 0.9f;
    //Solver Setting
    solver.setSubStepsCount(8);
    solver.setSimulationUpdateRate(frame_rate);
    solver.setWind(sf::Vector2f(0.0f, 0.0f));

    while (window.isOpen())
    {

        //Closing
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        //Spawn objects with Mouse(Draw)
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right) && clock.getElapsedTime().asSeconds() >= spawn_delay) {
            clock.restart();
            sf::Vector2i mousePosWindow = sf::Mouse::getPosition(window);
            solver.addObject(static_cast<sf::Vector2f>(mousePosWindow), rad, restitution);
        }
        //Spawn objects with Mouse(Single)
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
            if (not pressed) {
                sf::Vector2i mousePosWindow = sf::Mouse::getPosition(window);
                solver.addObject(static_cast<sf::Vector2f>(mousePosWindow), rad, restitution);
            }
            pressed = true;
        }
        else {
            pressed = false;
        }

        //Random spawns
        /*if (clock.getElapsedTime().asSeconds() >= spawn_delay) {
            clock.restart();
            sf::Vector2f pos = randomVec2f();
            solver.addObject(pos, rad, restitution);
        }*/

        //Clear old frame and display the next
        solver.update();
        window.clear(sf::Color::Blue);
        renderer.render(solver);
        window.display();

    }
    return 0;
}