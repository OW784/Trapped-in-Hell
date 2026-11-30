#include <iostream>
#include "scenes.hpp"
#include "level_system.hpp"
#include "game_parameters.hpp"
#include "renderer.hpp"
#include "spritecmp.hpp"
#include "weaponcmp.hpp"
#include "physicscmp.hpp"
#include <SFML/Audio.hpp>

using ls = LevelSystem;
using param = parameters;
using gs = GameSystem;

std::shared_ptr<Scene> Scenes::menu;
std::shared_ptr<Scene> Scenes::level;



void LevelScene::_load_level(const std::string& filepath) {
	ls::load_level(filepath, param::tile_size);


	_player = make_entity();
	sf::Vector2f spawn = ls::get_start_position();

	//centre player horizontally, then adjust so they are standing on the floor and not underneath
	spawn.x += param::tile_size / 2.f;
	spawn.y += param::tile_size;

	spawn.y -= param::player_size[1] / 2.f;

	_player->set_position(spawn);
	std::shared_ptr<PlayerPhysicsComponent> cmp =
		_player->add_component<PlayerPhysicsComponent>(
			sf::Vector2f(param::player_size[0], param::player_size[1]));

	cmp->create_capsule_shape(
		sf::Vector2f(param::player_size[0], param::player_size[1]),
		param::player_weight,
		param::player_friction,
		param::player_restitution);

	auto sprite = _player->add_component<SpriteComponent>();
	auto texture = std::make_shared<sf::Texture>();

	if (!texture->loadFromFile("assets/sprite_sheets/player/walk.png")) {
		throw std::runtime_error("Failed to load player texture");
	}
	texture->setSmooth(false);
	sprite->set_texture(texture);
	sprite->get_sprite().setScale(2.f, 2.f);
	sprite->get_sprite().setOrigin(8.f, 12.f);
	sprite->get_sprite().setTextureRect(
		sf::IntRect(0, 0, 16, 24)
	);

	auto gun_sprite = _player->add_component<WeaponComponent>();
	auto gun_texture = std::make_shared<sf::Texture>();

	if (!gun_texture->loadFromFile("assets/sprite_sheets/gun/gun.png")) {
		throw std::runtime_error("Failed to load gun texture");
	}
	gun_texture->setSmooth(false);
	gun_sprite->set_texture(gun_texture);
	gun_sprite->get_sprite().setScale(2.f, 2.f);
	gun_sprite->get_sprite().setOrigin(8.f, 9.f);
	gun_sprite->get_sprite().setTextureRect(
		sf::IntRect(0, 0, 16, 24)
	);
	gun_sprite->set_offset(sf::Vector2f(0.f, -6.f));
	std::vector<std::vector<sf::Vector2i>> wall_groups = ls::get_groups(ls::WALL);

	for (const std::vector<sf::Vector2i>& walls : wall_groups) {
		_walls.push_back(make_entity());
		_walls.back()->add_component<PlatformComponent>(walls);
	}
}


void LevelScene::load() {
	_backgroundTexture.loadFromFile("assets/backgrounds/hell.png");
	_backgroundTexture.setSmooth(false);

	//load bg music and loop it after the intro starts
	if (!_mainMusic.openFromFile("assets/sounds/BossMusic.wav")) {
		throw std::runtime_error("Failed to load sound");
	}
	sf::Time loopStart = sf::seconds(2.f);
	_mainMusic.setLoopPoints({loopStart, _mainMusic.getDuration() - loopStart});
	_mainMusic.setVolume(50.f);

	_mainMusic.setLoop(true);
	_mainMusic.play();

	_backgroundSprite.setTexture(_backgroundTexture);
	_backgroundSprite.setScale(4.f, 4.f);
	//load the shooting sounds
	if (!_shootBuffer.loadFromFile("assets/sounds/shoot.wav")) {
		throw std::runtime_error("Failed to load shooting sound");
	}

	_shootSound.setBuffer(_shootBuffer);
	_shootSound.setVolume(15.f);

	if (!_hudFont.loadFromFile("assets/fonts/Ithaca.ttf")) {
		throw std::runtime_error("Failed to load HUD font");
	}

	_ammoText.setFont(_hudFont);
	_ammoText.setCharacterSize(24);
	_ammoText.setFillColor(sf::Color::White);
	_ammoText.setPosition(20.f, 20.f);

	_load_level(param::level1);
}

void LevelScene::update(const float& dt) {
	Scene::update(dt);
	auto weapons = _player->get_components<WeaponComponent>();
	auto sprites = _player->get_components<SpriteComponent>();
	//if gun angle goes right or left flip the player sprite towards the mouse.
	if (!weapons.empty() && !sprites.empty()) {
		float angle = weapons[0]->get_angle();
		if (angle > 90.f || angle < -90.f) {
			sprites[0]->get_sprite().setScale(-2.f, 2.f);
		}
		else {
			sprites[0]->get_sprite().setScale(2.f, 2.f);
		}
	}
	if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
		spawnBullet(); 
	}
	if (!weapons.empty()) {
		_ammoText.setString(
			"Ammo: " + std::to_string(weapons[0]->get_ammo())
		);
	}

}

void LevelScene::spawnBullet() {
	auto weapons = _player->get_components<WeaponComponent>();
	//if the player cant shoot dont do anything
	if (weapons.empty() || !weapons[0]->can_fire()) {
		return;
	}
	//fire returns shot data, position, rotation, direction
	auto shot = weapons[0]->fire();
	auto bullet = make_entity();
	//sets all the data to the entity and component
	bullet->set_position(shot.position);
	bullet->set_rotation(shot.rotation);
	auto bullet_sprite = bullet->add_component<BulletComponent>(shot.direction);
	auto texture = std::make_shared<sf::Texture>();
	//after loading set sprite and subtract from ammo
	if (!texture->loadFromFile("assets/sprite_sheets/gun/laser.png")) {
		throw std::runtime_error("Failed to load bullet texture");
	}
	texture->setSmooth(false);
	bullet_sprite->set_texture(texture);
	int ammo = weapons[0]->get_ammo();
	ammo--;
	weapons[0]->set_ammo(ammo);
	_shootSound.play();
}

void LevelScene::render() {
	Renderer::get_window().draw(_backgroundSprite);

	ls::render(Renderer::get_window());

	Scene::render();

	Renderer::queue(&_ammoText);
}

void LevelScene::unload() {
	_walls.clear();
	_player.reset();

	Scene::unload();
}

