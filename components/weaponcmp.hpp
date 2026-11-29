#pragma once
#include "ecm.hpp"
#include "spritecmp.hpp"
#include <SFML/Graphics.hpp>

class WeaponComponent : public SpriteComponent {
public:
	explicit WeaponComponent(Entity* p);
	void update(const float& dt) override;
	void set_offset(const sf::Vector2f& offset);
	sf::Vector2f get_barrel_pos() const;
	void fire();
	float get_angle() const;
private:
	sf::Vector2f _offset;
	sf::Vector2f _barrel{ 15.f, 9.f };
	float _angle = 0.f;
	int _ammo;
	bool _fire_requested = false;
	sf::Vector2f _fire_position;
	sf::Vector2f _fire_direction;
	float _fire_rotation = 0.f;
};


class BulletComponent : public SpriteComponent {
public:
	explicit BulletComponent(Entity* p, sf::Vector2f direction);
	void update(const float& dt) override;
private:
	float _speed = 500.f;
	float _damage;
	sf::Vector2f _direction;
};