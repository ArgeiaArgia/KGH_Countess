#include "pch.h"
#include "DevScene.h"
#include "Object.h"
#include "InputManager.h"
#include "SceneManager.h"
#include "GameManager.h"
#include "CardHolder.h"
#include "CardDeck.h"
#include "DefineValues.h"
#include "CardManager.h"
#include "PlayerController.h"
#include "UIHeaders.h"
#include "TurnManager.h"
#include "FadeObject.h"
#include "SkillManager.h"

void DevScene::Init() {
    
    FadeObject* fade = Spawn<FadeObject>(Layer::FADE, { 0, WINDOW_HEIGHT / 2 }, { 10, WINDOW_HEIGHT });

    fade->startFade(false, { [&]() {
            GET_SINGLE(CardManager)->ReloadAllHolders();
            GET_SINGLE(GameManager)->Progress();
        } });

    SpawnCardHolders();

    // set main ui canvas
    m_mainCanvas = createMainCanvas();
    GET_SINGLE(PlayerController)->setMainCanvas(m_mainCanvas);

    DeathNumberUI* deathNumberUI;
    if (m_mainCanvas->getUI<DeathNumberUI>(UI_DEATH_NUMBER, deathNumberUI)) {
        deathNumberUI->setPublicField(GET_SINGLE(CardManager)->getHolder(HolderType::TARGET));
    }

    // set background
    m_backgroundCanvas = Spawn<Canvas>(Layer::BACKGROUND, { 0,0 }, { 0,0 });
    ImageUI* background = m_backgroundCanvas->CreateUI<ImageUI>("GameMainBackground", { WINDOW_WIDTH / 2 , WINDOW_HEIGHT / 2 }, { WINDOW_WIDTH , WINDOW_HEIGHT });
    background->setImage(TEXT("GameBackground"));

    // set card
    float cardDeckPosX = WINDOW_WIDTH / 2 - CARD_WIDTH * 2 - TARGET_SPACING_X * 5 / 2 - DECK_DIST;
    float cardDeckPosY = CARD_HEIGHT * PREVIEW_MULTIPLIER + PLAYER_SPACING * 2 + TARGET_SPACING_Y + CARD_HEIGHT / 2.f;
    CardDeck* deck = Spawn<CardDeck>(Layer::CARD, { cardDeckPosX, cardDeckPosY }, { CARD_WIDTH - DECK_SPACING, CARD_HEIGHT - DECK_SPACING });
    GET_SINGLE(CardManager)->SetCardDeck(deck);

    GET_SINGLE(PlayerController)->startGame();
}

void DevScene::SpawnCardHolders() {
    std::unordered_map<HolderType, CardHolder*> holders;
    for (size_t i = 0; i < (int)HolderType::END; i++) {
        HolderType type = (HolderType)i;
        int spacingX = type == HolderType::TARGET ? TARGET_SPACING_X : PLAYER_SPACING;
        int spacingY = type == HolderType::TARGET ? TARGET_SPACING_Y : PLAYER_SPACING;
        int cardCnt = (type == HolderType::P1) || (type == HolderType::P2) ? 3 : 4;
        int cardWidth = CARD_WIDTH * (type == HolderType::PREVIEW ? PREVIEW_MULTIPLIER : 1);
        int cardHeight = CARD_HEIGHT * (type == HolderType::PREVIEW ? PREVIEW_HOLDER_MULTIPLIER : 1);

        int width = cardCnt * cardWidth + (cardCnt + 1) * spacingX;
        int height = cardHeight + spacingY * 2;

        int posX = WINDOW_WIDTH / 2;
        if (type == HolderType::P1)
            posX = width / 2;
        else if (type == HolderType::P2)
            posX = WINDOW_WIDTH - width / 2;

        int posY = WINDOW_HEIGHT - height / 2;
        if (type == HolderType::TARGET)
            posY = CARD_WIDTH * PREVIEW_HOLDER_MULTIPLIER + PLAYER_SPACING * 2 + spacingY + height / 2.f;
        else if (type == HolderType::PREVIEW)
            posY = height / 2;

        CardHolder* holder = Spawn<CardHolder>(Layer::CARD_HOLDER, { (float)posX, (float)posY }, { (float)width, (float)height });
        GET_SINGLE(CardManager)->AddCardHolder(type, holder);
        holder->SetHolderType(type);
        holder->SetMaxCardCount(cardCnt);

        holders.insert({ type, holder });
    }

    GET_SINGLE(PlayerController)->Init(holders[HolderType::TARGET], holders[HolderType::P1], holders[HolderType::P2]);
}

void DevScene::Update() {
    Scene::Update();

    if (!m_initialized) {
        m_initialized = GET_SINGLE(CardManager)->Initialized();
        if (!m_initialized) return;
    }

    if (GET_KEYDOWN(KEY_TYPE::SPACE)) {
        GET_SINGLE(GameManager)->Progress();
    }

    if (GET_KEYDOWN(KEY_TYPE::LSHIFT) || GET_KEYDOWN(KEY_TYPE::RSHIFT)) {
        GET_SINGLE(GameManager)->UseHiddenSkill();
    }

    if (GET_KEYDOWN(KEY_TYPE::ESC)) {
        GET_SINGLE(GameManager)->SetCurrentAction(ActionType::TURN);
    }

#if _DEBUG
    if (GET_KEYWIDTH(KEY_TYPE::S, KEY_TYPE::NUM_1)) { GET_SINGLE(GameManager)->SetSkill(SkillType::INCREASE_NUMBER); }
    if (GET_KEYWIDTH(KEY_TYPE::S, KEY_TYPE::NUM_2)) { GET_SINGLE(GameManager)->SetSkill(SkillType::DECREASE_NUMBER); }
    if (GET_KEYWIDTH(KEY_TYPE::S, KEY_TYPE::NUM_3)) { GET_SINGLE(GameManager)->SetSkill(SkillType::OPPONENT_DECREASE_NUMBER); }
    if (GET_KEYWIDTH(KEY_TYPE::S, KEY_TYPE::NUM_4)) { GET_SINGLE(GameManager)->SetSkill(SkillType::USE_CARD); }
    if (GET_KEYWIDTH(KEY_TYPE::S, KEY_TYPE::NUM_5)) { GET_SINGLE(GameManager)->SetSkill(SkillType::SWAP_WITH_TARGET); }
    if (GET_KEYWIDTH(KEY_TYPE::S, KEY_TYPE::NUM_6)) { GET_SINGLE(GameManager)->SetSkill(SkillType::SWAP_WITH_OPPONENT); }
    if (GET_KEYWIDTH(KEY_TYPE::S, KEY_TYPE::NUM_7)) { GET_SINGLE(GameManager)->SetSkill(SkillType::TARGET_REROLL_ALL); }

    if (GET_KEY(KEY_TYPE::T)
        && GET_KEY(KEY_TYPE::U)
        && GET_KEY(KEY_TYPE::I))
        GET_SINGLE(SceneManager)->LoadScene(L"TestUIScene");
#endif
}

void DevScene::Render(HDC _hdc) {
    Scene::Render(_hdc);
}

Canvas* DevScene::createMainCanvas() {
    Canvas* mainCanvas = Spawn<Canvas>(Layer::UI, { 0,0 }, { 0,0 });

    /*
    fieldCards = std::vector<ImageUI*>(4);
    nextFieldCards = std::vector<ImageUI*>(4);
    player1Cards = std::vector<ImageUI*>(3);
    player2Cards = std::vector<ImageUI*>(3);
    skills = std::vector<SkillBtn*>(3);

    //ImageUI* fieldBackground;
    //ImageUI* playerBackground;
    //ImageUI* fieldUI; // 공용 카드 있는 곳
    //ImageUI* field_card1;
    //ImageUI* field_card2;
    //ImageUI* field_card3;
    //ImageUI* field_card4;
    //ImageUI* deckUI; // 덱 있을 곳
    //int ySpacing, yInterval;


    //// 필드 배경 UI
    //fieldBackground = mainCanvas->CreateUI<ImageUI>("fieldBackground", { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 - 160 }, { WINDOW_WIDTH, WINDOW_HEIGHT / 2 + 50 }, 0);
    //fieldBackground->setImage(L"Background");

    //playerBackground = mainCanvas->CreateUI<ImageUI>("playerBackground", { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 - 160 }, { WINDOW_WIDTH, WINDOW_HEIGHT / 2 + 700 }, 0);
    //playerBackground->setImage(L"PlayerBG");

    //// 필드 카드 배경 UI
    //fieldUI = mainCanvas->CreateUI<ImageUI>("fieldUI", { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 - 110 }, { 650, 200 }, 1);
    //fieldUI->setImage(L"Button");

    field_card1 = mainCanvas->CreateUI<ImageUI>("fieldCard1", { WINDOW_WIDTH / 2 - 100, WINDOW_HEIGHT / 2 }, { CARD_WIDTH, CARD_HEIGHT });
     field_card2 = mainCanvas->CreateUI<ImageUI>("fieldCard2", { WINDOW_WIDTH / 2 - 50, WINDOW_HEIGHT / 2 - 160 }, { CARD_WIDTH, CARD_HEIGHT });
     field_card3 = mainCanvas->CreateUI<ImageUI>("fieldCard3", { WINDOW_WIDTH / 2 , WINDOW_HEIGHT / 2 - 160 }, { CARD_WIDTH, CARD_HEIGHT });
     field_card4 = mainCanvas->CreateUI<ImageUI>("fieldCard4", { WINDOW_WIDTH / 2 +50, WINDOW_HEIGHT / 2 - 160 }, { CARD_WIDTH, CARD_HEIGHT });


     // 필드 카드 배치 위치 표시 UI
     //for (int i = 0; i < 4; i++)
     //{
     //    fieldCards[i] = mainCanvas->CreateUI<ImageUI>(std::format("fieldCard{}", i+1), {WINDOW_WIDTH / 2 - 200 + (130 * i), WINDOW_HEIGHT / 2 - 160}, {CARD_WIDTH, CARD_HEIGHT}, 2);
     //    fieldCards[i]->setImage(L"CardBack");
     //    fieldCards[i]->SetPos({ WINDOW_WIDTH / 2 - 197 + (130 * i), WINDOW_HEIGHT / 2 - 140});

     //}

     //for (int i = 0; i < 4; i++)
     //{
     //    nextFieldCards[i] = mainCanvas->CreateUI<ImageUI>(std::format("nextFieldCard{}", i+1), { WINDOW_WIDTH / 2 - 200 + (130 * i), WINDOW_HEIGHT / 2 - 160 }, { CARD_WIDTH - 30, CARD_HEIGHT - 30 }, 2);
     //
     //    nextFieldCards[i]->setImage(L"CardBack");
     //    nextFieldCards[i]->SetPos({ WINDOW_WIDTH / 2 - 197 + (130 * i), WINDOW_HEIGHT / 2 - 295 });

     //}

     deckUI = mainCanvas->CreateUI<ImageUI>(UI_DECK, { WINDOW_WIDTH / 2 - 450, WINDOW_HEIGHT / 2 - 140 }, { CARD_WIDTH, CARD_HEIGHT }, 1);
     deckUI->setImage(L"CardBack");
     ImageUI* _1PUI = mainCanvas->CreateUI<ImageUI>(UI_PLAYER(1), { 225, WINDOW_HEIGHT - 100 }, { 450, 200 }, 1);
 _1PUI->setImage(L"Button");

 ImageUI* _2PUI = mainCanvas->CreateUI<ImageUI>(UI_PLAYER(2), { WINDOW_WIDTH - 225, WINDOW_HEIGHT - 100 }, { 450, 200 }, 1);
 _2PUI->setImage(L"Button");

 //for (int i = 0; i < 3; i++)
 //{
 //    player1Cards[i] = mainCanvas->CreateUI<ImageUI>(std::format("player1Card{}", i + 1), { WINDOW_WIDTH / 2 - 200 + (130 * i), WINDOW_HEIGHT / 2 - 160 }, { CARD_WIDTH, CARD_HEIGHT }, 2);
 //    player1Cards[i]->setImage(L"CardBack");
 //    player1Cards[i]->SetPos({ WINDOW_WIDTH / 2 - 550 + (135 * i), WINDOW_HEIGHT - 100 });

 //}

 //for (int i = 0; i < 3; i++)
 //{
 //    player1Cards[i] = mainCanvas->CreateUI<ImageUI>(std::format("player2Card{}", i + 1), { WINDOW_WIDTH / 2 - 200 + (130 * i), WINDOW_HEIGHT / 2 - 160 }, { CARD_WIDTH, CARD_HEIGHT }, 2);
 //    player1Cards[i]->setImage(L"CardBack");
 //    player1Cards[i]->SetPos({ WINDOW_WIDTH / 2 + 280 + (135 * i), WINDOW_HEIGHT - 100 });

 //}
 */

 // text
    TextUI* fieldSumText = mainCanvas->CreateUI<TextUI>(UI_FIELD_SUM, { WINDOW_WIDTH / 2 + 380, WINDOW_HEIGHT / 2 - 100 }, { 100, 100 }, 2);
    fieldSumText->setFont(35);
    fieldSumText->setText(SUM_TEXT(0));
    fieldSumText->setFormat(DT_CENTER | DT_TOP | DT_NOCLIP);
    fieldSumText->setUseAnimation(true);

    TextUI* roundText = mainCanvas->CreateUI<TextUI>(UI_ROUND, { WINDOW_WIDTH / 2 + 380, WINDOW_HEIGHT / 2 - 40 }, { 100,100 }, 1);
    roundText->setFont(20);
    roundText->setText(ROUND_TEXT(1));
    roundText->setFormat(DT_CENTER | DT_TOP | DT_NOCLIP);
    roundText->setUseAnimation(true);

    TextUI* deathNumberTitleText = mainCanvas->CreateUI<TextUI>("UI_DEATH_NUMBER", { WINDOW_WIDTH / 2 + 550, WINDOW_HEIGHT / 2 - 100 }, { 100, 100 }, 2);
    deathNumberTitleText->setFont(25);
    deathNumberTitleText->setColor(GAME_RED);
    deathNumberTitleText->setText(TEXT("Death Number"));
    deathNumberTitleText->setFormat(DT_CENTER | DT_TOP | DT_NOCLIP);

    DeathNumberUI* deathNumberText = mainCanvas->CreateUI<DeathNumberUI>(UI_DEATH_NUMBER, { WINDOW_WIDTH / 2 + 550, WINDOW_HEIGHT / 2 - 70 }, { 100, 100 }, 2);
    deathNumberText->setFont(40);
    deathNumberText->setColor(GAME_RED);
    deathNumberText->setText(DEAD_NUMBER_TEXT(0));
    deathNumberText->setFormat(DT_CENTER | DT_TOP | DT_NOCLIP);
    deathNumberText->setUseAnimation(true);

    TextUI* _1PSumText = mainCanvas->CreateUI<TextUI>(UI_PLAYER_SUM(1), { WINDOW_WIDTH / 2 - 290, WINDOW_HEIGHT / 2 + 170 }, { 100, 100 }, 1);
    _1PSumText->setFont(33);
    _1PSumText->setText(SUM_TEXT(0));
    _1PSumText->setFormat(DT_RIGHT | DT_BOTTOM | DT_NOCLIP);
    _1PSumText->setUseAnimation(true);

    TextUI* _2PSumText = mainCanvas->CreateUI<TextUI>(UI_PLAYER_SUM(2), { WINDOW_WIDTH / 2 + 290, WINDOW_HEIGHT / 2 + 170 }, { 100, 100 }, 1);
    _2PSumText->setFont(33);
    _2PSumText->setText(SUM_TEXT(0));
    _2PSumText->setFormat(DT_LEFT | DT_BOTTOM | DT_NOCLIP);
    _2PSumText->setUseAnimation(true);

    TextUI* _1PSpText = mainCanvas->CreateUI<TextUI>(UI_PLAYER_SP(1), { WINDOW_WIDTH / 2 - 580, WINDOW_HEIGHT / 2 + 190 }, { 100, 100 }, 1);
    _1PSpText->setFont(25);
    _1PSpText->setText(SKILL_POINT_TEXT(START_SKILL_POINT));
    _1PSpText->setFormat(DT_LEFT | DT_BOTTOM | DT_NOCLIP);
    _1PSpText->setUseAnimation(true);

    TextUI* _2PSpText = mainCanvas->CreateUI<TextUI>(UI_PLAYER_SP(2), { WINDOW_WIDTH / 2 + 580, WINDOW_HEIGHT / 2 + 190 }, { 100, 100 }, 1);
    _2PSpText->setFont(25);
    _2PSpText->setText(SKILL_POINT_TEXT(START_SKILL_POINT));
    _2PSpText->setFormat(DT_RIGHT | DT_BOTTOM | DT_NOCLIP);
    _2PSpText->setUseAnimation(true);

    TextUI* _1PHiddenSkillText = mainCanvas->CreateUI<TextUI>(UI_PLAYER_HIDDEN_SKILL(1), { WINDOW_WIDTH / 2 - 580, WINDOW_HEIGHT / 2 + 165 }, { 100, 100 }, 1);
    _1PHiddenSkillText->setFont(20);
    _1PHiddenSkillText->setText(L"[SHIFT] Hidden skill");
    _1PHiddenSkillText->setFormat(DT_LEFT | DT_BOTTOM | DT_NOCLIP);

    TextUI* _2PHiddenSkillText = mainCanvas->CreateUI<TextUI>(UI_PLAYER_HIDDEN_SKILL(2), { WINDOW_WIDTH / 2 + 580, WINDOW_HEIGHT / 2 + 165 }, { 100, 100 }, 1);
    _2PHiddenSkillText->setFont(20);
    _2PHiddenSkillText->setText(L"[SHIFT] Hidden skill");
    _2PHiddenSkillText->setFormat(DT_RIGHT | DT_BOTTOM | DT_NOCLIP);

    TextUI* skillUIText = mainCanvas->CreateUI<TextUI>("skillUIText", { WINDOW_WIDTH / 2 - 135, WINDOW_HEIGHT / 2 + 100 }, { 100, 100 });
    skillUIText->setFont(33);
    skillUIText->setText(L"Skill");
    skillUIText->setFormat(DT_LEFT | DT_TOP | DT_NOCLIP);

    TextUI* skillUsedUI = mainCanvas->CreateUI<TextUI>(UI_SKILL_USED, { WINDOW_WIDTH / 2,WINDOW_HEIGHT / 2 + 20 }, { 700, 100 });
    skillUsedUI->setFont(20);
    skillUsedUI->setColor(GAME_WHITE);
    skillUsedUI->setText(SKILL_USED_TEXT(L"If thou seest this text, thou findest an error//"));
    skillUsedUI->setFormat(DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOCLIP);
    skillUsedUI->setUseAnimation(true);
    skillUsedUI->setActive(false);

    ImageUI* p1State = mainCanvas->CreateUI<ImageUI>(UI_PLAYER_STATE(1), { WINDOW_WIDTH / 2 - 370, WINDOW_HEIGHT / 2 + 110 }, { 80, 80 }, 3);
    ImageUI* p2State = mainCanvas->CreateUI<ImageUI>(UI_PLAYER_STATE(2), { WINDOW_WIDTH / 2 + 370, WINDOW_HEIGHT / 2 + 110 }, { 80, 80 }, 3);

    createSkillUI(mainCanvas, 1, 1
                  , SkillType::INCREASE_NUMBER
                  , GET_SINGLE(SkillManager)->getSkillName(SkillType::INCREASE_NUMBER)
                  , [] () {
                      // 공유 4 + 개인 3 {정의 값이 없기에 hard coding}
                      int maxCardNum = MAX_CARD_NUMBER * (4 + 3);
                      int publicFieldCardSum = GET_SINGLE(CardManager)->GetHolderNumSum(HolderType::TARGET);

                      bool isP1Turn = GET_SINGLE(TurnManager)->turn;
                      int playerFieldCardSum = GET_SINGLE(CardManager)->GetHolderNumSum(isP1Turn ? HolderType::P1 : HolderType::P2);

                      return publicFieldCardSum + playerFieldCardSum < maxCardNum;
                  });

    createSkillUI(mainCanvas, 2, 1
                  , SkillType::DECREASE_NUMBER
                  , GET_SINGLE(SkillManager)->getSkillName(SkillType::DECREASE_NUMBER)
                  , [] () {
                      // 공유 4 + 개인 3 {정의 값이 없기에 hard coding}
                      int minCardNum = 1 * (4 + 3);
                      int publicFieldCardSum = GET_SINGLE(CardManager)->GetHolderNumSum(HolderType::TARGET);

                      bool isP1Turn = GET_SINGLE(TurnManager)->turn;
                      int playerFieldCardSum = GET_SINGLE(CardManager)->GetHolderNumSum(isP1Turn ? HolderType::P1 : HolderType::P2);

                      return publicFieldCardSum + playerFieldCardSum > minCardNum;
                  });

    createSkillUI(mainCanvas, 3, 1
                  , SkillType::OPPONENT_DECREASE_NUMBER
                  , GET_SINGLE(SkillManager)->getSkillName(SkillType::OPPONENT_DECREASE_NUMBER)
                  , [] () {
                      bool isP1Turn = GET_SINGLE(TurnManager)->turn;
                      isP1Turn = !isP1Turn;
                      int playerFieldCardSum = GET_SINGLE(CardManager)->GetHolderNumSum(isP1Turn ? HolderType::P1 : HolderType::P2);
                      return playerFieldCardSum > 3;
                  });

    createSkillUI(mainCanvas, 4, 2
                  , SkillType::USE_CARD
                  , GET_SINGLE(SkillManager)->getSkillName(SkillType::USE_CARD)
                  , [] () {
                      return true;
                  });

    createSkillUI(mainCanvas, 5, 3
                  , SkillType::SWAP_WITH_TARGET
                  , GET_SINGLE(SkillManager)->getSkillName(SkillType::SWAP_WITH_TARGET)
                  , [] () {
                      return true;
                  });

    return mainCanvas;
}

void DevScene::createSkillUI(Canvas* _canvas, int _num, int _cost, SkillType _skillType, const std::wstring& _skillName, std::function<bool()> _predicate) {
    SkillBtn* skillBtn;
    int ySpacing = 125;
    int yInterval = 50;
    skillBtn = _canvas->CreateUI<SkillBtn>(UI_SKILL(_num), { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 + ySpacing + (yInterval * (_num - 1)) }, { 375, 40 }, 2);

    skillBtn->setMainCanvas(_canvas);
    skillBtn->SetSkill(_skillType);
    skillBtn->setCost(_cost);
    skillBtn->setUseSkillPredicate(_predicate);
    skillBtn->setSkillName(_skillName);
    skillBtn->SetText(SKILL_TEXT(_skillName, _cost));
    skillBtn->setOriginFontSize(15);
    skillBtn->setTextColor(GAME_BLACK);
    skillBtn->setRectColor(GAME_WHITE);
    skillBtn->setUseRect(false);
    //skillBtn->setOutline(3, GAME_BLACK);
}