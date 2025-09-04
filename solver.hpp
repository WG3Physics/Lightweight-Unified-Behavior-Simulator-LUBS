#pragma once
#include <SFML/Graphics.hpp>
//#include <iostream> //TESTING

struct RigidBody {
    sf::Vector2f posOld;
    sf::Vector2f pos;
    sf::Vector2f accel;
    sf::Color color = sf::Color::Black;
    float radius;
    float restitution;

    // Constructor that matches what you want to pass
    RigidBody() = default;
    RigidBody(sf::Vector2f position_, float radius_, float restitution_)
        : pos{ position_ }
        , posOld{ position_ }
        , accel{ 0.0f, 0.0f }
        , radius{ radius_ }
        , restitution{ restitution_ }
    {}

    void update(float dt) {
        const sf::Vector2f displacement = pos - posOld;
        //Update posOld
        posOld = pos;
        //Verlet integration
        pos = pos + displacement + 0.5f * accel * dt * dt;
        //Reset accel
        accel = {};
    }

    void accelerate(sf::Vector2f a) {
        accel += a;
    }

    void setVelocity(sf::Vector2f v, float dt)
    {
        posOld = pos - (v * dt);
    }

    sf::Vector2f getVelocity(float dt) const
    {
        return (pos - posOld) / dt;
    }
};

class Solver {
public:
    RigidBody& addObject(sf::Vector2f pos, float radius, float restitution)
    {
        return objs.emplace_back(pos, radius, restitution);
    }

    void update()
    {
        const float step_dt = getStepDt();
        dt = clock.restart().asSeconds();
        for (uint32_t i{m_sub_steps}; i--;) {
            applyGravity();
            applyWind();
            checkCollisions(step_dt);
            apply_floor_constraint();
            updateObjects(step_dt);
        }
    }

    void setSimulationUpdateRate(uint32_t rate)
    {
        m_frame_dt = 1.0f / static_cast<float>(rate);
    }

    void setSubStepsCount(uint32_t sub_steps)
    {
        m_sub_steps = sub_steps;
    }

    void setWind(sf::Vector2f wind)
    {
        m_wind = wind;
    }

    const std::vector<RigidBody>& getObjects() const
    {
        return objs;
    }

    float getStepDt() const
    {
        return m_frame_dt / static_cast<float>(m_sub_steps);
    }

private:
    std::vector<RigidBody> objs;
    uint32_t m_sub_steps = 1;
    sf::Vector2f m_gravity = { 0.0f, 1000.0f };
    sf::Vector2f m_wind = { 0.0f, 0.0f };
    float m_frame_dt = 0.0f;
    //sf::Vector2f m_constraint_center;
    //float m_constraint_radius = 100.0f;
    float m_floor_y = 900.0f;
    sf::Clock clock;
    float dt = clock.restart().asSeconds();

    void applyGravity()
    {
        for (auto& obj : objs) {
            obj.accelerate(m_gravity);
        }
    }

    void applyWind()
    {
        for (auto& obj : objs) {
            obj.accelerate(m_wind);
        }
    }

    /*void apply_spherical_constraint() {
        for (auto& obj : objs) {
            const sf::Vector2f v = m_constraint_center - obj.pos;
            const float        dist = sqrt(v.x * v.x + v.y * v.y);
            if (dist > (m_constraint_radius - obj.radius)) {
                const sf::Vector2f n = v / dist;
                obj.pos = m_constraint_center - n * (m_constraint_radius - obj.radius);
            }
        }
    }*/

    void apply_floor_constraint() { //OPTIMIZATION NOTE: We are still doing numerous calculations for objects just sitting on the floor, especiall for objects which have no velocity
        for (auto& obj : objs) {
            //const sf::Vector2f v = m_constraint_center - obj.pos;
            //const float        dist = sqrt(v.x * v.x + v.y * v.y);
            if (obj.pos.y > (m_floor_y - obj.radius)) {
                //take velocity and reverse it
                sf::Vector2f v = obj.getVelocity(getStepDt());
                obj.pos = sf::Vector2f(obj.pos.x, m_floor_y-obj.radius); //Set the position just a smidge ABOVE the floor to avoid double checks which will stick it in place.
                obj.setVelocity(sf::Vector2f(v.x,-v.y * obj.restitution), getStepDt());

                //To prevent sinking, decelerate (Normal Force)
                obj.accelerate(-m_gravity);
            }
        }
    }

    void checkCollisions(float dt) //O(n^2) There are better ways to do this that will greatly improve preformance. If you're looking for optimizations, START HERE.
    {
        const float    response_coef = 0.75f;
        const uint64_t objects_count = objs.size();
        // Iterate on all objects
        for (uint64_t i{ 0 }; i < objects_count; ++i) {
            RigidBody& object_1 = objs[i];
            // Iterate on object involved in new collision pairs
            for (uint64_t k{ i + 1 }; k < objects_count; ++k) {
                RigidBody& object_2 = objs[k];
                const sf::Vector2f v = object_1.pos - object_2.pos;
                const float        dist2 = v.x * v.x + v.y * v.y;
                const float        min_dist = object_1.radius + object_2.radius;
                // Check overlapping
                if (dist2 < min_dist * min_dist) {
                    const float        dist = sqrt(dist2);
                    const sf::Vector2f n = v / dist;
                    const float mass_ratio_1 = object_1.radius / (object_1.radius + object_2.radius);
                    const float mass_ratio_2 = object_2.radius / (object_1.radius + object_2.radius);
                    const float delta = 0.5f * response_coef * (dist - min_dist);
                    // Update positions
                    object_1.pos -= n * (mass_ratio_2 * delta);
                    object_2.pos += n * (mass_ratio_1 * delta);
                }
            }
        }
    }

    void updateObjects(float dt)
    {
        for (auto& obj : objs) {
            obj.update(dt);
        }
    }
};
