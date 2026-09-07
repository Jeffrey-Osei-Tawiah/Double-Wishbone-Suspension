#pragma once
#include "Actor.h"
class Car : public Actor
{
public:
	Car(float wishboneDist, float lWishboneLen, float tyreCamber);

	// Configure suspensions based on Roll and bump
	void Roll(float angle);
	void Bump(float distance); // in mm

	void UpdateActor(float deltaTime)override;
private:
	// Configurations of tyres and wishbones relative to car's frame
	class Actor* tyreL, *tyreR;
	class Actor* lWishboneL, *lWishboneR;
	class Actor* uWishboneL, *uWishboneR;

	class Actor* uWishboneAttachment;
	class Actor* lWishboneAttachment;

	// initial configuration
	glm::vec3 a0_1; //lower wishbone to car attachment
	glm::vec3 a0_2; //lower wishbone to tyre attachment
	glm::vec3 b0_1; //upper wishbone to car attachment
	glm::vec3 b0_2; //lower wishbone to tyre attachment
	glm::vec2 rAxis_0; // initial point on roll Axis

	//Input Parameters (in meters and rad)
	float wishboneDist; // Distance between lower and upper wishbone on car
	float lWishboneLen; // Length of lower wishbones
	float tyreCamber; // Initial Camber of tyres


	const float tyreWishboneDist = 0.4; // Distance between lower and upper wishbone on tyre in m
	// Other data calculated from Input Parameters
	float uWishboneLen;
	float track;
	glm::vec2 rAxis; // point on roll Axis
};

