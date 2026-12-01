#pragma once
#include "ecm.hpp"

class HealthComponent : public Component {
public:
    explicit HealthComponent(Entity* p);

    void update(const float& dt) override;
    void render() override;

    void take_damage(int damage);
    void heal(int amount);
    void add_armour(int amount);

    int get_health() const;
    int get_armour() const;

private:
    int _health = 100;
    int _max_health = 100;
    int _armour = 0;
};