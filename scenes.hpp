#pragma once
#include "game_system.hpp"
#include <SFML/Audio.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include "level_system.hpp"
#include "game_parameters.hpp"
#include "renderer.hpp"
#include "spritecmp.hpp"
#include "weaponcmp.hpp"
#include "physicscmp.hpp"
#include "healthcmp.hpp"
#include "enemycomp.hpp"
#include <SFML/Audio.hpp>

class MenuScene : public Scene {
public:
	MenuScene() = default;
	void update(const float& dt) override;
	void render() override;
	void load() override;
	void unload() override;

private:
	sf::Font _menuFont;
	sf::Text _titleText;
	sf::Text _playText;
	sf::Text _quitText;
	sf::Text _controlsText;

};

class LevelScene : public Scene {
public:
	LevelScene() = default;
	void update(const float& dt) override;
	void render() override;
	void load() override;
	void unload() override;
	void spawnBullet();
	void SpawnPlayer();
	void spawnWalls();
	void spawnEnemyBullet(sf::Vector2f position, sf::Vector2f direction);
	void spawnEnemy(sf::Vector2f position);
	void checkBulletCollisions();
	void checkEnemyBulletCollisions();
	void updateEnemyShooting();
	void spawnWave();
	void checkWave();
private:
	void _load_level(const std::string& filepath);
	std::shared_ptr<Entity> _player;
	std::vector<std::shared_ptr<Entity>> _walls;
	sf::Texture _backgroundTexture;
	sf::Sprite _backgroundSprite;
	sf::SoundBuffer _shootBuffer;
	sf::Sound _shootSound;
	sf::Music _mainMusic;
	sf::Font _hudFont;
	sf::Text _ammoText;
	sf::RectangleShape _healthBar;
	sf::RectangleShape _healthBackground;
	sf::RectangleShape _armourBar;
	sf::RectangleShape _armourBackground;
	sf::RectangleShape _healthPickup;
	bool _healthCollected = false;
	sf::RectangleShape _armourPickup;
	bool _armourCollected = false;
	sf::RectangleShape _ammoPickup;
	bool _ammoCollected = false;
	std::shared_ptr<Entity> _enemy;
	float _enemyFireCooldown;
	bool _gameOver = false;
	void checkPlayerDeath();
	float _airTime = 0.f;
	void checkAirDamage(const float& dt);
	void positionPickup(sf::RectangleShape& pickup, sf::Vector2i tile);
	std::vector<std::shared_ptr<Entity>> _enemies;

	int _wave = 1;
	int _maxWaves = 4;
	bool _won = false;
};

class GameOverScene : public Scene {
public:
	void load() override;
	void update(const float& dt) override;
	void render() override;
	void unload() override;
	void set_game_won(bool won);

private:
	sf::Font _font;
	sf::Text _text;
	bool _game_won = false;
};

struct Scenes {
	static std::shared_ptr<Scene> menu;
	static std::shared_ptr<Scene> level;
};
