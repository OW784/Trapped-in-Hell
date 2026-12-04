#include <iostream>
#include "scenes.hpp"


using ls = LevelSystem;
using param = parameters;
using gs = GameSystem;

std::shared_ptr<Scene> Scenes::menu;
std::shared_ptr<Scene> Scenes::level;



void LevelScene::_load_level(const std::string& filepath) {
	ls::load_level(filepath, param::tile_size);

	SpawnPlayer();


	spawnWalls();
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
	_healthBackground.setSize(sf::Vector2f(200.f, 20.f));
	_healthBackground.setPosition(20.f, 55.f);
	_healthBackground.setFillColor(sf::Color(70, 70, 70));

	_healthBar.setSize(sf::Vector2f(200.f, 20.f));
	_healthBar.setPosition(20.f, 55.f);
	_healthBar.setFillColor(sf::Color::Green);

	_armourBackground.setSize(sf::Vector2f(200.f, 20.f));
	_armourBackground.setPosition(20.f, 85.f);
	_armourBackground.setFillColor(sf::Color(70, 70, 70));

	_armourBar.setSize(sf::Vector2f(0.f, 20.f));
	_armourBar.setPosition(20.f, 85.f);
	_armourBar.setFillColor(sf::Color::Blue);

	_load_level(param::level1);
	


	
	_gameOver = false;

	
}


void LevelScene::update(const float& dt) {
	Scene::update(dt);

	checkBulletCollisions();
	checkEnemyBulletCollisions();
	updateEnemyShooting();
	checkAirDamage(dt);
	checkPlayerDeath();
	

	checkPlayerDeath();

	if (!_gameOver) {
		checkWave();
	}

	if (_gameOver) {
		auto gameOverScene = std::make_shared<GameOverScene>();

		gameOverScene->set_game_won(_won);
		gameOverScene->load();

		_mainMusic.stop();
		unload();

		GameSystem::set_active_scene(gameOverScene);

		return;
	}


	auto health = _player->get_components<HealthComponent>();
	if (!_healthCollected && !health.empty()) {
		sf::Vector2f pos = _player->get_position();

		if (_healthPickup.getGlobalBounds().intersects(
			sf::FloatRect(pos.x - 10.f, pos.y - 24.f, 20.f, 48.f))) {

			if (health[0]->get_health() < 100) {
				health[0]->heal(50);
				_healthCollected = true;
			}
		}
	}
	if (!_armourCollected && !health.empty()) {
		sf::Vector2f pos = _player->get_position();

		if (_armourPickup.getGlobalBounds().intersects(
			sf::FloatRect(pos.x - 10.f, pos.y - 24.f, 20.f, 48.f))) {

			health[0]->add_armour(50);
			_armourCollected = true;
		}
	}
	if (!health.empty()) {
		_healthBar.setSize(sf::Vector2f(
			health[0]->get_health() * 2.f, 20.f));

		_armourBar.setSize(sf::Vector2f(
			health[0]->get_armour() * 2.f, 20.f));
	}
	auto weapons = _player->get_components<WeaponComponent>();
	if (!_ammoCollected && !weapons.empty()) {
		sf::Vector2f pos = _player->get_position();

		if (_ammoPickup.getGlobalBounds().intersects(
			sf::FloatRect(pos.x - 10.f, pos.y - 24.f, 20.f, 48.f))) {

			weapons[0]->set_ammo(weapons[0]->get_ammo() + 30);
			_ammoCollected = true;
		}
	}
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
	if (!_healthCollected) {
		Renderer::queue(&_healthPickup);
	}
	if (!_armourCollected) {
		Renderer::queue(&_armourPickup);
	}
	if (!_ammoCollected) {
		Renderer::queue(&_ammoPickup);
	}
	Renderer::queue(&_healthBackground);
	Renderer::queue(&_healthBar);
	Renderer::queue(&_armourBackground);
	Renderer::queue(&_armourBar);
}

void LevelScene::unload() {
	_walls.clear();
	_player.reset();

	Scene::unload();
}

void LevelScene::SpawnPlayer() {
	_player = make_entity();
	sf::Vector2f spawn = ls::get_start_position();

	//centre player horizontally, then adjust so they are standing on the floor and not underneath
	spawn.x += param::tile_size / 2.f;
	spawn.y += param::tile_size;

	spawn.y -= param::player_size[1] / 2.f;

	_player->set_position(spawn);
	_player->add_component<HealthComponent>();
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
	
}

void LevelScene::spawnEnemy(sf::Vector2f position) {
	auto enemy = make_entity();

	enemy->set_position(position);

	enemy->add_component<HealthComponent>();
	enemy->add_component<EnemyComponent>(_player);

	auto sprite = enemy->add_component<SpriteComponent>();
	auto texture = std::make_shared<sf::Texture>();

	if (!texture->loadFromFile("assets/enemy/SorceressLeftIdle.png")) {
		throw std::runtime_error("Failed to load enemy texture");
	}

	texture->setSmooth(false);
	sprite->set_texture(texture);

	sprite->get_sprite().setTextureRect(
		sf::IntRect(14, 10, 18, 32)
	);

	sprite->get_sprite().setOrigin(9.f, 16.f);
	sprite->get_sprite().setScale(2.f, 2.f);

	sprite->update(0.f);
}



void LevelScene::checkBulletCollisions() {
	for (auto& entity : get_entities()) {
		if (!entity->is_alive()) {
			continue;
		}

		auto bullets = entity->get_components<BulletComponent>();

		if (bullets.empty()) {
			continue;
		}

		if (bullets[0]->is_enemy_bullet()) {
			continue;
		}

		auto bulletBounds =
			bullets[0]->get_sprite().getGlobalBounds();

		
		for (auto& enemy : get_entities()) {
			if (!enemy->is_alive()) {
				continue;
			}

			auto enemies = enemy->get_components<EnemyComponent>();

			if (enemies.empty()) {
				continue;
			}

			auto sprites = enemy->get_components<SpriteComponent>();
			auto health = enemy->get_components<HealthComponent>();

			if (sprites.empty() || health.empty()) {
				continue;
			}

			auto enemyBounds =
				sprites[0]->get_sprite().getGlobalBounds();

			if (bulletBounds.intersects(enemyBounds)) {
				health[0]->take_damage(bullets[0]->get_damage());

				entity->set_for_delete();

				if (health[0]->get_health() <= 0) {
					enemy->set_for_delete();
				}

				break;
			}
		}
	}
}

void LevelScene::checkEnemyBulletCollisions() {
	if (!_player || !_player->is_alive()) {
		return;
	}

	auto sprites = _player->get_components<SpriteComponent>();
	auto health = _player->get_components<HealthComponent>();

	if (sprites.empty() || health.empty()) {
		return;
	}

	auto playerBounds = sprites[0]->get_sprite().getGlobalBounds();

	for (auto& entity : get_entities()) {
		if (!entity->is_alive()) {
			continue;
		}

		auto bullets = entity->get_components<BulletComponent>();

		if (bullets.empty()) {
			continue;
		}

		// Ignore player bullets
		if (!bullets[0]->is_enemy_bullet()) {
			continue;
		}

		auto bulletBounds =
			bullets[0]->get_sprite().getGlobalBounds();

		if (bulletBounds.intersects(playerBounds)) {
			health[0]->take_damage(bullets[0]->get_damage());
			entity->set_for_delete();
		}
	}
}

void LevelScene::spawnWalls() {
	std::vector<std::vector<sf::Vector2i>> wall_groups = ls::get_groups(ls::WALL);

	for (const std::vector<sf::Vector2i>& walls : wall_groups) {
		_walls.push_back(make_entity());
		_walls.back()->add_component<PlatformComponent>(walls);
	}
}



void LevelScene::spawnEnemyBullet(sf::Vector2f position, sf::Vector2f direction) {

	auto bullet = make_entity();

	bullet->set_position(position);

	auto bullet_sprite =
		bullet->add_component<BulletComponent>(direction);

	bullet_sprite->set_enemy_bullet(true);
	bullet_sprite->set_damage(10);

	auto texture = std::make_shared<sf::Texture>();

	if (!texture->loadFromFile("assets/sprite_sheets/gun/laser.png")) {
		throw std::runtime_error("Failed to load enemy bullet texture");
	}

	texture->setSmooth(false);
	bullet_sprite->set_texture(texture);
}

void LevelScene::updateEnemyShooting() {
	auto entities = get_entities();

	for (auto& entity : entities) {
		if (!entity->is_alive()) {
			continue;
		}

		auto enemies = entity->get_components<EnemyComponent>();

		if (enemies.empty()) {
			continue;
		}

		if (enemies[0]->can_fire()) {
			spawnEnemyBullet(
				entity->get_position(),
				enemies[0]->fire()
			);
		}
	}
}

void LevelScene::checkPlayerDeath() {
	auto health = _player->get_components<HealthComponent>();

	if (health.empty()) {
		return;
	}

	if (health[0]->get_health() <= 0) {
		_gameOver = true;
		_mainMusic.stop();
	}
}

void LevelScene::checkAirDamage(const float& dt) {
	auto health = _player->get_components<HealthComponent>();

	if (health.empty()) {
		return;
	}

	float groundLevel = 648.f; 
	float playerY = _player->get_position().y;

	if (playerY < groundLevel - 2.f) {
		_airTime += dt;

		if (_airTime >= 5.f) {
			health[0]->take_damage(20);
			_airTime = 0.f;
		}
	}
	else {
		_airTime = 0.f;
	}

}

void GameOverScene::load() {
	if (!_font.loadFromFile("assets/fonts/Ithaca.ttf")) {
		throw std::runtime_error("Failed to load font");
	}

	_text.setFont(_font);
	if (_game_won) {
		_text.setString("GAME WON");
		_text.setFillColor(sf::Color::Green);
	}
	else {
		_text.setString("GAME LOST");
		_text.setFillColor(sf::Color::Red);
	}
	_text.setCharacterSize(64);
	_text.setFillColor(sf::Color::Red);

	auto bounds = _text.getLocalBounds();

	_text.setOrigin(
		bounds.left + bounds.width / 2.f,
		bounds.top + bounds.height / 2.f
	);

	_text.setPosition(
		param::game_width / 2.f,
		param::game_height / 2.f
	);
}

void LevelScene::spawnWave() {
	positionPickup(_healthPickup, { 18, 12 });
	positionPickup(_armourPickup, { 7, 15 });
	positionPickup(_ammoPickup, { 25, 15 });
	int enemyAmount = 5;
	float xpos = 1000.f;

	for (int i = 0; i < enemyAmount; ++i) {
		spawnEnemy(sf::Vector2f(xpos, 640.f));
		xpos -= 50.f;
	}
}

void LevelScene::checkWave() {
	for (auto& entity : get_entities()) {
		if (!entity->is_alive()) {
			continue;
		}

		auto enemies = entity->get_components<EnemyComponent>();

		if (!enemies.empty()) {
			return;
		}
	}

	if (_wave >= _maxWaves) {
		_won = true;
		_gameOver = true;
		_mainMusic.stop();
		return;
	}

	_wave++;

	spawnWave();
}

void LevelScene::positionPickup(
	sf::RectangleShape& pickup, sf::Vector2i tile) {

	_healthPickup.setSize(sf::Vector2f(20.f, 20.f));
	_healthPickup.setFillColor(sf::Color::Green);
	_armourPickup.setSize(sf::Vector2f(20.f, 20.f));
	_armourPickup.setFillColor(sf::Color::Blue);
	_healthPickup.setSize(sf::Vector2f(20.f, 20.f));
	_healthPickup.setFillColor(sf::Color::Green);
	_armourPickup.setSize(sf::Vector2f(20.f, 20.f));
	_armourPickup.setFillColor(sf::Color::Blue);
	_armourCollected = false;
	_ammoPickup.setSize(sf::Vector2f(20.f, 20.f));
	_ammoPickup.setFillColor(sf::Color(218, 165, 32));
	_ammoCollected = false;
	_healthCollected = false;

	sf::Vector2f pos = ls::get_tile_position(tile);

	// Centre the pickup horizontally
	pos.x += (param::tile_size - pickup.getSize().x) / 2.f;

	// Place the pickup on top of the tile
	pos.y -= pickup.getSize().y;

	pickup.setPosition(pos);
}

void GameOverScene::update(const float& dt) {
}

void GameOverScene::render() {
	Renderer::queue(&_text);
}

void GameOverScene::unload() {
	Scene::unload();
}

void GameOverScene::set_game_won(bool won) {
	_game_won = won;
}
void MenuScene::load() {
	if (!_menuFont.loadFromFile("assets/fonts/Ithaca.ttf")) {
		throw std::runtime_error("Failed to load HUD font");
	}

	_titleText.setFont(_menuFont);
	_titleText.setString("TRAPPED IN HELL");
	_titleText.setCharacterSize(60);
	_titleText.setFillColor(sf::Color::Red);
	_titleText.setPosition(330.f, 100.f);

	_playText.setFont(_menuFont);
	_playText.setString("PLAY");
	_playText.setCharacterSize(40);
	_playText.setPosition(580.f, 300.f);

	_quitText.setFont(_menuFont);
	_quitText.setString("QUIT");
	_quitText.setCharacterSize(40);
	_quitText.setPosition(580.f, 400.f);

	_controlsText.setFont(_menuFont);
	_controlsText.setString("A/D - Move | SPACE - Jump | LMB - Shoot");
	_controlsText.setCharacterSize(24);
	_controlsText.setPosition(380.f, 600.f);
}

void MenuScene::update(const float& dt) {

	if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {

		sf::Vector2i mousePos =
			sf::Mouse::getPosition(Renderer::get_window());

		sf::Vector2f mouse(
			static_cast<float>(mousePos.x),
			static_cast<float>(mousePos.y));

		if (_playText.getGlobalBounds().contains(mouse)) {
			GameSystem::set_active_scene(Scenes::level);
		}

		if (_quitText.getGlobalBounds().contains(mouse)) {
			Renderer::get_window().close();
		}
	}
}

void MenuScene::render() {
	Renderer::queue(&_titleText);
	Renderer::queue(&_playText);
	Renderer::queue(&_quitText);
	Renderer::queue(&_controlsText);
}

void MenuScene::unload() {

}