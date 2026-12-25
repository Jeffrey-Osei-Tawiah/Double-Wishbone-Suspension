#include "GroundPlane.h"
#include "ModelComponent.h"

GroundPlane::GroundPlane(glm::vec3 position)
{
	this->SetPosition(position);
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			mPanels[i][j] = new Actor();
			glm::vec3 newPos = glm::vec3(0);


			newPos.x = position.x + (j - 1) * 10;
			newPos.z = position.z + (1 - i) * 10;

			mPanels[i][j]->SetPosition(newPos);
			ModelComponent* groundAsset = new ModelComponent(mPanels[i][j],"Assets/ground.obj");
		}
	}
}

void GroundPlane::UpdateBoundaries()
{

}

void GroundPlane::UpdateActor(float deltaTime)
{

}
