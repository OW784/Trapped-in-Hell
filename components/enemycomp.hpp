#pragma once
#include "ecm.hpp"

class EnemyComponent : public Component {
public:
    EnemyComponent(Entity* p, std::shared_ptr<Entity> player);

    void update(const float& dt) override;
    void render() override;

    bool can_fire() const;
    sf::Vector2f fire();

private:
    std::weak_ptr<Entity> _player;

    float _speed = 40.f;
    float _direction = 0.f;

    float _fireRate = 2.f;
    float _cooldown = 2.f;
};