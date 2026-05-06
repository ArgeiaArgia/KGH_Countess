#pragma once
class TweenHelper
{
protected:
	static float Linear(float start, float end, float t);
	static float EaseInCubic(float start, float end, float t);
	static float EaseOutCubic(float start, float end, float t);

	static float EaseInBack(float start, float end, float t);
	static float EaseOutBack(float start, float end, float t);

	static float EasePulse(float min, float max, float t);
public:
	static Vec2 Linear(Vec2 s, Vec2 e, float t) { return Vec2(Linear(s.x, e.x, t), Linear(s.y, e.y, t)); }
	static Vec2 EaseInCubic(Vec2 s, Vec2 e, float t) { return Vec2(EaseInCubic(s.x, e.x, t), EaseInCubic(s.y, e.y, t)); }
	static Vec2 EaseOutCubic(Vec2 s, Vec2 e, float t) { return Vec2(EaseOutCubic(s.x, e.x, t), EaseOutCubic(s.y, e.y, t)); }

	static Vec2 EaseInBack(Vec2 s, Vec2 e, float t) { return Vec2(EaseInBack(s.x, e.x, t), EaseInBack(s.y, e.y, t)); }
	static Vec2 EaseOutBack(Vec2 s, Vec2 e, float t) { return Vec2(EaseOutBack(s.x, e.x, t), EaseOutBack(s.y, e.y, t)); }

	static Vec2 EasePulse(Vec2 min, Vec2 max, float t) { return Vec2(EasePulse(min.x, max.x, t), EasePulse(min.y, max.y, t)); }
};