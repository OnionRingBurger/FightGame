#pragma once

struct RoleCurveKnobs
{
	float distFocus = 0.5f;
	float farnessPref = 0.5f;
	float hitSensitivity = 0.5f;
	float stanceStickiness = 0.5f;
};

struct RoleCurveParams
{
	float distCoefficient = 1.0f;
	float farnessCoefficient = 1.0f;
	float hitCoefficient = 3.0f;
	float stanceCoefficient = 1.2f;
};

float ClampRoleKnob01(float value);

float DistFocusToCoefficient(float distFocus01);

float FarnessPrefToCoefficient(float farnessPref01);

float HitSensitivityToCoefficient(float hitSensitivity01);

float StanceStickinessToCoefficient(float stanceStickiness01);

RoleCurveParams MapRoleCurveKnobsToParams(const RoleCurveKnobs& knobs);
