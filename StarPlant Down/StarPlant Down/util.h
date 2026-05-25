#pragma once
#include<graphics.h>
#include"camera.h"

inline void flip_image(IMAGE* scr, IMAGE* dst) {
	int w = scr->getwidth();
	int h = scr->getheight();
	Resize(dst, w, h);
	DWORD* scr_buffer = GetImageBuffer(scr);
	DWORD* dst_buffer = GetImageBuffer(dst);
	for (int y = 0;y < h;y++) {

		for (int x = 0;x < w;x++) {

			int idx_scr = w * y + x;
			int idx_dst = w * y + (w - x - 1);
			dst_buffer[idx_dst] = scr_buffer[idx_scr];
		}
	}
}

#pragma comment(lib,"MSIMG32.LIB")

inline void putimage_alpha( const Camera& camera,int x, int y, IMAGE* img) {

	int w = img->getwidth();
	int h = img->getheight();
	const Vector2& pos_camera = camera.get_position();
	AlphaBlend(GetImageHDC(NULL), (int)(x - pos_camera.x), (int)(y - pos_camera.y), w, h,
		GetImageHDC(img), 0, 0, w, h, { AC_SRC_OVER,0,255,AC_SRC_ALPHA });

}

inline void putimage_alpha(int des_x, int des_y,int width,int height,IMAGE* img,int det_x,int det_y ) {

	int w = width > 0 ? width : img->getwidth();
	int h = height > 0 ? height : img->getheight();
	AlphaBlend(GetImageHDC(GetWorkingImage()), des_x, des_y, w, h,
		GetImageHDC(img), det_x, det_y, w, h, { AC_SRC_OVER,0,255,AC_SRC_ALPHA });

}

inline void line(const Camera& camera, int x1, int y1, int x2, int y2) {
	const Vector2& pos_camera = camera.get_position();
	line((int)(x1 - pos_camera.x), (int)(y1 - pos_camera.y), (int)(x2 - pos_camera.x), (int)(y2 - pos_camera.y));
}

inline void sketch_image(IMAGE* src, IMAGE* dst)
{
	int x = src->getwidth();
	int h = src->getheight();
	Resize(dst, x, h);
	DWORD* src_buffer = GetImageBuffer(src);
	DWORD* dst_buffer = GetImageBuffer(dst);
	for (size_t i = 0;i < h;i++)
	{
		for (size_t j = 0; j < x; j++)
		{
			int idx = j + i * x;
			dst_buffer[idx] = BGR(RGB(255, 255, 255)) | (src_buffer[idx] & 0XFF000000);
		}
	}
}

