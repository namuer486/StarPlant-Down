#pragma once
#include"scenemanager.h"
#include"animation.h"
#include"sunflower.h"
#include"peashooter.h"
#include"player_id.h"
#include"util.h"

extern SceneManager scenemanager;
extern Player* player_1;
extern Player* player_2;

extern IMAGE img_VS;//VS艺术图片
extern IMAGE img_1P;//1P文本文件
extern IMAGE img_2P;//2P文本文件
extern IMAGE img_1P_desc;//1P键位
extern IMAGE img_2P_desc;//2P键位
extern IMAGE img_gravestone_left;//朝向左的墓碑
extern IMAGE img_gravestone_right;//朝向右的墓碑
extern IMAGE img_selector_tip;//选角界面提示信息文本图片
extern IMAGE img_selector_background;    // 选用界面背景图
extern IMAGE img_1P_selector_btn_idle_left;    // 1P 向左选择按钮默认状态图片
extern IMAGE img_1P_selector_btn_idle_right;    // 1P 向右选择按钮默认状态图片
extern IMAGE img_1P_selector_btn_down_left;    // 1P 向左选择按钮按下状态图片
extern IMAGE img_1P_selector_btn_down_right;    // 1P 向右选择按钮按下状态图片
extern IMAGE img_2P_selector_btn_idle_left;    // 2P 向左选择按钮默认状态图片
extern IMAGE img_2P_selector_btn_idle_right;    // 2P 向右选择按钮默认状态图片
extern IMAGE img_2P_selector_btn_down_left;    // 2P 向左选择按钮按下状态图片
extern IMAGE img_2P_selector_btn_down_right;    // 2P 向右选择按钮按下状态图片
extern IMAGE img_peashooter_selector_background_left;    // 选角界面朝向左的豌豆射手背景图片
extern IMAGE img_peashooter_selector_background_right;    // 选角界面朝向右的豌豆射手背景图片
extern IMAGE img_sunflower_selector_background_left;    // 选角界面朝向左的龙目葵背景图片
extern IMAGE img_sunflower_selector_background_right;    // 选角界面朝向右的龙目葵背景图片
extern Atlas atlas_peashooter_idle_right; // 婉逗射手朝向右的默认动画图集
extern Atlas atlas_sunflower_idle_right; // 龙日葵朝向右的默认动画图集

extern IMAGE img_peashooter_selector_background_right;    // 选角界面朝向右的豌豆射手背景图片
extern IMAGE img_sunflower_selector_background_right;    // 选角界面朝向右的龙目葵背景图片

extern IMAGE img_avatar_peashooter; // 婉逗射手头像图片
extern IMAGE img_avatar_sunflower; // 龙日葵头像图片

class Selector:public Scene
{
public:
	Selector() = default;
	~Selector() = default;

	enum PlayerTYpe
	{
		peashooter=0,
		sunflower,
		invilid
	};

	void on_enter() {

		animation_peashooter.set_atlas(&atlas_peashooter_idle_right);
		animation_sunflower.set_atlas(&atlas_sunflower_idle_right);
		animation_peashooter.set_interval(100);
		animation_sunflower.set_interval(100);

		static const int OFFSET_X = 50;

		pos_img_VS.x = (getwidth() - img_VS.getwidth()) / 2;
		pos_img_VS.y = (getheight() - img_VS.getheight()) / 2;
		pos_img_tip.x = (getwidth() - img_selector_tip.getwidth()) / 2;
		pos_img_tip.y = getheight() - 125;
		pos_img_1P.x = (getwidth() / 2 - img_1P.getwidth()) / 2 - OFFSET_X;
		pos_img_1P.y = 35;
		pos_img_2P.x = getwidth() / 2 + (getwidth() / 2 - img_2P.getwidth()) / 2 + OFFSET_X;
		pos_img_2P.y = pos_img_1P.y;
		pos_img_1P_desc.x = (getwidth() / 2 - img_1P_desc.getwidth()) / 2 - OFFSET_X;
		pos_img_1P_desc.y = getheight() - 150;
		pos_img_2P_desc.x = getwidth() / 2 + (getwidth() / 2 - img_2P_desc.getwidth()) / 2 + OFFSET_X;
		pos_img_2P_desc.y = pos_img_1P_desc.y;
		pos_img_1P_gravestone.x = (getwidth() / 2 - img_gravestone_right.getwidth()) / 2 - OFFSET_X;
		pos_img_1P_gravestone.y = pos_img_1P.y + img_1P.getheight() + 35;
		pos_img_2P_gravestone.x = getwidth() / 2 + (getwidth() / 2 - img_gravestone_left.getwidth()) / 2 + OFFSET_X;
		pos_img_2P_gravestone.y = pos_img_1P_gravestone.y;

		pos_animation_1P.x = (getwidth() / 2 - atlas_peashooter_idle_right.get_image(0)->getwidth()) / 2 - OFFSET_X;
		pos_animation_1P.y = pos_img_1P_gravestone.y + 80;
		pos_animation_2P.x = getwidth() / 2 + (getwidth() / 2 - atlas_peashooter_idle_right.get_image(0)->getwidth()) / 2 + OFFSET_X;
		pos_animation_2P.y = pos_animation_1P.y;
		pos_img_1P_name.x = pos_img_1P_gravestone.x + (img_gravestone_right.getwidth() - textwidth(player_name_1)) / 2;
		pos_img_1P_name.y = pos_animation_1P.y + 155;
		pos_img_2P_name.x = pos_img_2P_gravestone.x + (img_gravestone_left.getwidth() - textwidth(player_name_1)) / 2;
		pos_img_2P_name.y = pos_img_1P_name.y;

		pos_1P_selector_btn_left.x = pos_img_1P_gravestone.x - img_1P_selector_btn_idle_left.getwidth();
		pos_1P_selector_btn_left.y = pos_img_1P_gravestone.y + (img_gravestone_right.getheight() - img_1P_selector_btn_idle_left.getheight()) / 2;
		pos_1P_selector_btn_right.x = pos_img_1P_gravestone.x + img_gravestone_right.getwidth();
		pos_1P_selector_btn_right.y = pos_1P_selector_btn_left.y;
		pos_2P_selector_btn_left.x = pos_img_2P_gravestone.x - img_2P_selector_btn_idle_left.getwidth();
		pos_2P_selector_btn_left.y = pos_1P_selector_btn_left.y;
		pos_2P_selector_btn_right.x = pos_img_2P_gravestone.x + img_gravestone_left.getwidth();
		pos_2P_selector_btn_right.y = pos_1P_selector_btn_left.y;

	}

	void on_update(int delta) {
		animation_peashooter.on_update(delta);
		animation_sunflower.on_update(delta);
		img_selector_background_x = img_selector_background_x + 5;
		if (img_selector_background_x >= img_peashooter_selector_background_left.getwidth())
			img_selector_background_x = 0;

	}

	void on_draw(const Camera& camera) {
		//背景动图绘制
		IMAGE* img_selector_background_1P = nullptr;
		IMAGE* img_selector_background_2P = nullptr;

		switch (playertype_1)
		{
		case Selector::peashooter:
			img_selector_background_1P = &img_peashooter_selector_background_right;
			break;
		case Selector::sunflower:
			img_selector_background_1P = &img_sunflower_selector_background_right;
			break;
		default:
			img_selector_background_1P = &img_peashooter_selector_background_right;
			break;
		}

		switch (playertype_2)
		{
		case Selector::peashooter:
			img_selector_background_2P = &img_peashooter_selector_background_left;
			break;
		case Selector::sunflower:
			img_selector_background_2P = &img_sunflower_selector_background_left;
			break;
		default:
			img_selector_background_2P = &img_sunflower_selector_background_left;
			break;
		}

		putimage(0, 0, &img_selector_background);

		putimage_alpha(0, 0, img_selector_background_x, img_selector_background_1P->getheight(),
			img_selector_background_1P, img_selector_background_1P->getwidth() - img_selector_background_x, 0);
		putimage_alpha(img_selector_background_x, 0, img_selector_background_1P->getwidth()- img_selector_background_x,
			img_selector_background_1P->getheight(), img_selector_background_1P,0, 0);
		putimage_alpha(img_selector_background.getwidth()- img_selector_background_2P->getwidth(), 0, img_selector_background_2P->getwidth()-img_selector_background_x, img_selector_background_2P->getheight(),
			img_selector_background_2P, img_selector_background_x, 0);
		putimage_alpha(img_selector_background.getwidth()-img_selector_background_x, 0, img_selector_background_x,
			img_selector_background_2P->getheight(), img_selector_background_2P, 0, 0);

		putimage_alpha(camera,pos_img_VS.x, pos_img_VS.y, &img_VS);
		putimage_alpha(camera,pos_img_1P.x, pos_img_1P.y, &img_1P);
		putimage_alpha(camera,pos_img_2P.x, pos_img_2P.y, &img_2P);
		putimage_alpha(camera,pos_img_1P_gravestone.x, pos_img_1P_gravestone.y, &img_gravestone_right);
		putimage_alpha(camera,pos_img_2P_gravestone.x, pos_img_2P_gravestone.y, &img_gravestone_left);
		

		switch (playertype_1)
		{
		case Selector::peashooter:
			animation_peashooter.on_draw(camera, pos_animation_1P.x, pos_animation_1P.y);
			outtextxy_pha(pos_img_1P_name.x, pos_img_1P_name.y, player_name_1);
			break;
		case Selector::sunflower:
			animation_sunflower.on_draw(camera, pos_animation_1P.x, pos_animation_1P.y);
			outtextxy_pha(pos_img_1P_name.x, pos_img_1P_name.y, player_name_2);
			break;
		case Selector::invilid:
			break;
		default:
			break;
		}

		switch (playertype_2)
		{
		case Selector::peashooter:
			animation_peashooter.on_draw(camera, pos_animation_2P.x, pos_animation_2P.y);
			outtextxy_pha(pos_img_2P_name.x, pos_img_2P_name.y, player_name_1);
			break;
		case Selector::sunflower:
			animation_sunflower.on_draw(camera, pos_animation_2P.x, pos_animation_2P.y);
			outtextxy_pha(pos_img_2P_name.x, pos_img_2P_name.y, player_name_2);
			break;
		case Selector::invilid:
			break;
		default:
			break;
		}

		putimage_alpha(camera, pos_1P_selector_btn_left.x, pos_1P_selector_btn_left.y, is_1P_down_left? &img_1P_selector_btn_down_left: &img_1P_selector_btn_idle_left);
		putimage_alpha(camera, pos_1P_selector_btn_right.x, pos_1P_selector_btn_right.y, is_1P_down_right ? &img_1P_selector_btn_down_right : &img_1P_selector_btn_idle_right);
		putimage_alpha(camera, pos_2P_selector_btn_left.x, pos_2P_selector_btn_left.y, is_2P_down_left ? &img_2P_selector_btn_down_left : &img_2P_selector_btn_idle_left);
		putimage_alpha(camera, pos_2P_selector_btn_right.x, pos_2P_selector_btn_right.y, is_2P_down_right ? &img_2P_selector_btn_down_right : &img_2P_selector_btn_idle_right);

		putimage_alpha(camera,pos_img_1P_desc.x, pos_img_1P_desc.y, &img_1P_desc);
		putimage_alpha(camera,pos_img_2P_desc.x, pos_img_2P_desc.y, &img_2P_desc);

		putimage_alpha(camera,pos_img_tip.x, pos_img_tip.y, &img_selector_tip);
	}

	void on_input(ExMessage& msg) {

		switch (msg.message)
		{
		case WM_KEYDOWN:
			switch (msg.vkcode)
			{
			case 0x41://'A'
				is_1P_down_left = true;
				break;
			case 0x44://'D'
				is_1P_down_right = true;
				break;
			case VK_LEFT:
				is_2P_down_left = true;
				break;
			case VK_RIGHT:
				is_2P_down_right = true;
				break;
			default:
				break;
			}
			break;
		case WM_KEYUP:
			switch (msg.vkcode)
			{
			case 0x41://'A'
				is_1P_down_left = false;
				playertype_1 = (PlayerTYpe)(((int)PlayerTYpe::invilid + (int)playertype_1 - 1) % (int)PlayerTYpe::invilid);
				mciSendString(_T("play ui_switch from 0"), NULL, 0, NULL);
				break;
			case 0x44://'D'
				is_1P_down_right = false;
				playertype_1 = (PlayerTYpe)(((int)PlayerTYpe::invilid + (int)playertype_1 - 1) % (int)PlayerTYpe::invilid);
				mciSendString(_T("play ui_switch from 0"), NULL, 0, NULL);
				break;
			case VK_LEFT:
				is_2P_down_left = false;
				playertype_2 = (PlayerTYpe)(((int)PlayerTYpe::invilid + (int)playertype_2 - 1) % (int)PlayerTYpe::invilid);
				mciSendString(_T("play ui_switch from 0"), NULL, 0, NULL);
				break;
			case VK_RIGHT:
				is_2P_down_right = false;
				playertype_2 = (PlayerTYpe)(((int)PlayerTYpe::invilid + (int)playertype_2 - 1) % (int)PlayerTYpe::invilid);
				mciSendString(_T("play ui_switch from 0"), NULL, 0, NULL);
				break;
			case VK_RETURN:
				scenemanager.switch_to(SceneManager::State::Game);
				mciSendString(_T("play bgm_game repeat from 0"), NULL, 0, NULL);
				break;
			default:
				break;
			}
			break;
		default:
			break;
		}
	}

	void on_exit() {
		switch (playertype_1)
		{
		case Selector::peashooter:
			player_1 = new Peashooter();
			player_1_head = &img_avatar_peashooter;
			break;
		case Selector::sunflower:
			player_1 = new Sunflower();
			player_1_head = &img_avatar_sunflower;
			break;
		default:
			break;
		}
		player_1->set_id(Player_id::P1);
		switch (playertype_2)
		{
		case Selector::peashooter:
			player_2 = new Peashooter();
			player_2_head = &img_avatar_peashooter;
			break;
		case Selector::sunflower:
			player_2 = new Sunflower();
			player_2_head = &img_avatar_sunflower;
			break;
		default:
			break;
		}
		player_2->set_id(Player_id::P2);
	}
private:
	POINT pos_img_VS = {0};//VS艺术图片
	POINT pos_img_tip = { 0 };//提示信息文本
	POINT pos_img_1P = { 0 };//1P文本文件
	POINT pos_img_2P = { 0 };//2P文本文件
	POINT pos_img_1P_desc = { 0 };//1P键位
	POINT pos_img_2P_desc = { 0 };//2P键位
	POINT pos_img_1P_name = { 0 };//1P玩家姓名
	POINT pos_img_2P_name = { 0 };//2P玩家姓名
	POINT pos_animation_1P = { 0 };//1P动画位置
	POINT pos_animation_2P = { 0 };//2P动画位置
	POINT pos_img_2P_gravestone = { 0 };//朝向左的墓碑
	POINT pos_img_1P_gravestone = { 0 };//朝向右的墓碑
	POINT pos_1P_selector_btn_left = { 0 };    // 1P 向左选择按钮默认状态图片
	POINT pos_1P_selector_btn_right = { 0 };    // 1P 向右选择按钮默认状态图片
	POINT pos_img_1P_selector_btn_down_left = { 0 };    // 1P 向左选择按钮按下状态图片
	POINT pos_img_1P_selector_btn_down_right = { 0 };    // 1P 向右选择按钮按下状态图片
	POINT pos_2P_selector_btn_left = { 0 };    // 2P 向左选择按钮默认状态图片
	POINT pos_2P_selector_btn_right = { 0 };    // 2P 向右选择按钮默认状态图片
	POINT pos_img_2P_selector_btn_down_left = { 0 };    // 2P 向左选择按钮按下状态图片
	POINT pos_img_2P_selector_btn_down_right = { 0 };    // 2P 向右选择按钮按下状态图片

private:
	Animation  animation_peashooter;//婉逗动画
	Animation  animation_sunflower;//龙日葵动画
	PlayerTYpe playertype_1 = PlayerTYpe::peashooter;
	PlayerTYpe playertype_2 = PlayerTYpe::sunflower;
	LPCTSTR player_name_1 = _T("婉逗射手");
	LPCTSTR player_name_2 = _T("龙日葵");
	int img_selector_background_x = 0;
	bool is_1P_down_left = false;
	bool is_1P_down_right = false;
	bool is_2P_down_left = false;
	bool is_2P_down_right = false;

	private:
		void outtextxy_pha(int x,int y, LPCTSTR str) {
			settextcolor(RGB(45, 45, 45));
			outtextxy(x + 3, y + 3, str);
			settextcolor(RGB(255, 255, 255));
			outtextxy(x, y, str);
		}
};
