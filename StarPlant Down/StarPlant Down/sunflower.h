#pragma once
#include"player.h"
#include"sunbullet.h"
#include"sunbullet_ex.h"
using namespace std;

extern Atlas atlas_sunflower_idle_left; // 龙日葵朝向左的默认动画图集
extern Atlas atlas_sunflower_idle_right; // 龙日葵朝向右的默认动画图集
extern Atlas atlas_sunflower_run_left; // 龙日葵朝向左的跑步动画图集
extern Atlas atlas_sunflower_run_right; // 龙日葵朝向右的跑步动画图集
extern Atlas atlas_sunflower_attack_ex_left; // 龙日葵朝向左的攻击动画图集
extern Atlas atlas_sunflower_attack_ex_right; // 龙日葵朝向右的攻击动画图集
extern Atlas atlas_sun_text; // “日” 文本动画图集
extern Player* player_1;
extern Player* player_2;

class Sunflower:public Player
{
public:
	Sunflower() {
		animation_idel_left.set_atlas(&atlas_sunflower_idle_left);
		animation_idel_right.set_atlas(&atlas_sunflower_idle_right);
		animation_run_left.set_atlas(&atlas_sunflower_run_left);
		animation_run_right.set_atlas(&atlas_sunflower_run_right);
		sunflower_attack_ex_left.set_atlas(&atlas_sunflower_attack_ex_left);
		sunflower_attack_ex_right.set_atlas(&atlas_sunflower_attack_ex_right);
		sun_text.set_atlas(&atlas_sun_text);

		animation_idel_left.set_interval(75);
		animation_idel_right.set_interval(75);
		animation_run_left.set_interval(75);
		animation_run_right.set_interval(75);
		sunflower_attack_ex_left.set_interval(75);
		sunflower_attack_ex_right.set_interval(75);
		sun_text.set_interval(75);

		sunflower_attack_ex_left.set_is_ani_run(false);
		sunflower_attack_ex_right.set_is_ani_run(false);
		sun_text.set_is_ani_run(false);

		sunflower_attack_ex_left.set_callback([&]() {
			is_attack_ex = false;
			is_text = false;
			});
		sunflower_attack_ex_right.set_callback([&]() {
			is_attack_ex = false;
			is_text = false;
			});
		
		attack_cd = 200;

		size.x = 96;
		size.y = 96;
	}
	~Sunflower() = default;

	void on_update(int delta) {
		Player::on_update(delta);
		if (is_attack_ex)
		{
			if (is_facing_right)
			{
				current_animation = &sunflower_attack_ex_right;
				sunflower_attack_ex_right.on_update(delta);
			}
			else
			{
				current_animation = &sunflower_attack_ex_left;
				sunflower_attack_ex_left.on_update(delta);
			}
				
		}
			if (is_text)
				sun_text.on_update(delta);
		
	}
	void on_draw(const Camera& camera) {
		Player::on_draw(camera);
		if (is_attack_ex)
		{
			is_facing_right 
				? sunflower_attack_ex_right.on_draw(camera,pos_player.x, pos_player.y)
				: sunflower_attack_ex_left.on_draw(camera, pos_player.x, pos_player.y);
		}
		if (is_text)
		{
			Vector2 suntext_pos;
			IMAGE* frame = sun_text.get_atlas();
			suntext_pos.x = pos_player.x - (size.x - frame->getwidth()) / 2;
			suntext_pos.y = pos_player.y - frame->getheight();
			sun_text.on_draw(camera, suntext_pos.x, suntext_pos.y);
		}
	}
	void on_input(const ExMessage& msg) {
		Player::on_input(msg);
	}
	void on_attack()
	{
		Bullet* bullet = new Subbullet();
		bullet->set_pos(pos_player.x + (size.x / 4), pos_player.y);
		bullet->set_speed(is_facing_right ? small_sun.x : -small_sun.x, small_sun.y);
		bullet->set_id(id == Player_id::P1 ? Player_id::P2 : Player_id::P1);
		bullet->set_callback([&]() {
			mp += 25;
			});
		bullet_list.push_back(bullet);
	}
	void on_attack_ex()
	{
		is_attack_ex = true;
		is_text = true;
		sunflower_attack_ex_left.reset();
		sunflower_attack_ex_right.reset();
		sun_text.reset();
		Player* player = (id == Player_id::P1) ? player_2 : player_1;
		Bullet* bullet = new Sunbullet_ex();
		bullet->set_pos(player->get_pos().x + player->get_size().x / 2, -(bullet->get_size().y));
		//printf("%lf\n", player->get_pos().x + player->get_size().x / 2);//
		bullet->set_speed(0, big_sun);
		bullet->set_id(id == Player_id::P1 ? Player_id::P2 : Player_id::P1);
		bullet->set_callback([&]() {
			mp += 50;
			});
		bullet_list.push_back(bullet);
		mciSendString(_T("play sun_text from 0"), NULL, 0, NULL);
	}
private:
	Animation sunflower_attack_ex_left;
	Animation sunflower_attack_ex_right;
	Animation sun_text;

	bool is_text = false;
	Vector2 small_sun = { .35f,-.5f };
	const float big_sun = .25f;

};
