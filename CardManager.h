#pragma once

class CardHolder;
class CardDeck;
class Card;

class CardManager
{
	DECLARE_SINGLE(CardManager);

public:
	using CardIndexInfo = std::pair<HolderType, int>;
public:
	void Init();
	void Reset();
	void Release();
public:
	void ReloadAllHolders();
	void ReloadHolder(HolderType _targetHolder);
	void AddCardHolder(HolderType type, CardHolder* holder) { m_cardHolders.insert({ type, holder }); }
	void TurnChanged(TurnType _type);
	void ActiveHoldersForCurrentTurn();
	void ActiveHolders(std::vector<HolderType> _activeHolders);
	void UseSelectedCards();
public:
	void SetCardDeck(CardDeck* _newDeck);
	void AddCardsToRemainingHolders();
	void Loaded();
public:
	const std::vector<tCardData>& GetSelectedCards();
	void ClearSelectedCards() { m_selectedCards.clear(); }
	void AddSelectedCard(HolderType _type, int _idx);
	void RemoveSelectedCard(Card* _card);
	void SwapSelectedCard();
	void AddNumberToSelectedCards(int _num);
	bool AddNumberToCardInHolder(HolderType _type, int _idx, int _num);
public:
	void SetMinMaxSelectableCards(size_t _min, size_t _max)
	{
		m_minSelectableCards = _min;
		m_maxSelectableCards = _max;
	}
	void SetCallbackOnAllCardsLoaded(std::function<void()> _callback)
	{
		m_onAllCardsLoaded = _callback;
	}
	void SetCanUseAnyShape(bool _canUse);
	void SetPickFromSameHolder(bool _canPick) { m_canPickFromSameHolder = _canPick; }
	void SetMinMaxSelectableNumber(int _min, int _max);
	int GetHolderNumSum(HolderType _type);
	CardHolder* getHolder(HolderType _type) {
		auto it = m_cardHolders.find(_type);

		if (it != m_cardHolders.end()) {
			return it->second;
		}

		return nullptr;
	}
	bool Initialized() const { return m_initialized; }
public:
	void UseNextSelectedCard();
protected:
	void RefillCardHolders();

	// helpers
	void DrawCardOrMarkRemaining(HolderType _holderType, int _cardIdx);
	void ResetLoadingState();

	Card* GetCardsFromDeck(HolderType _holderType, int _idx);
protected:
	int m_turn1PEventID = -1;
	int m_turn2PEventID = -1;

	bool m_initialized = false;

	bool m_isMoving = false;
	int m_loading = 0;
	int m_loaded = 0;

	bool m_isSelecting = false;
	int m_selecting = 0;
	int m_selected = 0;

	bool m_canUseAnyShape = false;
	bool m_canPickFromSameHolder = true;
	CardShapeType m_currentType = CardShapeType::END;

	size_t m_maxSelectableCards = 0;
	size_t m_minSelectableCards = 0;

	CardDeck* m_cardDeck = nullptr;

	std::unordered_map<HolderType, CardHolder*> m_cardHolders;
	std::vector<CardIndexInfo> m_selectedCards;

	std::stack<CardIndexInfo> m_remainingHolders;

	std::vector<CardIndexInfo> m_refillHolders;

	// fuction pointers after cards loaded
	std::function<void()> m_onAllCardsLoaded;
};
