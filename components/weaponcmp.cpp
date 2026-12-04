#include "weaponcmp.hpp"
#include "renderer.hpp"
#include "game_parameters.hpp"
#include "spritecmp.hpp"
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include <cmath>

WeaponComponent::WeaponComponent(Entity* p)
    : SpriteComponent(p)
{
}


void WeaponComponent::update(const float& dt) {
    _sprite->setPosition(_parent->get_position() + _offset);

    auto& window = Renderer::get_window();
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    // Find where the mouse is pointing in the game world
    sf::Vector2f mouseWorld = window.mapPixelToCoords(mousePos);


    //calculates the angle from the weapon towards the mouse in radians
    float angle = std::atan2(
        mouseWorld.y - _sprite->getPosition().y,
        mouseWorld.x - _sprite->getPosition().x
    );
    //converts radians to degrees
    _angle = angle / M_PI * 180.f;

    if (_angle > 90.f || _angle < -90.f) {
        _sprite->setScale(2.f, -2.f);
    }
    else {
        _sprite->setScale(2.f, 2.f);
    }

    _sprite->setRotation(_angle);

    if (_cooldown > 0.f) {
        _cooldown -= dt;
    }
}

bool WeaponComponent::can_fire() const {
    return _cooldown <= 0.f && _ammo > 0;
}

float WeaponComponent::get_angle() const {
    return _angle;
}

void WeaponComponent::set_offset(const sf::Vector2f& offset) {
    _offset = offset;
}

sf::Vector2f WeaponComponent::get_barrel_pos() const {
    const sf::Transform& transform = _sprite->getTransform();
    return transform.transformPoint(_barrel);
}

ShotData WeaponComponent::fire() {
    ShotData shot;

    _cooldown = _fire_rate;

    shot.position = get_barrel_pos();

    float rotation = _sprite->getRotation();

    shot.rotation = rotation / 180.f * M_PI;

    shot.direction = sf::Vector2f{
        std::cos(shot.rotation),
        std::sin(shot.rotation)
    };

    return shot;
}

int WeaponComponent::get_ammo() const {
    return _ammo;
}

void WeaponComponent::set_ammo(const int num) {
    _ammo = num;
}

BulletComponent::BulletComponent(Entity* p, sf::Vector2f direction)
    : SpriteComponent(p), _direction(direction)
{
}

void BulletComponent::update(const float& dt) {
    _lifetime -= dt;
    if (_lifetime <= 0.f) {
        _parent->set_for_delete();
    }
    sf::Vector2f new_pos = _parent->get_position() + (_direction * _speed * dt);
    _parent->set_position(new_pos);
 
    SpriteComponent::update(dt);
}

int BulletComponent::get_damage() const {
    return _damage;
}

void BulletComponent::set_enemy_bullet(bool value) {
    _enemyBullet = value;
}

bool BulletComponent::is_enemy_bullet() const {
    return _enemyBullet;
}

void BulletComponent::set_damage(int damage) {
    _damage = damage;
}
