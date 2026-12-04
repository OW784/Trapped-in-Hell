#pragma once
#include "game_system.hpp"
#include <SFML/Audio.hpp>
#include <SFML/Graphics/RectangleShape.hpp>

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
};

struct Scenes {
	static std::shared_ptr<Scene> menu;
	static std::shared_ptr<Scene> level;
};