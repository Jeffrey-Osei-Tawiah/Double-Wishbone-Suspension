#pragma once
#include "UIScreen.h"
#include "imgui.h"

class Car2D : protected UIScreen
{
public:
	struct SuspensionConfig
	{
		ImVec2 a1 = ImVec2(0, 0); // Lower wishbone to car attachment
		ImVec2 a2 = ImVec2(0, 0); // Lower wishbone to tyre attachment
		ImVec2 b1 = ImVec2(0, 0); // Upper wishbone to car attachment
		ImVec2 b2 = ImVec2(0, 0); // Upper wishbone to tyre attachment
	};

	struct WishboneParameters
	{
		float wishboneDist; // Distance between lower and upper wishbone on car
		float tyreWishboneDist;
		float lWishboneLen; // Lower wishbone length
		float uWishboneLen; // Upper wishbone length
		float initialTyreCamber;
	};

	Car2D(class Car* car);
	void Update(float deltaTime)override;
	void UpdateSuspensionGeometry();
	void UpdateSuspensionOutputs(float deltaTime);
private:
	ImVec2 mCanvasSize;

	class Car* mCar;
	SuspensionConfig lConfig;
	SuspensionConfig rConfig;
	SuspensionConfig lTyreConfig;
	SuspensionConfig rTyreConfig;
	ImVec2 rAxis;
	ImVec2 mInputRollAxis; // indicator to show where you set the roll axis to be

	// Inputs and Outputs
	bool mBumpAnimEnabled;
	bool mSteeringEnabled;
	float mBumpAmplitude;
	float mScrub;
	float mDelay;
	float lTyreCamber;
	float rTyreCamber;
	float mRollApplied;

	float inputRoll;
	int inputBump; // in cm
	float inputWishboneDist;
	float inputlWishboneLen;
	float inputTyreCamber;
	float inputRollHeight;

	glm::vec2 mRollAxis;

	 WishboneParameters mWishboneData;
};

