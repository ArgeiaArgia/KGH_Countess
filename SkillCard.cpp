#include "pch.h"
#include "SkillCard.h"
#include "Texture.h"
#include "SkillChooseScene.h"
#include "ResourceManager.h"
#include "TweenManager.h"

SkillCard::SkillCard()
	: m_pTex(nullptr), m_skillType(SkillType::END), m_scene(nullptr)
	, m_hideTweenID(-1), m_showTweenID(-1)
{
}

SkillCard::~SkillCard()
{
}

void SkillCard::OnTweenEnded(int _id)
{
	if (_id == m_hideTweenID)
	{
		if (m_showAgain)
			m_showTweenID = GET_SINGLE(TweenManager)->ScaleTween(this, GetScale(), Vec2(1.f, 1.f), 0.3f, EasingType::EASE_OUT_BACK);
		else
			m_scene->NextPlayerTurn();
	}
	if (_id == m_showTweenID)
	{
		m_scene->NextPlayerTurn();
	}
}

void SkillCard::Update()
{
}

void SkillCard::Render(HDC _hdc)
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
void SkillCard::InitializeSkill(SkillType _type)
{
	m_skillType = _type;
	switch (m_skillType)
	{
	case SkillType::SWAP_WITH_OPPONENT:
		m_pTex = GET_SINGLE(ResourceManager)->GetTexture(L"SkillCard2");
		break;
	case SkillType::TARGET_REROLL_ALL:
		m_pTex = GET_SINGLE(ResourceManager)->GetTexture(L"SkillCard1");
		break;
	}
}
