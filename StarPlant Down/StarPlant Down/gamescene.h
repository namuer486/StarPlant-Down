#pragma once
#include<graphics.h>
#include<vector>
#include"util.h"
#include "scene.h"
#include"status.h"
#include"scenemanager.h"
#include"platform.h"
#include"sunflower.h"
#include"peashooter.h"
#include"peashootbullet.h"
using namespace std;

extern SceneManager scenemanager;
extern vector<Platform> platform_list;
extern vector<Bullet*> bullet_list;//子弹
extern Camera main_camera;
extern Player* player_1;
extern Player* player_2;
extern IMAGE* player_1_head;
extern IMAGE* player_2_head;

extern bool is_Test;//开启调试功能
extern IMAGE img_sky;    // 天空图片
extern IMAGE img_hills;    // 山脉图片
extern IMAGE img_platform_large; // 大型平台图片
extern IMAGE img_platform_small; // 小型平台图片
extern IMAGE img_1P_winner; // 1P 获胜文本图片
extern IMAGE img_2P_winner; // 2P 获胜文本图片
extern IMAGE img_winner_bar; // 获胜玩家背景文本图片

class GameScene:public Scene
{
public:
	GameScene() = default;
	~GameScene() = default;

	void on_enter() {
		player_1->set_pos(200, 50);
		player_2->set_pos(975, 50);

		pos_sky.x= (getwidth() - img_sky.getwidth()) / 2;
		pos_sky.y= (getheight() - img_sky.getheight()) / 2;
		pos_hills.x = (getwidth() - img_hills.getwidth()) / 2;
		pos_hills.y = (getheight() - img_hills.getheight()) / 2;

		platform_list.resize(4);

		Platform& large_platform = platform_list[0];
		large_platform.img = &img_platform_large;
		large_platform.pos_platform.x = 122;
		large_platform.pos_platform.y = 455;
		large_platform.shap.left = (float)large_platform.pos_platform.x + 30;
		large_platform.shap.right = (float)large_platform.pos_platform.x + img_platform_large.getwidth() - 30;
		large_platform.shap.y = (float)large_platform.pos_platform.y + 60;

		Platform& Small_platform_1 = platform_list[1];
		Small_platform_1.img = &img_platform_small;
		Small_platform_1.pos_platform.x = 173;
		Small_platform_1.pos_platform.y = 360;
		Small_platform_1.shap.left = (float)Small_platform_1.pos_platform.x + 40;
		Small_platform_1.shap.right = (float)Small_platform_1.pos_platform.x + img_platform_small.getwidth() - 40;
		Small_platform_1.shap.y = (float)Small_platform_1.pos_platform.y + (float)img_platform_small.getheight() / 2;

		Platform& Small_platform_2 = platform_list[2];
		Small_platform_2.img = &img_platform_small;
		Small_platform_2.pos_platform.x = 855;
		Small_platform_2.pos_platform.y = 360;
		Small_platform_2.shap.left = (float)Small_platform_2.pos_platform.x + 40;
		Small_platform_2.shap.right = (float)Small_platform_2.pos_platform.x + img_platform_small.getwidth() - 40;
		Small_platform_2.shap.y = (float)Small_platform_2.pos_platform.y + (float)img_platform_small.getheight() / 2;

		Platform& Small_platform_3 = platform_list[3];
		Small_platform_3.img = &img_platform_small;
		Small_platform_3.pos_platform.x = 515;
		Small_platform_3.pos_platform.y = 255;
		Small_platform_3.shap.left = (float)Small_platform_3.pos_platform.x + 40;
		Small_platform_3.shap.right = (float)Small_platform_3.pos_platform.x + img_platform_small.getwidth() - 40;
		Small_platform_3.shap.y = (float)Small_platform_3.pos_platform.y + (float)img_platform_small.getheight() / 2;
	}

	void on_update(int delta) {
		player_1->on_update(delta);
		player_2->on_update(delta);
		
		main_camera.on_update(delta);
		for (Bullet* bullet : bullet_list)
			bullet->on_update(delta);
		lang_player_1.set_hp(player_1->get_hp());
		lang_player_1.set_mp(player_1->get_mp());
		lang_player_2.set_hp(player_2->get_hp());
		lang_player_2.set_mp(player_2->get_mp());

		lang_player_1.set_img(player_1_head);
		lang_player_2.set_img(player_2_head);
		lang_player_1.set_pos(235, 625);
		lang_player_2.set_pos(675, 625);

		const Vector2& pos_player_1 = player_1->get_pos();
		const Vector2& pos_player_2 = player_2->get_pos();
		if (pos_player_1.y > getheight())
			player_1->set_hp(0);
		if (pos_player_2.y > getheight())
			player_2->set_hp(0);
		if (player_1->get_hp() == 0 || player_2->get_hp() == 0)
		{
			if (!is_gameover)
			{
				mciSendString(_T("stop bgm_game"), NULL, 0, NULL);
				mciSendString(_T("play ui_win"), NULL, 0, NULL);
			}
			is_gameover = true;
			//胜利结算效果(待补充)
			if (player_1->get_hp() == 0)
				MessageBox(GetHWnd(), _T("玩家1 游戏胜利"),NULL,MB_OK);
			if (player_2->get_hp() == 0)
				MessageBox(GetHWnd(), _T("玩家2 游戏胜利"), NULL, MB_OK);
			scenemanager.switch_to(SceneManager::State::Menu);
		}
	}

	void on_draw(const Camera& camera) {
		if (player_1 == nullptr)
			printf_s("player_1==null");

		putimage_alpha(camera, pos_sky.x, pos_sky.y, &img_sky);
		putimage_alpha(camera, pos_hills.x, pos_hills.y, &img_hills);
		for (const Platform& platform : platform_list)
			platform.on_draw(camera);

		if (is_Test) {
			settextcolor(RGB(255, 0, 0));
			outtextxy(15, 15, _T("按Q结束调试模式"));
		}

		player_1->on_draw(camera);
		player_2->on_draw(camera);

		for (Bullet* bullet : bullet_list)
		{
			if (bullet == NULL)
				printf("子弹为空");
			bullet->on_draw(camera);
		}
		for (Bullet* bullet : bullet_list)
		{
			bullet_list.erase(remove_if(bullet_list.begin(), bullet_list.end(),
				[](Bullet* bullet) {
					/*printf("销毁了");*/
					bool is_delete = bullet->get_can_delate();
					if (is_delete)
						delete bullet;
					return is_delete;
				}),bullet_list.end());
		}
		lang_player_1.on_draw();
		lang_player_2.on_draw();
	}

	void on_input(ExMessage& msg) {
		player_1->on_input(msg);
		player_2->on_input(msg);
		switch (msg.message)
		{
		case WM_KEYUP:
			if(msg.vkcode==0x51)
			is_Test = !is_Test;
			break;
		default:
			break;
		}

	}

	void on_exit() {

	}


private:
	POINT pos_sky = { 0 };
	POINT pos_hills = { 0 };
	Status lang_player_1;
	Status lang_player_2;
	bool is_gameover = false;

	Timer input_box;
	Timer output_box;
	bool is_box_input = false;

};

