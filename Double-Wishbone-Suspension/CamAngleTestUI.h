#pragma once
#include "UIScreen.h"
class CamAngleTestUI : protected UIScreen
{
public:
	CamAngleTestUI(class Actor* followActor);

	void Update(float deltaTime)override;
private:
	class Actor* mFollowActor;
	glm::vec3 mPos;
};

