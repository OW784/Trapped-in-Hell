#include "enemycomp.hpp"

EnemyComponent::EnemyComponent(
    Entity* p, std::shared_ptr<Entity> player)
    : Component(p), _player(player)
{
}

void EnemyComponent::update(const float& dt) {
    auto player = _player.lock();

    if (!player || !player->is_alive()) {
        return;
    }

    sf::Vector2f playerPos = player->get_position();
    sf::Vector2f enemyPos = _parent->get_position();

    _direction = 0.f;

    // Determine which direction to move
    if (playerPos.x > enemyPos.x) {
        _direction = 1.f;
    }
    else if (playerPos.x < enemyPos.x) {
        _direction = -1.f;
    }

    // Move towards the player
    enemyPos.x += _direction * _speed * dt;
    _parent->set_position(enemyPos);

    // Update firing cooldown
    if (_cooldown > 0.f) {
        _cooldown -= dt;
    }
}

bool EnemyComponent::can_fire() const {
    return _cooldown <= 0.f && _direction != 0.f;
}

sf::Vector2f EnemyComponent::fire() {
    _cooldown = _fireRate;

    return sf::Vector2f(_direction, 0.f);
}

void EnemyComponent::render() {
}