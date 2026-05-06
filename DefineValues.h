#pragma once
// 게임 관련 define 값
#define MAX_CARD_NUMBER 8 

// 카드 배치 관련 define값
#define PLAYER_SPACING 25
#define TARGET_SPACING_X 43
#define TARGET_SPACING_Y 35
#define DECK_DIST 100
#define CARD_WIDTH 98
#define CARD_HEIGHT 132
#define PREVIEW_HOLDER_MULTIPLIER 0.666f
#define PREVIEW_MULTIPLIER .9f
#define DECK_SPACING 20.f

// 카드 관련 define value
#define CARD_SELECT_OFFSET 40.f
#define CARD_INTERACT_DURATION 0.25f
#define CARD_FLIP_DURATION .5f
#define CARD_IN_ACTIVE_SCALE 0.8f
#define CARD_DEFAULT_SCALE 1.f
#define CARD_SELECT_SCALE 1.375f
#define CARD_HIGHLIGHT_SCALE 1.288f

// 색 관련 define value
#define GAME_WHITE RGB(238, 230, 206)
#define GAME_BLACK RGB(49, 53, 82)
#define GAME_RED RGB(184, 64, 94)
#define GAME_GREEN RGB(46, 176, 134)

// 배경 배치 관련 define값
#define SHARE_BG_MARGIN_Y 54

// 색깔 define값
#define P1_COLOR RGB(204, 102, 218)
#define P2_COLOR RGB(250, 235, 146)
#define FONT_COLOR RGB(255, 255, 255)

// font
#define DEFAULT_FONT_NAME L"Neo둥근모 Pro"

// card color
#define CARD_COLOR_ABILITY_COUNT 15

// skill
#define SKILL_BUTTON_Y_SIZE 40
#define SKILL_COUNT 4
#define START_SKILL_POINT 2
#define SKILL_INCREASE_VALUE 1

// IN GAME
#define DEAD_TURN_DELAY 15

// text animation
#define TEXT_CHANGE_SPEED 2.5f

// UI
constexpr const char* UI_FIELD_SUM = "fieldSumText";
constexpr const char* UI_DEATH_NUMBER = "deathNumberText";
constexpr const char* UI_DECK = "deckUI";
constexpr const char* UI_ROUND = "roundText";
constexpr const char* UI_SKILL_USED = "skillUsedUI";
constexpr const char* UI_PLAYER_WIN = "playerWin";
constexpr const char* UI_TUTORIAL_IMAGE = "TutorialImage";
inline std::string UI_PLAYER(int _num) { return std::format("P{}_UI", _num); }
inline std::string UI_PLAYER_SUM(int _num) { return std::format("P{}_SUM_UI", _num); }
inline std::string UI_PLAYER_SP(int _num) { return std::format("P{}_SP_UI", _num); }
inline std::string UI_PLAYER_HIDDEN_SKILL(int _num) { return std::format("P{}_HIDDEN_UI", _num); }
inline std::string UI_PLAYER_STATE(int _num) { return std::format("P{}_STATE_UI", _num); }
inline std::string UI_SKILL(int _num) { return std::format("SKILL_{}_UI", _num); }

#define WIN_IMAGE TEXT("WinStateImage")
#define WIN_IMAGE_SILHOUETTE TEXT("WinStateImageSilhouette")
#define DEAD_IMAGE TEXT("DeadStateImage")
#define DEAD_IMAGE_SILHOUETTE TEXT("DeadStateImageSilhouette")

inline std::wstring ROUND_TEXT(int _round) {
    return std::format(L"Round : {}", _round);
}

inline std::wstring SUM_TEXT(int _sum) {
    return std::format(L"합 : {}", _sum);
}

inline std::wstring SKILL_POINT_TEXT(int _point) {
    return std::format(L"SP : {}", _point);
}

inline std::wstring DEAD_NUMBER_TEXT(int _number) {
    return std::format(L"{}", _number);
}

inline std::wstring SKILL_TEXT(const std::wstring _skillName, int _cost) {
    return std::format(L"{} (SP : {})", _skillName, _cost);
}

inline std::wstring SKILL_USED_TEXT(const std::wstring _skillName) {
    return std::format(L"{} 스킬을 사용하고 있습니다", _skillName);
}

inline std::wstring PLAYER_WIN_TEXT(int _num) {
    return std::format(L"PLAYER {} WIN!", _num);
}

constexpr int TUTORIAL_COUNT = 25;
inline std::wstring TUTORIAL_IMAGE(int _num) {
    return std::format(L"TutorialImage{}", _num);
}