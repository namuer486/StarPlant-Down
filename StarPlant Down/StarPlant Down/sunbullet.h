#pragma once
#include"bullet.h"
#include"animation.h"

extern Atlas atlas_sun; // 日光动画图集
extern Atlas atlas_sun_explode; // 日光爆炸动画图集
extern Camera main_camera;

class Subbullet:public Bullet
{
public:
	Subbullet()
	{
		size.x = 64, size.y = 64;
		damager = 20;

		sun.set_atlas(&atlas_sun);
		sun.set_interval(50);
		sun.set_is_ani_run(true);

		bullet_break.set_atlas(&atlas_sun_explode);
		bullet_break.set_interval(50);
		bullet_break.set_is_ani_run(false);
		bullet_break.set_callback([&]() {
			can_delate = true;
			});
		IMAGE* ani_sun = sun.get_atlas();
		IMAGE* ani_break = bullet_break.get_atlas();
		pos_bullet_break.x = (ani_break->getwidth() - ani_sun->getwidth()) / 2.0f;
		pos_bullet_break.y = (ani_break->getheight() - ani_sun->getheight()) / 2.0f;
	}
	~Subbullet() = default;

	void on_collide()
	{
		Bullet::on_collide();
		main_camera.shack(5, 200);
		mciSendString(_T("play sun_explode from 0"), NULL, 0, NULL);
	}
	void on_update(int delta)
	{
		if (is_run)
		{
			bullet_speed.y += gravity * delta;
			pos_bullet += bullet_speed * delta;
		}
		if (!is_run)
			bullet_break.on_update(delta);
		else
			sun.on_update(delta);

		if (check_if_scene())
			can_delate = true;
	}
	void on_draw(const Camera& camera)
	{
		if (is_Test)
		{
			line(pos_bullet.x, pos_bullet.y, pos_bullet.x + size.x, pos_bullet.y);
			line(pos_bullet.x, pos_bullet.y + size.y, pos_bullet.x + size.x, pos_bullet.y + size.y);
			line(pos_bullet.x, pos_bullet.y, pos_bullet.x, pos_bullet.y + size.y);
			line(pos_bullet.x + size.x, pos_bullet.y, pos_bullet.x + size.x, pos_bullet.y + size.y);
		}
		if (is_run)
			sun.on_draw(camera, pos_bullet.x, pos_bullet.y);
		else
			bullet_break.on_draw(camera, pos_bullet.x-pos_bullet_break.x, pos_bullet.y-pos_bullet_break.y);
	}
private:
	const float gravity = 1e-3f;
	Animation sun;
	Animation bullet_break;
	Vector2 pos_bullet_break;
};
