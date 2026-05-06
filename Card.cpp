#include "pch.h"
#include "Card.h"
#include "DefineValues.h"
#include "InputManager.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "CardManager.h"
#include "TweenManager.h"
#include "Texture.h"

Card::Card() : m_cardData{}, m_pTex(nullptr), m_selectedOffeset(CARD_SELECT_OFFSET)
, m_interactDuration(CARD_INTERACT_DURATION)
, m_isUsing(false), m_targetActive(true), m_arrived(false), m_isMoving(false)
, m_flipDuration(CARD_FLIP_DURATION)
, m_flipTweenID(-1), m_useTweenID(-1), m_removeTweenID(-1), m_flipEndTweenID(-1)
, m_holder(HolderType::END), m_idx(-1)
, m_inactiveScale(CARD_IN_ACTIVE_SCALE), m_normalScale(CARD_DEFAULT_SCALE), m_selectedScale(CARD_SELECT_SCALE), m_highlightScale(CARD_HIGHLIGHT_SCALE)
, m_isActive(false)
{
	m_pTex = GET_SINGLE(ResourceManager)->GetTexture(L"CardBack");
	m_pointerHandler = AddComponent<PointerHandler>();
	m_pointerHandler->SetScales(m_inactiveScale, m_normalScale, m_selectedScale, m_highlightScale);
}

Card::~Card()
{
}

#pragma region From Object

void Card::Update()
{
}

void Card::Render(HDC _hdc)
{
	if (!m_isActive)
		return;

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

#pragma endregion

void Card::OnTweenEnded(int _id)
{
	if (_id == m_flipTweenID)
	{
		SetCardSprite();
		m_flipTweenID = -1;
		float targetScale = m_targetActive ? m_normalScale : m_inactiveScale;
		m_flipEndTweenID = GET_SINGLE(TweenManager)->ScaleTween(this, Vec2(0.f, targetScale), Vec2(targetScale, targetScale), m_flipDuration / 2.f, EasingType::EASE_OUT_QUAD);
	}
	if (_id == m_flipEndTweenID)
	{
		m_arrived = true;
		m_flipEndTweenID = -1;
		GET_SINGLE(CardManager)->Loaded();
		m_isMoving = false;
		SetTweenActive(m_targetActive);
		Deselect(false);
	}
	if (_id == m_useTweenID)
	{
		m_useTweenID = -1;
		m_removeTweenID = GET_SINGLE(TweenManager)->ScaleTween(this, GetScale(), Vec2(0, 0), .25f, EasingType::EASE_IN_BACK);
		GET_SINGLE(CardManager)->UseNextSelectedCard();
	}
	if (_id == m_removeTweenID)
	{
		m_removeTweenID = -1;
		GET_SINGLE(SceneManager)->GetCurScene()->RequestDestroy(this);
	}
}

void Card::FromDeck(float _duration)
{
	m_isMoving = true;
	SetTweenActive(false, false);
	m_flipDuration = _duration;
	Vec2 scale = GetScale();
	float targetScale = m_targetActive ? m_normalScale : m_inactiveScale;
	if (!m_arrived)
	{
		Flip();
	}
	else
	{
		m_flipEndTweenID = GET_SINGLE(TweenManager)->ScaleTween(this, scale, Vec2(targetScale, targetScale), m_flipDuration / 2.f, EasingType::EASE_OUT_QUAD);
	}
}

void Card::Flip()
{
	auto scale = GetScale();
	auto targetScale = m_targetActive ? m_normalScale : m_inactiveScale;
	m_flipTweenID = GET_SINGLE(TweenManager)->ScaleTween(this, scale, Vec2(0.f, targetScale), m_flipDuration / 2.f, EasingType::EASE_IN_QUAD);
}

void Card::Remove()
{
	SetTweenActive(false, false);
	m_isUsing = true;
	m_useTweenID = GET_SINGLE(TweenManager)->ScaleTween(this, GetScale(), Vec2(1.5f, 1.5f), 0.5f, EasingType::EASE_PULSE);
	GET_SINGLE(TweenManager)->MoveTween(this, GetPos(), m_originalPos, 0.5f, EasingType::EASE_OUT_BACK);
}

void Card::SetPreview(bool _isPreview)
{
	if (_isPreview)
	{
		m_pointerHandler->SetScales(
			m_inactiveScale * PREVIEW_MULTIPLIER,
			m_normalScale * PREVIEW_MULTIPLIER,
			m_selectedScale * PREVIEW_MULTIPLIER,
			m_highlightScale * PREVIEW_MULTIPLIER
		);
	}
	else
	{
		m_pointerHandler->SetScales(
			m_inactiveScale,
			m_normalScale,
			m_selectedScale,
			m_highlightScale
		);
	}
}

void Card::SetCardSprite()
{
	wstring spriteName = L"";
	switch (m_cardData.Shape)
	{
	case CardShapeType::CLUB:
		spriteName += L"Club";
		break;
	case CardShapeType::DIAMOND:
		spriteName += L"Diamond";
		break;
	case CardShapeType::HEART:
		spriteName += L"Heart";
		break;
	case CardShapeType::SPADE:
		spriteName += L"Spade";
		break;
	}
	spriteName += std::to_wstring(m_cardData.Number);

	m_pTex = GET_SINGLE(ResourceManager)->GetTexture(spriteName);
}

void Card::OnSelect()
{
	GET_SINGLE(ResourceManager)->Play(L"CardSelect");
	GET_SINGLE(TweenManager)->MoveTween(this, m_originalPos, m_selectedPos, m_interactDuration, EasingType::EASE_OUT_BACK);
	GET_SINGLE(CardManager)->AddSelectedCard(m_holder, m_idx);
}

void Card::OnDeselect()
{
	GET_SINGLE(ResourceManager)->Play(L"CardSelect");

	GET_SINGLE(TweenManager)->MoveTween(this, m_selectedPos, m_originalPos, m_interactDuration, EasingType::EASE_OUT_BACK);
	GET_SINGLE(CardManager)->RemoveSelectedCard(this);
}
