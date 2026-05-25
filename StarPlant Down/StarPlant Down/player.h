#pragma once
#include<graphics.h>
#include"camera.h"
#include"animation.h"
#include"player_id.h"
#include"platform.h"
#include"bullet.h"
#include"particle.h"

extern vector<Platform> platform_list;//地面平台
extern vector<Bullet*> bullet_list;//子弹
extern Camera main_camera;

extern Atlas atlas_run_effect; // 奔跑特效动画图集
extern Atlas atlas_jump_effect; // 跳跃特效动画图集
extern Atlas atlas_land_effect; // 落地特效动画图集

class Player
{
public:
	Player(){
		current_animation = &animation_idel_right;
		ti_attack.set_wait(attack_cd);
		ti_attack.set_one_shot(false);
		ti_attack.set_callback([&]() {
			is_attack = true;
			});

		ti_invul.set_wait(750);
		ti_invul.set_one_shot(false);
		ti_invul.set_callback([&]() {
			is_invul = false;
			is_showing = false;
			});
		ti_showing.set_wait(75);
		ti_showing.set_one_shot(false);
		ti_showing.set_callback([&]() {
			is_showing = !is_showing;
			});
		run_parti.set_wait(75);
		run_parti.set_callback([&]() {
			Vector2 pos_parti;
			IMAGE* frame = atlas_run_effect.get_image(0);
			pos_parti.x = pos_player.x + (size.x - frame->getwidth()) / 2;
			pos_parti.y = pos_player.y + size.y-frame->getheight();
			particle_list.emplace_back(pos_parti, &atlas_run_effect, 75);
			});

		dead_parti.set_wait(35);
		dead_parti.set_callback([&]() {
			Vector2 pos_parti;
			IMAGE* frame = atlas_run_effect.get_image(0);
			pos_parti.x = pos_player.x + (size.x - frame->getwidth()) / 2;
			pos_parti.y = pos_player.y + size.y - frame->getheight();
			particle_list.emplace_back(pos_parti, &atlas_run_effect, 150);
			});

		jump_parti.set_wait(10);
		jump_parti.set_pause(true);
		jump_parti.set_callback([&]() {
			Vector2 pos_parti;
			IMAGE* frame = atlas_run_effect.get_image(0);
			pos_parti.x = pos_player.x + (size.x - frame->getwidth()) / 2;
			pos_parti.y = pos_player.y + size.y - frame->getheight();
			particle_list.emplace_back(pos_parti, &atlas_jump_effect, 100);
			jump_parti.set_pause(true);
			});

		land_parti.set_wait(10);
		land_parti.set_pause(true);
		land_parti.set_callback([&]() {
			Vector2 pos_parti;
			IMAGE* frame = atlas_run_effect.get_image(0);
			pos_parti.x = pos_player.x + (size.x - frame->getwidth()) / 2;
			pos_parti.y = pos_player.y + size.y - frame->getheight();
			particle_list.emplace_back(pos_parti, &atlas_land_effect, 100);
			land_parti.set_pause(true);
			});
	}
	~Player() = default;

	virtual void on_update(int delta) 
	{
		int direction = is_turn_right - is_turn_left;
		if (direction != 0) 
		{
			if(!is_attack_ex)
				is_facing_right = (direction > 0);
			current_animation = is_facing_right ? &animation_run_right : &animation_run_left;
			float distance = (float)direction * run_speed * (float)delta;
			run(distance);
		}
		else
		{
			current_animation = is_facing_right ? &animation_idel_right : &animation_idel_left;
			run_parti.set_pause(true);
		}
		current_animation->on_update(delta);
		move_and_collide(delta);
		ti_attack.on_update(delta);
		ti_invul.on_update(delta);
		ti_showing.on_update(delta);
		run_parti.on_update(delta);
		jump_parti.on_update(delta);
		land_parti.on_update(delta);

		if (is_showing)
			sketch_image(current_animation->get_atlas(), &img);

		if (hp < 0)
			dead_parti.on_update(delta);

		particle_list.erase(remove_if(particle_list.begin(), particle_list.end(),
			[](Particle& particle) {
				/*if (particle.set_vail())
					delete& particle;*/
				/*printf("粒子是否有效%d\n", particle.get_vail());*/
				return !particle.get_vail();
			}), particle_list.end());
		for (Particle& particle : particle_list)
		{
			particle.on_update(delta);
		}

	}
	virtual void on_draw(const Camera& camera) 
	{
		if (is_Test)
		{
			line(pos_player.x, pos_player.y, pos_player.x + size.x, pos_player.y);
			line(pos_player.x, pos_player.y + size.y, pos_player.x + size.x, pos_player.y+size.y);
			line(pos_player.x, pos_player.y, pos_player.x, pos_player.y + size.y);
			line(pos_player.x + size.x, pos_player.y, pos_player.x + size.x, pos_player.y + size.y);
		}
		for (Particle& particle : particle_list)
		{
			particle.on_draw(camera);
		}
		if (current_animation == nullptr)
			printf("player draw erro");
		if (is_showing && hp >0 && is_invul)
			putimage_alpha(camera, (int)pos_player.x, (int)pos_player.y, &img);
		else
			current_animation->on_draw(camera, (int)pos_player.x, (int)pos_player.y);
	}
	virtual void on_input(const ExMessage& msg) 
	{
		switch (msg.message)
		{
		case WM_KEYDOWN:
			switch (id)
			{
			case Player_id::P1:
				switch (msg.vkcode)
				{
				case 0x41:
					is_turn_left = true;
					break;
				case 0x44:
					is_turn_right = true;
					break;
				case 0x57:
					jump_to();
					break;
				case 0x46:
					if (is_attack)
					{
						on_attack();
						is_attack = false;
						ti_attack.reset();
					}
					break;
				case 0x47:
					if (mp >= 100)
					{
						on_attack_ex();
						mp = 0;
					}
				default:
					break;
				}
				break;
			case Player_id::P2:
				switch (msg.vkcode)
				{
				case VK_LEFT:
					is_turn_left = true;
					break;
				case VK_RIGHT:
					is_turn_right = true;
					break;
				case VK_UP:
					jump_to();
					break;
				case VK_OEM_PERIOD:
					if (is_attack)
					{
						on_attack();
						is_attack = false;
						ti_attack.reset();
					}
					break;
				case VK_OEM_2:
					if (mp >= 100)
					{
						on_attack_ex();
						mp = 0;
					}
					break;
				default:
					break;
				}
				break;
			default:
				break;
			}
			break;
		case WM_KEYUP:
			switch (id)
			{
			case Player_id::P1:
				switch (msg.vkcode)
				{
				case 0x41:
					is_turn_left = false;
					break;
				case 0x44:
					is_turn_right = false;
					break;
				default:
					break;
				}
				break;
			case Player_id::P2:
				switch (msg.vkcode)
				{
				case VK_LEFT:
					is_turn_left = false;
					break;
				case VK_RIGHT:
					is_turn_right = false;
					break;
				default:
					break;
				}
				break;
			default:
				break;
			}
			break;
		default:
			break;
		}
	}
	virtual void on_attack() {};
	virtual void on_attack_ex() {};

	void set_id(const Player_id& id) 
	{
		this->id = id;
	}
	void set_pos(int x,int y) 
	{
		pos_player.x = (float)x;
		pos_player.y = (float)y;
	}
	void run(float distance) 
	{
		if (is_attack_ex)
			return;
		pos_player.x += distance;

		run_parti.set_pause(false);
	}
	void jump_to() 
	{
		if (velocity.y != 0|| is_attack_ex)
			return;

		velocity.y += jump_speed;
		jump_parti.set_pause(false);
		land_parti.set_pause(true);
	}
	Vector2 get_pos() const
	{
		return pos_player;
	}
	Vector2 get_size() const
	{
		return size;
	}
	int get_hp()
	{
		return hp;
	}
	int get_mp()
	{
		return mp;
	}
	void land()
	{
			jump_parti.set_pause(true);
			land_parti.set_pause(false);
	}
	void set_hp(int hp)
	{
		this->hp = hp;
	}
protected:
	void move_and_collide(int delta) 
	{
		const float last_velocity = velocity.y;
		velocity.y += grivate * delta;
		pos_player.y += velocity.y * delta;
		for (const Platform& platfrom : platform_list) 
		{
			const Platform::PlatformShap& shap = platfrom.shap;
			bool is_collide_x = (max(pos_player.x + size.x, shap.right) - min(pos_player.x, shap.left)) <=
				(shap.right - shap.left + size.x);
			bool is_collide_y = ((shap.y <= size.y + pos_player.y) && (shap.y >= pos_player.y));
			if (is_collide_x && is_collide_y) 
			{
				float current_pos_y = pos_player.y + size.y;
				float last_pos_y = current_pos_y - velocity.y * delta;
				if (last_pos_y <= shap.y) 
				{
					pos_player.y = shap.y-size.x;
					velocity.y = 0;
					if (last_velocity != 0 && velocity.y == 0)
					{
						land();
					}
					break;
				}
			}
		}
		if (!is_invul)
		{
			for (Bullet* bullet : bullet_list)
			{
				if (!bullet->get_is_run() || bullet->get_id() != id)
					continue;
				if (bullet->check_collision(pos_player, size))
				{
					bullet->on_collide();
					bullet->set_is_run(false);
					hp -= bullet->get_damager();
					is_invul = true;
					ti_invul.reset();
				}
			}
		}
	}
protected:
	int hp = 100;
	int mp = 0;
	Vector2 pos_player;//玩家位置
	Vector2 velocity;//玩家速度
	Vector2 size;//玩家碰撞箱
	const float jump_speed = -0.75f;//跳跃速度
	const float run_speed = 0.45f;//平行速度
	float grivate = 1.6e-3f;//重力加速度

	Animation animation_idel_left;//玩家默认左
	Animation animation_idel_right;//玩家默认右
	Animation animation_run_left;//玩家奔跑左
	Animation animation_run_right;//玩家奔跑右

	Animation* current_animation = nullptr;

	Player_id id = Player_id::P1;//玩家id

protected:
	bool is_attack_ex = false;//是否进行特殊攻击
	bool is_invul = false;//是否处于无敌
	bool is_showing = false;//是否显示剪影

	bool is_turn_left = false;
	bool is_turn_right = false;

	bool is_facing_right = false;

	bool is_attack = true;//是否进行攻击
	int attack_cd = 200;//冷却CD

protected:
	Timer ti_attack;
	Timer ti_invul;
	Timer ti_showing;
	Timer run_parti;//跑动粒子生成定时器
	Timer dead_parti;//死亡粒子生成定时器
	Timer jump_parti;//跳跃粒子生成定时器
	Timer land_parti;//落地粒子生成定时器

	IMAGE img;//暂时储存
	vector<Particle> particle_list;//粒子
};