#include "pch.h"
#include "TweenHelper.h"

float TweenHelper::Linear(float start, float end, float t)
{
	return start + (end - start) * t;
}

float TweenHelper::EaseInCubic(float start, float end, float t)
{
	return start + (end - start) * t * t * t;
}

float TweenHelper::EaseOutCubic(float start, float end, float t)
{
	return start + (end - start) * (1 - std::powf(1 - t, 3));
}

float TweenHelper::EaseInBack(float start, float end, float t)
{
	float c1 = 1.70158f;
	float c3 = c1 + 1;
	return start + (end - start) * c3 * t * t * t - c1 * t * t;
}

float TweenHelper::EaseOutBack(float start, float end, float t)
{
	float c1 = 1.70158f;
	float c3 = c1 + 1;
	return start + (end - start) * (1 + c3 * std::powf(t - 1, 3) + c1 * std::powf(t - 1, 2));
}

float TweenHelper::EasePulse(float min, float max, float t)
{
	if (t < 0.5f)
	{
		return EaseOutCubic(min, max, t * 2.f);
	}
	else
	{
		return EaseOutBack(max, min, (t - 0.5f) * 2.f);
	}
}
