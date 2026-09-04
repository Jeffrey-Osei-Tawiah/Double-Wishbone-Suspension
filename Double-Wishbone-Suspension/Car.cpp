#include "Car.h"
#include "ModelComponent.h"

// in mm and rad
Car::Car(float wishboneDist, float lWishboneLen, float tyreCamber)
	:Actor(), wishboneDist(wishboneDist), lWishboneLen(lWishboneLen), tyreCamber(tyreCamber)
{
	float x = lWishboneLen + tyreWishboneDist * glm::sin(tyreCamber);
	float y = (tyreWishboneDist * glm::cos(tyreCamber) - wishboneDist);
	uWishboneLen = glm::sqrt(x * x + y * y);

	lWishboneL = new Actor();
	// Global Position
	glm::vec3 pos = GetModelMatrix() * glm::vec4(0.4, 0.64, 4.3, 1.0);
	lWishboneL->SetScale(lWishboneLen * lengthScale, 1, 1);
	lWishboneL->SetPosition(pos.x, pos.y, pos.z);
	// no need to store cause actor will delete later
	new ModelComponent(lWishboneL, "Assets/Wishbone.obj");

	uWishboneL = new Actor();
	pos = GetModelMatrix() * glm::vec4(0.4, 0.64 + (wishboneDist * lengthScale), 4.3, 1.0);
	uWishboneL->SetPosition(pos.x, pos.y, pos.z);
	uWishboneL->SetScale(uWishboneLen * lengthScale, 1, 1);
	uWishboneL->SetRotation(glm::angleAxis(glm::tan(y / x), glm::vec3(0, 0, 1)));
	new ModelComponent(uWishboneL, "Assets/Wishbone.obj");

	// Do the same stuff for Right side but should be mirrored
	lWishboneR = new Actor();
	// Global Position
	pos = GetModelMatrix() * glm::vec4(-0.4, 0.64, 4.3, 1.0);
	lWishboneR->SetPosition(pos.x, pos.y, pos.z);
	lWishboneR->SetScale(-lWishboneLen * lengthScale, 1, 1);
	new ModelComponent(lWishboneR, "Assets/Wishbone.obj");
	
	uWishboneR = new Actor();
	pos = GetModelMatrix() * glm::vec4(-0.4, 0.64 + (wishboneDist * lengthScale), 4.3, 1.0);
	uWishboneR->SetPosition(pos.x, pos.y, pos.z);
	uWishboneR->SetScale(-uWishboneLen * lengthScale, 1, 1);
	uWishboneR->SetRotation(glm::angleAxis(-glm::tan(y / x), glm::vec3(0, 0, 1)));
	new ModelComponent(uWishboneR, "Assets/Wishbone.obj");



	glm::vec3 tyreAttachment = glm::vec3(lWishboneLen * lengthScale, 0, 0);
	tyreL = new Actor();
	tyreL->SetPosition(lWishboneL->GetPosition() + tyreAttachment);
	tyreL->SetRotation(glm::angleAxis(-tyreCamber, glm::vec3(0, 0, 1)));
	new ModelComponent(tyreL, "Assets/tyre.obj");

	tyreR = new Actor();
	tyreR->SetPosition(lWishboneR->GetPosition() - tyreAttachment);
	glm::quat rotation = glm::angleAxis(tyreCamber, glm::vec3(0, 0, 1)) * glm::angleAxis(glm::pi<float>(), glm::vec3(0, 1, 0));
	tyreR->SetRotation(rotation);

	new ModelComponent(tyreR, "Assets/tyre.obj");
	//Store initial Nodes
	//....

	// Add Components to Car and other Entities
	ModelComponent* carBody = new ModelComponent(this, "Assets/CarBody.obj");
}

void Car::UpdateActor(float deltaTime)
{
}
