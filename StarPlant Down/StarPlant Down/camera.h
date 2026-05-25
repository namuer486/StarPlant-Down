#pragma once
#include"vector2.h"
#include"timer.h"

class Camera
{
public:
	Camera() {
		shack_timer.set_one_shot(true);
		shack_timer.set_callback(
			[&]() {
				is_shack = false;
				reset();
			}
		);
	}
	~Camera() = default;

	const Vector2& get_position() const {
		return position;
	}

	void reset() {
		position.x = 0;
		position.y = 0;
	}

	void on_update(int delta) {
		shack_timer.on_update(delta);
		if (is_shack) {
			position.x = (-50 + rand() % 100) / 50.0f * shack_strength;
			position.y = (-50 + rand() % 100) / 50.0f * shack_strength;
			printf("%lf %lf\n", position.x, position.y);
		}
	}

	void shack(float strength,float shacke_time) {
		is_shack = true;
		shack_strength = strength;

		shack_timer.set_wait((int)shacke_time);
		shack_timer.reset();
	}

private:
	Vector2 position;
	Timer shack_timer;
	bool is_shack = false;//ÊÇ·ñ¶¶¶¯
	float shack_strength = 0;
};
