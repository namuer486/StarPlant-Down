#pragma once
#include<graphics.h>
#include<vector>
#include"camera.h"
#include"util.h"

extern bool is_Test;//开启调试功能

class Platform
{
public:
	Platform() = default;
	~Platform() = default;

	struct PlatformShap
	{
		float y = 0;
		float left = 0, right = 0;
	};

	void on_draw(const Camera& camera) const {

		putimage_alpha(camera, pos_platform.x, pos_platform.y, img);
		if (is_Test) {
			setlinecolor(RGB(255, 0, 0));
			line(camera, (int)shap.left, (int)shap.y, (int)shap.right, (int)shap.y);
		}
	}

public:
	PlatformShap shap;
	IMAGE* img = nullptr;
	POINT pos_platform = { 0 };
};
