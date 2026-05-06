#pragma once
#include "Object.h"
class Card;
struct tCardData;
class CardHolder :
	public Object
{
public:
	CardHolder();
	virtual ~CardHolder() override;
public:
	void Update() override;
	void LateUpdate() override;
	void Render(HDC _hdc) override;
public:
	void AddCard(Card* _card, int _cardIdx);
	void RemoveCard(int _idx);
	Card* RemoveCardFromHolder(int _idx)
	{
		if (_idx < 0 || _idx >= static_cast<int>(m_cards.size()))
			return nullptr;
		Card* removedCard = m_cards[_idx];
		m_cards[_idx] = nullptr;
		return removedCard;
	}
	bool AddCardNumber(int _idx, int _newNumber);
	void ClearCards();
	int SelectAllCards();
public:
	int GetCardIndex(Card* _card) {
		for (size_t i = 0; i < m_cards.size(); ++i)
		{
			if (m_cards[i] == _card)
				return static_cast<int>(i);
		}
		return -1;
	}

	void SetTargetActive(bool _active) { m_targetActive = _active; }
	bool GetTargetActive() const { return m_targetActive; }

	void SetInactiveUnselectedCards();

	void SetTargetShape(CardShapeType _shape);
	void SetMinMaxCardNumber(int _min, int _max);

	void SetToTargetActive() { SetActiveAllCards(m_targetActive, true, true); }
	void SetActiveAllCardsWithoutTween(bool _active) { SetActiveAllCards(_active, false, false); }

	void SetHolderType(HolderType _type) { m_holderType = _type; }
	HolderType GetHolderType() const { return m_holderType; }

	int GetCardCount() const { return static_cast<int>(m_cards.size()); }
	vector<Card*>& GetCards() { return m_cards; }

	int GetMaxCardCount() const { return m_maxCardCount; }
	void SetMaxCardCount(int _maxCount) { m_maxCardCount = _maxCount; }

	int GetSum();

	const tCardData GetCardDataAt(int _idx);
protected:
	void SetActiveAllCards(bool _active, bool _withTween, bool _deselect);
protected:
	HolderType m_holderType;
	std::vector<Card*> m_cards;
protected:
	bool m_targetActive;
	float m_cardTransitionDuration;
	float m_targetPosY;

	int m_maxCardCount;
};