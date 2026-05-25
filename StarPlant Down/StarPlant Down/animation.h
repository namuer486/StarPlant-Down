#pragma once
#include<graphics.h>
#include<functional>
#include"atlas.h"
#include"util.h"

class Animation
{
public:
	Animation() = default;
	~Animation() = default;

	void reset() {
		timer = 0;
		idx_frame = 0;
	}
	void set_atlas(Atlas* new_atlas) {
		reset();
		atlas = new_atlas;
	}
	void set_is_ani_run(bool is_run) {
		is_ani_run = is_run;
	}
	void set_interval(int ms) {
		interval = ms;
	}
	int get_idx_frame() {
		return idx_frame;
	}
	IMAGE* get_atlas() {
		return atlas->get_image(idx_frame);
	}
	bool check_finished() {
		if (is_ani_run)
			return false;
		return (idx_frame == atlas->get_size() - 1);
	}
	void set_callback(function<void()> callback) {
		this->callback = callback;
	}
	void on_update(int delta) {
		timer += delta;
		if (timer >= interval) {
			idx_frame++;
			if (idx_frame >= atlas->get_size() - 1) {
				if (is_ani_run)
					idx_frame = 0;
				else
					idx_frame = atlas->get_size() - 1;
				
				if (!is_ani_run && callback)
					callback();
			}
			timer = 0;
		}
	}
	void on_draw(const Camera& camera,int x, int y) {
		putimage_alpha(camera,x, y, atlas->get_image(idx_frame));
	}
private:
	int timer = 0;//计时器
	int interval = 0;//帧间隔
	int idx_frame = 0;//帧索引
	bool is_ani_run = true;
	Atlas* atlas = nullptr;
	function<void()> callback;
};
