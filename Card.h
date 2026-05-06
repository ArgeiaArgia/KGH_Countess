#pragma once
#include "Object.h"
#include "ISelectable.h"
#include "PointerHandler.h"

class Texture;
class Card : public Object, public ISelectable
{
public:
	Card();
	virtual ~Card() override;
public:
	void Update() override;
	void Render(HDC _hdc) override;
	virtual void OnTweenEnded(int _id) override;

	void OnSelect() override;
	void OnDeselect() override;
public:
	void FromDeck(float _duration);
	void Flip();
	void Remove();
#pragma region Getter / Setter

public:
	const tCardData GetCardData() const { return m_cardData; }
	void SetCardData(const tCardData& _data) { m_cardData = tCardData(_data); }

	HolderType GetHolder() { return m_holder; }
	void SetHolder(HolderType _holder) { m_holder = _holder; }

	int GetIdx() const { return m_idx; }
	void SetIdx(int _idx) { m_idx = _idx; }

	bool GetTargetActive() const { return m_targetActive; }
	void SetTargetActive(bool _active) { m_targetActive = _active; }

	bool IsUsing() const { return m_isUsing; }
	bool IsMoving() const { return m_isMoving; }

	void SetOriginalPos(const Vec2& _pos)
	{
		m_originalPos = _pos;
		m_selectedPos = { _pos.x, _pos.y - m_selectedOffeset };
	}

	void SetActive(bool _isActive) { m_isActive = _isActive; }
	void SetTweenActive(bool _isActive, bool _withTween = true) { m_pointerHandler->SetActive(_isActive, _withTween); }

	void Deselect(bool _withTween = true) { m_pointerHandler->Deselect(_withTween); }
	bool IsSelected() const { return m_pointerHandler->IsSelected(); }

	void SetPreview(bool _isPreview);
#pragma endregion
protected:
	void SetCardSprite();
protected:
	PointerHandler* m_pointerHandler;
protected:
	tCardData m_cardData;
	HolderType m_holder;
	int m_idx;
	Texture* m_pTex;
	bool m_arrived;
	bool m_isUsing;
	bool m_isMoving;
protected:
	float m_interactDuration;
	const float m_selectedOffeset;
	Vec2 m_originalPos;
	Vec2 m_selectedPos;
	bool m_targetActive;
	bool m_isActive;
protected:
	float m_inactiveScale;
	float m_normalScale;
	float m_selectedScale;
	float m_highlightScale;
#pragma region Tween

protected:
	float m_flipDuration;
	int m_flipTweenID;
	int m_flipEndTweenID;
	int m_useTweenID;
	int m_removeTweenID;

#pragma endregion
};