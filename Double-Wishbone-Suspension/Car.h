#pragma once
#include "Actor.h"
class Car : public Actor
{
public:
	Car(float wishboneDist, float lWishboneLen, float tyreCamber);

	void UpdateActor(float deltaTime)override;
private:
	// Configurations of tyres and wishbones relative to car's frame
	class Actor* tyreL, *tyreR;
	class Actor* lWishboneL, *lWishboneR;
	class Actor* uWishboneL, *uWishboneR;

	class Actor* uWishboneAttachment;
	class Actor* lWishboneAttachment;


	// Initial positions of nodes
	glm::vec3 p0; // lower Wishbone to car connection
	glm::vec3 p1; // upper Wishbone to car connection
	glm::vec3 p2; // upper wishbone to tyre connection
	glm::vec3 p3; // lower wishbone to tyre connection


	//Input Parameters
	float wishboneDist; // Distance between lower and upper wishbone on car
	float lWishboneLen; // Length of lower wishbones
	float tyreCamber; // Initial Camber of tyres


	const float tyreWishboneDist = 200; // Distance between lower and upper wishbone on tyre
	// Other data calculated from Input Parameters
	float uWishboneLen;

	float lengthScale = (1.f/525); // m to mm
};

