#pragma once
#include "Component.h"
class ISelectable;
class PointerHandler :
	public Component
{
public:
	PointerHandler();
	virtual ~PointerHandler();
public:
	void Init() override;

	void LateUpdate() override;

	void Render(HDC _hdc) override;
public:
	void SetScales(float disableScale, float normalScale, float selectedScale, float hoverScale)
	{
		m_disableScale = disableScale;
		m_normalScale = normalScale;
		m_selectedScale = selectedScale;
		m_hoverScale = hoverScale;
	}
	void ToTargetScale(float targetScale);
	void SetActive(bool _isActive, bool _withTween)
	{
		m_isActive = _isActive;
		if (_withTween)
		{
			float targetScale = (m_isActive ? m_normalScale : m_disableScale);
			ToTargetScale(targetScale);
		}
	}
	void SetDoesSelect(bool _doesSelect)
	{
		m_doesSelect = _doesSelect;
	}
	void Deselect(bool _withTween = true); 
public:
	bool IsSelected() const { return m_isSelected; }
	bool IsMouseOnCard() const;
protected:
	Object* m_owner;
	ISelectable* m_iSelectable;
protected:
	bool m_doesSelect;
	bool m_isSelected;
	bool m_isHovered;
	bool m_isActive;

	float m_disableScale;
	float m_normalScale;
	float m_selectedScale;
	float m_hoverScale;

	const float m_interactDuration;
};