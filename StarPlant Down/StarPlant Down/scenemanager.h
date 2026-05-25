#pragma once
#include"scene.h"

extern Scene* menu_scene;
extern Scene* game_scene;
extern Scene* selector_scene;

class SceneManager
{
public:
	enum State
	{
		Menu,
		Game,
		Select
	};
public:
	SceneManager() = default;
	~SceneManager() = default;

	void set_surrun_scene(Scene* scene) {

		currunt_scene = scene;
		currunt_scene->on_enter();
	}
	void switch_to(State type) {

		currunt_scene->on_exit();
		switch (type)
		{
		case SceneManager::Menu:
			currunt_scene = menu_scene;
			break;
		case SceneManager::Game:
			currunt_scene = game_scene;
			break;
		case SceneManager::Select:
			currunt_scene = selector_scene;
			break;
		default:
			break;
		}
		currunt_scene->on_enter();
	}
	void on_update(int delta) {

		currunt_scene->on_update(delta);
	}
	void on_draw(const Camera& camera) {

		currunt_scene->on_draw(camera);
	}
	void on_input(ExMessage& msg) {

		currunt_scene->on_input(msg);
	}
private:
	Scene* currunt_scene = nullptr;
};

