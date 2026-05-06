#pragma once

#include "UI.h"

class RectUI : public UI
{
public:
    RectUI();
    virtual ~RectUI() override;

public:
    // UI을(를) 통해 상속됨
    void init() override;
    virtual void SetPos(Vec2 _pos) override;
    virtual void SetSize(Vec2 _size) override;
    virtual void SetScale(Vec2 _scale) override;

public:
    const RECT& getRect() const { return m_rect; }
    int getOutlineWidth() const { return m_outlineWidth; }

public:
    void setRect(const RECT& _rect);
    void setColor(const COLORREF& _color);
    void setOutlineColor(const COLORREF& _color);
    void setOutlineOption(int _width = -1, int _style = -1);

protected:
    // UI을(를) 통해 상속됨
    void renderCore(HDC _hdc) override;

private:
    void setPen(int _style, int _width, const COLORREF& _color);
    void resetRect();

private:
    RECT m_rect;

    HBRUSH m_brush;
    COLORREF m_color;

    HPEN m_pen;
    COLORREF m_outlineColor;
    int m_outlineStyle;
    int m_outlineWidth;
};