#pragma once
#include<graphics.h>
#include<functional>
#include"vector2.h"
#include"player_id.h"
#include"camera.h"
using namespace std;

class Bullet
{
public:
	Bullet() = default;
	~Bullet() = default;

	void set_pos(float x, float y)
	{
		pos_bullet.x = x;
		pos_bullet.y = y;
	}
	const Vector2& get_pos() const 
	{
		return pos_bullet;
	}
	void set_speed(float x, float y)
	{
		bullet_speed.x = x;
		bullet_speed.y = y;
	}
	const Vector2& get_speed() const
	{
		return bullet_speed;
	}
	void set_size(int x, int y)
	{
		size.x = x;
		size.y = y;
	}
	const Vector2& get_size() const
	{
		return size;
	}
	void set_damager(int damager)
	{
		this->damager = damager;
	}
	int get_damager()
	{
		return damager;
	}
	void set_is_run(bool flag)
	{
		is_run = flag;
	}
	bool get_is_run()
	{
		return is_run;
	}
	void set_can_delate(bool flag)
	{
		can_delate = flag;
	}
	bool get_can_delate()
	{
		return can_delate;
	}
	void set_callback(function<void()> callback) 
	{
		this->callback = callback;
	}
	void set_id(const Player_id& id)
	{
		this->id = id;
	}
	Player_id get_id()
	{
		return id;
	}
	virtual void on_collide()
	{
		if (callback)
			callback();
	}
	virtual bool check_collision(const Vector2& position,const Vector2& pos_size)
	{
		return pos_bullet.x + size.x / 2 >= position.x
			&& pos_bullet.x + size.x / 2 <= position.x + pos_size.x
			&& pos_bullet.y + size.x / 2 >= position.y
			&& pos_bullet.y + size.y / 2 <= position.y + pos_size.y;
	}
	virtual void on_update(int delta){}

	virtual void on_draw(const Camera& camera) {}
protected:
	bool check_if_scene()
	{
		return pos_bullet.x + size.x <= 0
			|| pos_bullet.x + size.x >= getwidth()
			|| pos_bullet.y + size.y <= 0
			|| pos_bullet.y + size.y >= getheight();
	}
protected:
	Vector2 pos_bullet;//子弹坐标
	Vector2 bullet_speed;//子弹速度
	Vector2 size;//子弹尺寸
	int damager = 10;//子弹伤害
	bool is_run = true;//是否有效
	bool can_delate = false;//是否移除
	function<void()> callback;
	Player_id id = Player_id::P2;
};