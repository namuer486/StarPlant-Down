#pragma once
#include"scene.h"

class Status
{
public:
	Status() = default;
	~Status() = default;

	void set_hp(int num)
	{
		hp = num;
	}
	void set_mp(int num)
	{
		mp = num;
	}
	void set_pos(float x,float y)
	{
		position.x = x;
		position.y = y;
	}
	void set_img(IMAGE* img)
	{
		head_img = img;
	}
	void on_draw()
	{
		putimage(position.x, position.y, head_img);

		setfillcolor(RGB(5, 5, 5));
		solidroundrect(position.x + 100, position.y + 10, position.x + 100 + width + 3 * 2, position.y + 36, 8, 8);
		solidroundrect(position.x + 100, position.y + 45, position.x + 100 + width + 3 * 2, position.y + 71, 8, 8);

		setfillcolor(RGB(67, 67, 67));
		solidroundrect(position.x + 100, position.y + 10, position.x + 100 + width + 3 , position.y + 33, 8, 8);
		solidroundrect(position.x + 100, position.y + 45, position.x + 100 + width + 3 , position.y + 68, 8, 8);

		float put_hp = width * (max(0, hp) / 100.0f);
		float put_mp = width * (min(mp, 100) / 100.0f);

		setfillcolor(RGB(191, 67, 61));
		solidroundrect(position.x + 100, position.y + 10, position.x + 100 + put_hp + 3 * 2, position.y + 36, 8, 8);
		setfillcolor(RGB(83, 131, 95));
		solidroundrect(position.x + 100, position.y + 45, position.x + 100 + put_mp + 3 * 2, position.y + 71, 8, 8);
	}
private:
	int hp = 100;
	int mp = 0;
	POINT position = { 0 };
	IMAGE* head_img = nullptr;

	const int width = 255;
};
