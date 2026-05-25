#pragma once
#include"atlas.h"
#include"util.h"

class Particle
{
public:
	Particle() = default;
	Particle(Vector2& pos_particle, Atlas* atl_particle, int interval)
		:pos_particle(pos_particle), atl_particle(atl_particle), interval(interval){}
	~Particle() = default;

	void set_interval(int inter)
	{
		interval = inter;
	}
	bool get_vail()
	{
		return vail;
	}
	void set_pos(float x, float y)
	{
		pos_particle.x = x;
		pos_particle.y = y;
	}
	void set_atlas(Atlas* atl)
	{
		atl_particle = atl;
	}
	void on_update(int delta)
	{
		timer += delta;
		if(timer >= interval)
		{
			idx_frame++;
			if (idx_frame >= atl_particle->get_size()-1)
			{
				//timer = 0;//
				idx_frame = atl_particle->get_size() - 1;
				vail = false;
			}
		}
	}
	void on_draw(const Camera& camera)
	{
		putimage_alpha(camera, pos_particle.x, pos_particle.y, atl_particle->get_image(idx_frame));
	}
private:
	int timer = 0;//计时器
	int interval = 0;//帧间隔
	int idx_frame = 0;//帧索引
	bool vail = true;//是否有效
	Vector2 pos_particle;
	Atlas* atl_particle = nullptr;
};
