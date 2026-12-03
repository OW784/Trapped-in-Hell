#include "healthcmp.hpp"

HealthComponent::HealthComponent(Entity* p)
    : Component(p) {
}

void HealthComponent::update(const float& dt) {
}

void HealthComponent::render() {
}

void HealthComponent::take_damage(int damage) {
    if (_armour > 0) {
        _armour -= damage;

        if (_armour < 0) {
            _health += _armour;
            _armour = 0;
        }
    }
    else {
        _health -= damage;
    }

    if (_health < 0) {
        _health = 0;
    }
}

void HealthComponent::heal(int amount) {
    _health += amount;

    if (_health > _max_health) {
        _health = _max_health;
    }
}

void HealthComponent::add_armour(int amount) {
    _armour += amount;
}

int HealthComponent::get_health() const {
    return _health;
}

int HealthComponent::get_armour() const {
    return _armour;
}