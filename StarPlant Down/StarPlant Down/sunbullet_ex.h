#pragma once
#include"bullet.h"
#include"animation.h"

extern Camera main_camera;
extern Atlas atlas_sun_ex; // 特殊日光动画图集
extern Atlas atlas_sun_ex_explode; // 特殊日光爆炸动画图集
class Sunbullet_ex:public Bullet
{
public:
	Sunbullet_ex()
	{
		size.x = 288, size.y = 288;
		damager = 40;

		sun_ex.set_atlas(&atlas_sun_ex);
		sun_ex.set_interval(50);
		
		sun_ex_explode.set_atlas(&atlas_sun_ex_explode);
		sun_ex_explode.set_interval(50);
		sun_ex_explode.set_is_ani_run(false);
		sun_ex_explode.set_callback([&]() {
			can_delate = true;
			});
		IMAGE* ani_sun_ex = sun_ex.get_atlas();
		IMAGE* ani_sun_ex_explode = sun_ex_explode.get_atlas();
		pos_sun_ex_explode.x = (ani_sun_ex_explode->getwidth() - ani_sun_ex->getwidth()) / 2.0f;
		pos_sun_ex_explode.y = (ani_sun_ex_explode->getheight() - ani_sun_ex->getheight()) / 2.0f;
	}
	~Sunbullet_ex() = default;

	void on_collide()
	{
		Bullet::on_collide();
		main_camera.shack(20, 350);
		mciSendString(_T("play sun_explode_ex from 0"), NULL, 0, NULL);
	}
	bool check_collision(const Vector2& position, const Vector2& pos_size)
	{
		return
			(this->pos_bullet.x < position.x + pos_size.x) &&
			(this->pos_bullet.x + this->size.x > position.x) &&
			(this->pos_bullet.y < position.y + pos_size.y) &&
			(this->pos_bullet.y + this->size.y > position.y);

		/*return ((max(position.x + pos_size.x, this->pos_bullet.x + this->size.x) - min(position.x + pos_size.x, this->pos_bullet.x + this->size.x)) <= (this->size.x + pos_size.x))
			&& ((max(position.y + pos_size.y, this->pos_bullet.y + this->size.y) - min(position.y + pos_size.y, this->pos_bullet.y + this->size.y)) <= (this->size.y + pos_size.y));*/
	}
	void on_update(int delta) override
	{
		if(is_run)
			pos_bullet.y += bullet_speed.y * delta;
		/*printf("%lf\n", pos_bullet.y);*/
		if (!is_run)
			sun_ex_explode.on_update(delta);
		else
			sun_ex.on_update(delta);
		if (check_if_scene())
			can_delate = true;
	}
	void on_draw(const Camera& camra) override
	{
		if (is_Test)
		{
			line(pos_bullet.x, pos_bullet.y, pos_bullet.x + size.x, pos_bullet.y);
			line(pos_bullet.x, pos_bullet.y + size.y, pos_bullet.x + size.x, pos_bullet.y + size.y);
			line(pos_bullet.x, pos_bullet.y, pos_bullet.x, pos_bullet.y + size.y);
			line(pos_bullet.x + size.x, pos_bullet.y, pos_bullet.x + size.x, pos_bullet.y + size.y);
		}
		//printf("已经绘制");
		if (!is_run)
			sun_ex_explode.on_draw(camra, pos_bullet.x- pos_sun_ex_explode.x, pos_bullet.y- pos_sun_ex_explode.y);
		else
			sun_ex.on_draw(camra, pos_bullet.x, pos_bullet.y);
	}
private:
	Vector2 pos_sun_ex_explode;
	Animation sun_ex;
	Animation sun_ex_explode;
};
