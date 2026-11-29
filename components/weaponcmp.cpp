#include "weaponcmp.hpp"
#include "renderer.hpp"
#include "game_parameters.hpp"
#include "spritecmp.hpp"
#include <SFML/Window.hpp>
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

void WeaponComponent::fire() {
    _fire_position = get_barrel_pos();

    float rotation = _sprite->getRotation();

    _fire_rotation = rotation / 180.f * M_PI;

    _fire_direction = sf::Vector2f{
        std::cos(_fire_rotation),
        std::sin(_fire_rotation)
    };

    _fire_requested = true;
}



BulletComponent::BulletComponent(Entity* p, sf::Vector2f direction)
    : SpriteComponent(p), _direction(direction)
{
}

void BulletComponent::update(const float& dt) {
    sf::Vector2f new_pos = _parent->get_position() + (_direction * _speed * dt);
    _parent->set_position(new_pos);
    SpriteComponent::update(dt);
}


