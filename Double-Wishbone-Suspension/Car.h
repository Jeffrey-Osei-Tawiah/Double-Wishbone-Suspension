#pragma once
#include "Actor.h"
class Car : public Actor
{
public:
	struct SuspensionConfig
	{
		glm::vec3 a1 = glm::vec3(0); // Lower wishbone to car attachment
		glm::vec3 a2 = glm::vec3(0); // Lower wishbone to tyre attachment
		glm::vec3 b1 = glm::vec3(0); // Upper wishbone to car attachment
		glm::vec3 b2 = glm::vec3(0); // Upper wishbone to tyre attachment
	};

	struct WishboneParameters
	{
		float wishboneDist; // Distance between lower and upper wishbone on car
		float tyreWishboneDist;
		float lWishboneLen; // Lower wishbone length
		float uWishboneLen; // Upper wishbone length
		float initialTyreCamber;
	};

	enum LastApplied
	{
		NONE,
		BUMP,
		ROLL
	};

	Car(float wishboneDist, float lWishboneLen, float tyreCamber);

	// Configure new Suspension parameters
	void SetSuspensionConfig(float wishboneDist, float lWishboneLen, float tyreCamber);

	// Configure suspensions based on Roll and bump
	void Roll(float angle);
	void Bump(float distance); // in mm
	void SetCurrentAsDefault();


	WishboneParameters GetWishboneParameters() const;
	float GetInitialCamber() const { return tyreCamber_0; }
	float GetLeftTyreCamber()const { return leftTyreCamber; }
	float GetRightTyreCamber()const { return rightTyreCamber; }
	float GetScrub()const { return scrub; }

	float GetTime() const { return mTime; }
	float GetMaxBumpAmplitude() const { return mMaxBumpAmplitude; } // in meters
	float GetBumpAmplitude() const { return mBumpAmplitude; } // in meters
	float GetRollAngle() const { return mRollAngle; }

	float GetBumpSpeed() const { return mBumpSpeed; }
	glm::vec2 GetRollAxis() const { return rAxis; }
	SuspensionConfig GetLeftSuspensionConfig() const { return lConfig; }
	SuspensionConfig GetRightSuspensionConfig() const { return rConfig; }

	bool IsBumpAnimationEnabled() const { return mEnableBumpAnim; }
	void EnableBumpAnimation(bool enable = true) { mEnableBumpAnim = enable; }
	bool CanSteer() const { return mSteering; }
	void EnableSteering(bool enable = true) { mSteering = enable; }

	glm::vec2 GetInputAxis() const { return mInputAxis; }

	void UpdateActor(float deltaTime)override;
	void ActorInput(const glm::vec2& movementAxis)override;
private:
	void ConfigLeftTyre(glm::vec3 a1, glm::vec3 a2, glm::vec3 b1, glm::vec3 b2);
	void ConfigRightTyre(glm::vec3 a1, glm::vec3 a2, glm::vec3 b1, glm::vec3 b2);
	// Configurations of tyres and wishbones relative to car's frame
	class Actor *tyreL, *tyreR;
	class Actor *lWishboneL, *lWishboneR;
	class Actor *uWishboneL, *uWishboneR;

	// initial configuration
	SuspensionConfig initialConfig;
	glm::vec2 rAxis_0; // initial point on roll Axis
	glm::vec3 initialPos; // initial car position

	// Final configuration
	SuspensionConfig lConfig;
	SuspensionConfig rConfig;
	glm::vec2 rAxis; // point on roll Axis

	//Input Parameters (in meters and rad)
	float wishboneDist; // Distance between lower and upper wishbone on car
	float lWishboneLen; // Length of lower wishbones
	float tyreCamber_0; // Initial Camber of tyres


	const float tyreWishboneDist = 0.4f; // Distance between lower and upper wishbone on tyre in m
	// Other data calculated from Input Parameters
	float uWishboneLen;
	float track;

	// data from roll and bump applications
	float leftTyreCamber;
	float rightTyreCamber;
	float scrub;


	// Inputs and input data
	bool mEnableBumpAnim = false;
	bool mSteering = true; // Can steer using A and D keys

	float mTime;
	float mMaxBumpAmplitude; // in meters
	float mBumpAmplitude;
	float mWaveLength;
	float mBumpSpeed;

	glm::vec2 mInputAxis;
	float mMaxRollAngle;
	float mRollAngle;


	LastApplied mLastApplied;
};

