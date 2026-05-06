#pragma once
#include "Object.h"
struct tCardData;
class Card;
class Texture;
class CardDeck :
	public Object
{
public:
	CardDeck();
	virtual ~CardDeck() override;
public:
	// Object을(를) 통해 상속됨
	void Update() override;
	void LateUpdate() override;
	void Render(HDC _hdc) override;
	void OnTweenEnded(int _id) override;
public:
	Card* PopCard();
	void ReloadCards(bool _withTween = true);
	// 초기 값 추가.
	void addStartCards();
protected:
	void ClearAllCard();
	void Shuffle();
	void AddCardToStack(tCardData data);
	vector<tCardData> makeSettingStartCard(int _min, int _max);
protected:
	std::vector<Card*> m_cardInDeck;
	Texture* m_pTex;

	int m_remainCardCount;

	Vec2 m_showPos;
	Vec2 m_hidePos;

	bool m_isReloading;

	int m_hideTweenID;
	int m_showTweenID;
protected:
	float m_cardDuration;
};