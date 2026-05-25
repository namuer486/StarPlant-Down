#pragma once
#include<graphics.h>
#include"camera.h"

class Scene
{
public:
	Scene() = default;
	~Scene() = default;

	virtual void on_enter() {};//开始
	virtual void on_update(int delta) {};//数据处理
	virtual void on_draw(const Camera& camera) {};//绘制图像
	virtual void on_input(ExMessage& msg) {};// 玩家输入
	virtual void on_exit() {};//退出

private:

};

