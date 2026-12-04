#pragma once
#include "ecm.hpp"
#include "spritecmp.hpp"
#include <SFML/Graphics.hpp>

struct ShotData {
	sf::Vector2f position;
	sf::Vector2f direction;
	float rotation;
};

class WeaponComponent : public SpriteComponent {
public:
	explicit WeaponComponent(Entity* p);
	void update(const float& dt) override;
	void set_offset(const sf::Vector2f& offset);
	sf::Vector2f get_barrel_pos() const;
	ShotData fire();
	float get_angle() const;
	bool can_fire() const;
	int get_ammo() const;
	void set_ammo(const int num);
private:
	sf::Vector2f _offset;
	sf::Vector2f _barrel{ 15.f, 9.f };
	float _angle = 0.f;
	int _ammo = 60;
	float _fire_rate = 0.2f;
	float _cooldown = 0.f;
};


class BulletComponent : public SpriteComponent {
public:
	explicit BulletComponent(Entity* p, sf::Vector2f direction);
	void update(const float& dt) override;
	int get_damage() const;
	void set_damage(int damage);
	void set_enemy_bullet(bool value);
	bool is_enemy_bullet() const;
private:
	float _speed = 500.f;
	int _damage = 20;
	sf::Vector2f _direction;
	float _lifetime = 3.f;
	bool _enemyBullet = false;
};