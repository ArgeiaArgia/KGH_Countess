#include "pch.h"
#include "RectUI.h"
#include "DefineValues.h"

RectUI::RectUI()
    : m_rect({ 0, 0, 0, 0 })
    , m_brush(nullptr)
    , m_color(GAME_BLACK)
    , m_pen(nullptr)
    , m_outlineColor(GAME_BLACK)
    , m_outlineStyle(PS_NULL)
    , m_outlineWidth(0){
}

RectUI::~RectUI() {
    ::DeleteObject(m_brush);
    ::DeleteObject(m_pen);
}

void RectUI::init() {
    setColor(GAME_WHITE);
    setOutlineColor(GAME_BLACK);
    setOutlineOption(3, PS_SOLID);
}

void RectUI::SetPos(Vec2 _pos) {
    UI::SetPos(_pos);
    resetRect();
}

void RectUI::SetSize(Vec2 _size) {
    UI::SetSize(_size);
    resetRect();
}

void RectUI::SetScale(Vec2 _scale) {
    UI::SetScale(_scale);
    resetRect();
}

void RectUI::renderCore(HDC _hdc) {
    HBRUSH prevBrush = (HBRUSH)::SelectObject(_hdc, m_brush);
    HPEN prevPen = (HPEN)::SelectObject(_hdc, m_pen);

    Vec2 pos = getWorldPosition();
    Vec2 size = GetSize();

    ::Rectangle(_hdc
    , m_rect.left
    , m_rect.top
    , m_rect.right
    , m_rect.bottom);

    ::SelectObject(_hdc, prevBrush);
    ::SelectObject(_hdc, prevPen);
}

void RectUI::setRect(const RECT& _rect) {
    m_rect = _rect;

    m_size.x = m_rect.right - m_rect.left;
    m_size.y = m_rect.bottom - m_rect.top;

    m_pos.x = m_rect.left + m_rect.right * 0.5f;
    m_pos.y = m_rect.top + m_rect.bottom * 0.5f;
}

void RectUI::setColor(const COLORREF& _color) {
    m_color = _color;
    ::DeleteObject(m_brush);
    m_brush = ::CreateSolidBrush(m_color);
}

void RectUI::setOutlineColor(const COLORREF& _color) {
    m_outlineColor = _color;

    setPen(m_outlineStyle, m_outlineWidth, m_outlineColor);
}

void RectUI::setOutlineOption(int _width, int _style) {
    if (_width != -1)
        m_outlineWidth = _width;

    if (_style != -1)
        m_outlineStyle = _style;

    setPen(m_outlineStyle, m_outlineWidth, m_outlineColor);
}

void RectUI::setPen(int _style, int _width, const COLORREF& _color) {
    ::DeleteObject(m_pen);
    m_pen = ::CreatePen(_style, _width, _color);
}

void RectUI::resetRect() {
    Vec2 pos = getWorldPosition();
    Vec2 size = GetSize();

    RECT rect = RECT_MAKE(pos.x, pos.y, size.x, size.y);
    m_rect = rect;
}