#include "pch.h"
#include "PointerHandler.h"
#include "InputManager.h"
#include "TweenManager.h"
#include "Object.h"
#include "ISelectable.h"
#include "ResourceManager.h"

PointerHandler::PointerHandler() : m_isSelected(false), m_isHovered(false), m_isActive(true)
, m_disableScale(.75f), m_normalScale(1.f), m_selectedScale(1.125f), m_hoverScale(1.25f), m_interactDuration(.25f)
, m_owner(nullptr), m_iSelectable(nullptr)
{
}

PointerHandler::~PointerHandler()
{
}

void PointerHandler::Init()
{
	m_owner = GetOwner();
	m_iSelectable = dynamic_cast<ISelectable*>(m_owner);
	m_doesSelect = (m_iSelectable != nullptr);
}

void PointerHandler::LateUpdate()
{
	if(!m_isActive)
		return;

	if (IsMouseOnCard())
	{
		if (!m_isSelected && !m_isHovered)
		{
			GET_SINGLE(ResourceManager)->Play(L"OnMouse");
			m_isHovered = true;
 			ToTargetScale(m_hoverScale);
		}
		if (m_doesSelect)
		{
			if (GET_KEYDOWN(KEY_TYPE::LBUTTON))
			{

				m_isSelected = !m_isSelected;
				float targetScale = (m_isSelected ? m_selectedScale : m_hoverScale);
				ToTargetScale(targetScale);

				if (m_isSelected)
					m_iSelectable->OnSelect();
				else
					m_iSelectable->OnDeselect();
			}
		}
	}
	else if (!m_isSelected && m_isHovered && m_isActive)
	{
		m_isHovered = false;
		ToTargetScale(m_normalScale);
	}
}

void PointerHandler::Render(HDC _hdc)
{
}

void PointerHandler::ToTargetScale(float targetScale)
{
	Vec2 targetScaleVec = Vec2(targetScale, targetScale);
	if( m_owner->GetScale().x == targetScaleVec.x &&
		m_owner->GetScale().y == targetScaleVec.y)
		return;
	GET_SINGLE(TweenManager)->ScaleTween(m_owner, m_owner->GetScale(), targetScaleVec, m_interactDuration, EasingType::EASE_OUT_BACK);
}

void PointerHandler::Deselect(bool _withTween )
{
	if (m_isSelected && m_doesSelect)
	{
		m_isSelected = false;
		if (_withTween)
			ToTargetScale(m_normalScale);
		m_iSelectable->OnDeselect();
	}
}

bool PointerHandler::IsMouseOnCard() const
{
	if (!m_isActive) return false;

	POINT mousePos = GET_MOUSEPOS;

	Vec2 pos = m_owner->GetPos();
	Vec2 size = m_owner->GetSize();

	RECT cardRect = { pos.x - size.x / 2.f, pos.y - size.y / 2.f,
					   pos.x + size.x / 2.f, pos.y + size.y / 2.f };

	return (mousePos.x >= cardRect.left && mousePos.x <= cardRect.right &&
		mousePos.y >= cardRect.top && mousePos.y <= cardRect.bottom);
}