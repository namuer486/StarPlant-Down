#pragma once
#include"scenemanager.h"
#include "scene.h"
using namespace std;

extern SceneManager scenemanager;
extern IMAGE img_menu_background;

class MenuScene:public Scene 
{
public:
	MenuScene()=default;
	~MenuScene()=default;
	
	void on_enter() {
		mciSendString(_T("play bgm_menu repeat from 0"), NULL, 0, NULL);
	}

	void on_update(int delta) {

	}

	void on_draw(const Camera& camera) {
		putimage(0, 0, &img_menu_background);
	}

	void on_input(ExMessage& msg) {
		if (msg.message == WM_KEYUP) {
			mciSendString(_T("play ui_switch from 0"), NULL, 0, NULL);
			scenemanager.switch_to(SceneManager::State::Select);
		}
	}

	void on_exit() {
		mciSendString(_T("stop bgm_menu"), NULL, 0, NULL);
	}

private:

};
