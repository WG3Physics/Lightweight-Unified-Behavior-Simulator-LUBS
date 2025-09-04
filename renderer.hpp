#pragma once
#include "solver.hpp"
#include <SFML/Graphics.hpp>

class Renderer {

public:
    explicit
        Renderer(sf::RenderTarget& target)
        : m_target{ target }
    {

    }

    void render(const Solver& solver) const {
        //Render objects
        sf::CircleShape circle{ 1.0f };
        circle.setPointCount(32);
        circle.setOrigin(sf::Vector2(1.0f, 1.0f));
        const auto& objects = solver.getObjects();
        for (const auto& obj : objects) {
            circle.setPosition(obj.pos);
            circle.setScale(sf::Vector2(obj.radius, obj.radius));
            circle.setFillColor(obj.color);
            m_target.draw(circle);
        }

        //Render Floor
        sf::RectangleShape square(sf::Vector2f(1000.f, 100.f));
        square.setPosition(sf::Vector2f(0.f, 900.f));
        square.setFillColor(sf::Color::Red);
        square.setOutlineColor(sf::Color::White);
        m_target.draw(square);
    }

private:
    sf::RenderTarget& m_target;
};