#pragma once
enum class Layer
{
	DEFAULT,
	BACKGROUND,
	UI,
	CARD_HOLDER,
	CARD,
	FADE,
	END
};
enum class PenType
{
	RED, GREEN, END
};
enum class BrushType
{
	HOLLOW, RED, GREEN, END
};

enum class FontType
{
	UI, TITLE, END
};

enum class PlayMode
{
	Once, Loop, Counted
};

enum class CardShapeType
{
	SPADE,
	HEART,
	DIAMOND,
	CLUB,
	END
};

enum class TweenType
{
	MOVE,
	SCALE,
	END
};

enum class EasingType
{
	LINEAR,
	EASE_IN_QUAD,
	EASE_OUT_QUAD,
	EASE_IN_BACK,
	EASE_OUT_BACK,
	EASE_PULSE,
	END
};

enum class TurnType
{
	P1,
	P2,
	END
};

enum class HolderType
{
	P1,
	P2,
	TARGET,
	PREVIEW,
	END
};

//현재 카드를 사용하는게 스킬인지 뭔지 나누는거
enum class ActionType {
	TURN,
	SKILL,
	HIDDEN_SKILL,
	END
};

enum class SkillType 
{
	INCREASE_NUMBER,
	DECREASE_NUMBER,
	OPPONENT_DECREASE_NUMBER,
	USE_CARD,
	SWAP_WITH_TARGET,
	SWAP_WITH_OPPONENT,
	TARGET_REROLL_ALL,
	END
};