#include "pch.h"
#include "TitleIcon.h"
#include "ResourceManager.h"
#include "Texture.h"

TitleIcon::TitleIcon() : m_pTex(nullptr)
{
	m_pTex = GET_SINGLE(ResourceManager)->GetTexture(L"TitleIcon");
}

TitleIcon::~TitleIcon()
{
}

void TitleIcon::Update()
{
}

void TitleIcon::Render(HDC _hdc)
{
	Vec2 pos = GetPos();
	Vec2 size = GetSize();

	LONG width = m_pTex->GetWidth();
	LONG height = m_pTex->GetHeight();

	::TransparentBlt(_hdc
		, (int)(pos.x - size.x / 2)
		, (int)(pos.y - size.y / 2)
		, size.x
		, size.y
		, m_pTex->GetTextureDC()
		, 0, 0, width, height, RGB(255, 0, 255));

	ComponentRender(_hdc);
}

void TitleIcon::OnTweenEnded(int _id)
{
}
