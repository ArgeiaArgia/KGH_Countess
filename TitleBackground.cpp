#include "pch.h"
#include "TitleBackground.h"
#include "ResourceManager.h"
#include "Texture.h"

TitleBackground::TitleBackground() : m_pTex(nullptr)
{
	m_pTex = GET_SINGLE(ResourceManager)->GetTexture(L"Background");
}

TitleBackground::~TitleBackground()
{

}

void TitleBackground::Update()
{

}

void TitleBackground::Render(HDC _hdc)
{
	
	Vec2 pos = GetPos();
	Vec2 size = GetSize();

	::TransparentBlt(_hdc
		, (int)(0)//pos.y - size.y / 2
		, (int)(0)
		, size.x
		, size.y
		, m_pTex->GetTextureDC()
		, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, RGB(255, 0, 255));

	ComponentRender(_hdc);
}
