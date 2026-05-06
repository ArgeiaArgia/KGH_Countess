#pragma once
#define DECLARE_SINGLE(className)  \
private:							\
className() {}							\
public:								\
	static className* GetInst()			\
	{								\
		static className inst;			\
		return &inst;				\
	}								\

#define GET_SINGLE(className) className::GetInst() 

#define fDT GET_SINGLE(TimeManager)->GetDT()

#define GET_KEYUP(key) GET_SINGLE(InputManager)->IsUp(key)
#define GET_KEYDOWN(key) GET_SINGLE(InputManager)->IsDown(key)
#define GET_KEY(key) GET_SINGLE(InputManager)->IsPress(key)
#define GET_KEYWIDTH(mainkey, modkey) GET_SINGLE(InputManager)->IsPressWith(mainkey, modkey)
#define GET_MOUSEPOS  GET_SINGLE(InputManager)->GetMousePos()
#define GET_MOUSEDELTA  GET_SINGLE(InputManager)->GetMouseDelta()


// ===================== define.s ===========



#define SAFE_DELETE(ptr) if(ptr !=nullptr){	delete ptr;	 ptr = nullptr; }					

// GDI 헬퍼
#define RECT_RENDER(hdc, posx, posy, sizex, sizey) Rectangle(hdc, (int)(posx-sizex/2),(int)(posy-sizey/2),(int)(posx+sizex/2),(int)(posy+sizey/2))
#define ELLIPSE_RENDER(hdc, posx, posy, sizex, sizey) Ellipse(hdc, (int)(posx-sizex/2),(int)(posy-sizey/2),(int)(posx+sizex/2),(int)(posy+sizey/2))
#define RECT_MAKE(posx, posy, sizex, sizey) {posx-sizex/2,posy-sizey/2,posx+sizex/2,posy+sizey/2}

// 이름 재정의

#include <cstdint>
typedef int8_t  int8, byte;
typedef int8_t  int8;
typedef int16_t int16;
typedef int32_t int32;
typedef int64_t int64;