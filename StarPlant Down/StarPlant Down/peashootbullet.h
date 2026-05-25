#pragma once
#include"bullet.h"
#include"animation.h"

extern IMAGE img_pea;
extern Atlas atlas_pea_break;

class Peashutbullet:public Bullet
{
public:
	Peashutbullet()
	{
		size.x = 64, size.y = 64;
		damager = 10;
		bullet_break.set_atlas(&atlas_pea_break);
		bullet_break.set_interval(100);
		bullet_break.set_is_ani_run(false);
		bullet_break.set_callback([&]() {
			can_delate = true;
			});
	}
	~Peashutbullet() = default;

	void on_collide()
	{
		Bullet::on_collide();
		switch (rand() % 3)
		{
		case 0:
			mciSendString(_T("play pea_break_1 from 0"), NULL, 0, NULL);
			break;
		case 1:
			mciSendString(_T("play pea_break_2 from 0"), NULL, 0, NULL);
			break;
		case 2:
			mciSendString(_T("play pea_break_3 from 0"), NULL, 0, NULL);
			break;
		default:
			break;
		}
	}
	void on_update(int delta) override
	{
		if(is_run)
			pos_bullet.x += bullet_speed.x * delta;
		if (!is_run)
			bullet_break.on_update(delta);
		if (check_if_scene())
			can_delate = true;
	}
	void on_draw(const Camera& camera) override
	{
		if (is_Test)
		{
			line(pos_bullet.x, pos_bullet.y, pos_bullet.x + size.x, pos_bullet.y);
			line(pos_bullet.x, pos_bullet.y + size.y, pos_bullet.x + size.x, pos_bullet.y + size.y);
			line(pos_bullet.x, pos_bullet.y, pos_bullet.x, pos_bullet.y + size.y);
			line(pos_bullet.x + size.x, pos_bullet.y, pos_bullet.x + size.x, pos_bullet.y + size.y);
		}
		if (is_run)
			putimage_alpha(camera, pos_bullet.x, pos_bullet.y, &img_pea);
		else
			bullet_break.on_draw(camera, pos_bullet.x, pos_bullet.y);
	}
private:
	Animation bullet_break;
};

