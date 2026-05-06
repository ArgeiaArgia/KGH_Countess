#include "pch.h"
#include "PlayerController.h"
#include "CardHolder.h"
#include "PlayerInfomation.h"
#include "DefineValues.h"
#include "Canvas.h"
#include "UIHeaders.h"

#undef max;

void PlayerController::Init(CardHolder* _publicField, CardHolder* _p1Field, CardHolder* _p2Field) {
    m_publicField = _publicField;

    SAFE_DELETE(m_p1);
    m_p1 = new PlayerInfomation();
    m_p1->setCardHolder(_p1Field);
    m_p1->setPlayerNumber(1);

    SAFE_DELETE(m_p2);
    m_p2 = new PlayerInfomation();
    m_p2->setCardHolder(_p2Field);
    m_p2->setPlayerNumber(2);
}

void PlayerController::Release() {
    SAFE_DELETE(m_p1);
    SAFE_DELETE(m_p2);
}

void PlayerController::startGame() {
    m_p1->startGame();
    m_p2->startGame();
}

void PlayerController::endAct(int _turnCount) {
    int total = m_publicField->GetSum();
    int deadNumber = getDeadNumber(total, _turnCount);

    m_p1->endActProcess(total, deadNumber, m_p2);
    m_p2->endActProcess(total, deadNumber, m_p1);

    setUI(_turnCount);
}

void PlayerController::endTurn(bool _isP1Turn, int _turnCount) {
    int total = m_publicField->GetSum();
    int deadNumber = getDeadNumber(total, _turnCount);

    PlayerInfomation* targetPlayer;
    PlayerInfomation* otherPlayer;
    if (_isP1Turn) {
        targetPlayer = m_p1;
        otherPlayer = m_p2;
    }
    else {
        targetPlayer = m_p2;
        otherPlayer = m_p1;
    }

    targetPlayer->endTurnProcess(total, deadNumber, otherPlayer);
    otherPlayer->nextTurnProcess(total, deadNumber, targetPlayer);

    setUI(_turnCount);
}

void PlayerController::setMainCanvas(Canvas* _canvas) {
    m_p1->setMainCanvas(_canvas);
    m_p2->setMainCanvas(_canvas);
    m_canvas = _canvas;
}

PlayerInfomation* PlayerController::getPlayerInfo(bool _isP1) {
    return _isP1 ? m_p1 : m_p2;
}

int PlayerController::getDeadNumber(int _total, int _turnCount) {
    return _total - DEAD_TURN_DELAY + _turnCount;
}

void PlayerController::setUI(int _turnCount) {
    bool isNeedTurnCount = _turnCount > 0;

    int total = m_publicField->GetSum();
    int deadNumber = -1;

    if (isNeedTurnCount) {
        deadNumber = getDeadNumber(total, _turnCount);
    }

    if (m_canvas != nullptr) {
        if (isNeedTurnCount) {
            TextUI* roundText;
            if (m_canvas->getUI<TextUI>(UI_ROUND, roundText)) {
                if (m_roundCount != _turnCount) {
                    m_roundCount = _turnCount;
                    roundText->setText(ROUND_TEXT(_turnCount));
                }
            }

            TextUI* deadNumberText;
            if (m_canvas->getUI<TextUI>(UI_DEATH_NUMBER, deadNumberText)) {
                deadNumberText->setText(DEAD_NUMBER_TEXT(std::max(0, deadNumber)));
            }
        }

        TextUI* totalNumberText;
        if (m_canvas->getUI<TextUI>(UI_FIELD_SUM, totalNumberText)) {
            totalNumberText->setText(SUM_TEXT(total));
        }

        TextUI* skillUsedText;
        if (m_canvas->getUI<TextUI>(UI_SKILL_USED, skillUsedText)) {
            skillUsedText->setActive(false);

            bool useAnim = skillUsedText->getUseAnimation();
            skillUsedText->setUseAnimation(false);
            skillUsedText->setText(TEXT("NULL"));
            skillUsedText->setUseAnimation(useAnim);
        }
    }
}

void PlayerController::setUsedSkillUI(const std::wstring _skillName) {
    if (m_canvas != nullptr) {
        TextUI* skillUsedText;
        if (m_canvas->getUI<TextUI>(UI_SKILL_USED, skillUsedText)) {
            skillUsedText->setActive(true);
            skillUsedText->setText(SKILL_USED_TEXT(_skillName));
        }
    }
}
