#pragma once
#include"player.h"
#include"peashootbullet.h"
using namespace std;

extern Atlas atlas_peashooter_idle_left; // 婉逗射手朝向左的默认动画图集
extern Atlas atlas_peashooter_idle_right; // 婉逗射手朝向右的默认动画图集
extern Atlas atlas_peashooter_run_left; // 婉逗射手朝向左的跑步动画图集
extern Atlas atlas_peashooter_run_right; // 婉逗射手朝向右的跑步动画图集
extern Atlas atlas_peashooter_attack_ex_left; // 婉逗射手朝向左的攻击动画图集
extern Atlas atlas_peashooter_attack_ex_right; // 婉逗射手朝向右的攻击动画图集


class Peashooter:public Player
{
public:
	Peashooter() {
		animation_idel_left.set_atlas(&atlas_peashooter_idle_left);
		animation_idel_right.set_atlas(&atlas_peashooter_idle_right);
		animation_run_left.set_atlas(&atlas_peashooter_run_left);
		animation_run_right.set_atlas(&atlas_peashooter_run_right);
		peashooter_attack_ex_left.set_atlas(&atlas_peashooter_attack_ex_left);
		peashooter_attack_ex_right.set_atlas(&atlas_peashooter_attack_ex_right);

		animation_idel_left.set_interval(75);
		animation_idel_right.set_interval(75);
		animation_run_left.set_interval(75);
		animation_run_right.set_interval(75);
		peashooter_attack_ex_left.set_interval(75);
		peashooter_attack_ex_right.set_interval(75);
		
		size.x = 96;
		size.y = 96;

		attack_ex.set_wait(bullet_dur);
		attack_ex.set_one_shot(false);
		attack_ex.set_callback([&]() {
			is_attack_ex = false;
			attack_ex_bullet.reset();
			});
		attack_ex_bullet.set_wait(100);
		attack_ex_bullet.set_callback([&]() {
			bullet_put(attack_ex_speed);
			});
		attack_cd = 100;
	}
	~Peashooter() = default;

	void on_update(int delta) {
		Player::on_update(delta);
		if (is_attack_ex)
		{
			main_camera.shack(5, 100);
			attack_ex.on_update(delta);
			attack_ex_bullet.on_update(delta);
			if (is_facing_right)
			{
				current_animation = &peashooter_attack_ex_right;
				peashooter_attack_ex_right.on_update(delta);
			}
			else
			{
				current_animation = &peashooter_attack_ex_left;
				peashooter_attack_ex_left.on_update(delta);
			}

		}
	}
	
	void on_draw(const Camera& camera) {
		Player::on_draw(camera);
		if (is_attack_ex)
		{
			is_facing_right
				? peashooter_attack_ex_right.on_draw(camera, pos_player.x, pos_player.y)
				: peashooter_attack_ex_left.on_draw(camera, pos_player.x, pos_player.y);
		}
		
	}
	void on_input(const ExMessage& msg) {
		Player::on_input(msg);
	}
	void on_attack()
	{
		bullet_put(attack_speed);
		switch (rand()%2)
		{
		case 0:
			mciSendString(_T("play peashoot_1 from 0"), NULL, 0, NULL);
			break;
		case 1:
			mciSendString(_T("play peashoot_2 from 0"), NULL, 0, NULL);
			break;
		default:
			break;
		}
	}
	void on_attack_ex()
	{
		is_attack_ex = true;
		attack_ex.reset();
		
		is_facing_right ? peashooter_attack_ex_right.reset() : peashooter_attack_ex_left.reset();
		mciSendString(_T("play pea_shoot_ex from 0"), NULL, 0, NULL);
	}
private:
	void bullet_put(float speed)
	{
		Bullet* bullet = new Peashutbullet();
		Vector2 bul_position, bul_V;
		const Vector2& bul_size = bullet->get_size();
		bul_position.x = is_facing_right
			? pos_player.x + size.x - bul_size.x / 2
			: pos_player.x - bul_size.x / 2;
		bul_position.y = pos_player.y;
		bul_V.x = is_facing_right ? speed : -speed;
		bul_V.y = 0;
		bullet->set_pos(bul_position.x, bul_position.y);
		bullet->set_speed(bul_V.x, bul_V.y);
		bullet->set_id(id == Player_id::P1 ? Player_id::P2 : Player_id::P1);
		bullet->set_callback([&]() {
			mp = mp + 25;
			});
		bullet_list.push_back(bullet);
	}
private:
	const float attack_speed = .75f;
	const float attack_ex_speed = 1.25f;
	const int bullet_dur = 2000;

	Timer attack_ex;//特殊攻击的触发
	Timer attack_ex_bullet;//特殊攻击子弹的多次触发

	Animation peashooter_attack_ex_left;
	Animation peashooter_attack_ex_right;
};
