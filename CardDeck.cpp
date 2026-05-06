#include "pch.h"
#include "DefineValues.h"
#include "SceneManager.h"
#include "TweenManager.h"
#include "CardManager.h"
#include "ResourceManager.h"
#include "Texture.h"
#include "CardDeck.h"
#include "Card.h"

CardDeck::CardDeck() : m_hideTweenID(-1), m_showTweenID(-1), m_remainCardCount(0), m_isReloading(false)
, m_showPos {}, m_hidePos {}, m_cardDuration(0.25f) {
    srand((unsigned int)time(nullptr));
    m_pTex = GET_SINGLE(ResourceManager)->GetTexture(L"CardBack");
}

CardDeck::~CardDeck() {
    // ClearAllCard();
}

void CardDeck::Update() {
    for (auto* card : m_cardInDeck) {
        if (card != nullptr) {
            card->SetPos(GetPos());
            //card->Update();
        }
    }
}

void CardDeck::LateUpdate() {
    //for (auto* card : m_cardInDeck) {
    //    if (card != nullptr)
    //        card->LateUpdate();
    //}
}

void CardDeck::Render(HDC _hdc) {
    //for (auto* card : m_cardInDeck) {
    //    if (card != nullptr)
    //        card->Render(_hdc);
    //}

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
}

void CardDeck::OnTweenEnded(int _id) {
    if (_id == m_hideTweenID) {
        m_hideTweenID = -1;
        Shuffle();
        m_showTweenID = GET_SINGLE(TweenManager)->MoveTween(this, m_hidePos, m_showPos, m_cardDuration, EasingType::EASE_OUT_QUAD);
    }
    else if (_id == m_showTweenID) {
        m_showTweenID = -1;
        m_isReloading = false;
        for (size_t i = 0; i < m_remainCardCount; i++)
            GET_SINGLE(CardManager)->AddCardsToRemainingHolders();
    }
}

Card* CardDeck::PopCard() {
    if (m_cardInDeck.empty()) {
        cout << "No more cards in deck to pop!" << endl;
        if (!m_isReloading)
            ReloadCards();
        ++m_remainCardCount;
        return nullptr;
    }
    Card* card = m_cardInDeck.back();
    m_cardInDeck.pop_back();
    card->SetActive(true);
    return card;
}

void CardDeck::ReloadCards(bool _withTween) {
    if (!_withTween) {
        Shuffle();
        return;
    }
    m_showPos = GetPos();
    m_hidePos = { -GetPos().x, GetPos().y };
    m_hideTweenID = GET_SINGLE(TweenManager)->MoveTween(this, GetPos(), m_hidePos, m_cardDuration, EasingType::EASE_IN_QUAD);
    m_isReloading = true;
}

void CardDeck::addStartCards() {
    vector<tCardData> playerCards = makeSettingStartCard(2, 3);
    vector<tCardData> publicFieldCards = makeSettingStartCard(4, 5);

    for (int i = 0; i < 4; ++i)
        AddCardToStack(publicFieldCards[i]);

    for (int i = 0; i < 6; ++i)
        AddCardToStack(playerCards[i]);
}

void CardDeck::ClearAllCard() {
    for (auto* card : m_cardInDeck) {
        SAFE_DELETE(card);
    }
}

void CardDeck::Shuffle() {
    ClearAllCard();

    vector<tCardData> allCards;
    for (int shape = 0; shape < (int)CardShapeType::END; ++shape) {
        for (int number = 1; number <= MAX_CARD_NUMBER; ++number) {
            tCardData data;
            data.Shape = (CardShapeType)shape;
            data.Number = number;
            allCards.push_back(data);
        }
    }
    //srand((unsigned int)time(nullptr));
    for (size_t i = 0; i < 100; i++) {
        int idx1 = rand() % allCards.size();
        int idx2 = rand() % allCards.size();
        std::swap(allCards[idx1], allCards[idx2]);
    }
    for (const auto& data : allCards) {
        AddCardToStack(data);
    }
}

void CardDeck::AddCardToStack(tCardData data) {
    Card* card = new Card();
    GET_SINGLE(SceneManager)->GetCurScene()->RequestSpawn(card, Layer::CARD);
    card->SetCardData(data);
    card->SetSize({ CARD_WIDTH, CARD_HEIGHT });
    card->SetScale({ 1.f,1.f });
    card->SetPos({ GetPos().x, GetPos().y });
    card->SetTweenActive(false);
    card->SetActive(false);

    m_cardInDeck.push_back(card);
}

vector<tCardData> CardDeck::makeSettingStartCard(int _min, int _max) {
    vector<tCardData> cards;
    for (int i = 0; i < (int)CardShapeType::END; ++i)
        for (int n = _min; n <= _max; ++n)
            cards.push_back({ (CardShapeType)i, n });

    int cardVecSize = (int)cards.size();
    for (size_t i = 0; i < 50; i++) {
        int idx1 = rand() % cardVecSize;
        int idx2 = rand() % cardVecSize;
        std::swap(cards[idx1], cards[idx2]);
    }

    return cards;
}
