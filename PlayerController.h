#pragma once

class CardHolder;
class PlayerInfomation;
class Canvas;

class PlayerController
{
    DECLARE_SINGLE(PlayerController);
public:
    void Init(CardHolder* _publicField, CardHolder* _p1Field, CardHolder* _p2Field);
    void Release();

public:
    void startGame();

public:
    void endAct(int _turnCount);
    void endTurn(bool _isP1Turn, int _turnCount);
    void setMainCanvas(Canvas* _canvas);
    PlayerInfomation* getPlayerInfo(bool _isP1);
    void setUI(int _turnCount = -1);
    void setUsedSkillUI(const std::wstring _skillName);

private:
    int getDeadNumber(int _total, int _turnCount);

private:
    class CardHolder* m_publicField;
    Canvas* m_canvas;
    PlayerInfomation* m_p1;
    PlayerInfomation* m_p2;
    int m_roundCount = -1;
};

