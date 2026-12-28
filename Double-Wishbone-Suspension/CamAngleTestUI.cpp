#include "CamAngleTestUI.h"
#include "Actor.h"
#include "imgui.h"
#include "glm/gtc/type_ptr.hpp"
CamAngleTestUI::CamAngleTestUI(Actor* followActor)
	:UIScreen()
{
	mFollowActor = followActor;
	mPos = followActor->GetPosition();
}

void CamAngleTestUI::Update(float deltaTime)
{
	if (ImGui::Begin("LookAt"))
	{
		ImGui::Text("Position");
		ImGui::DragFloat3("pos", glm::value_ptr(mPos), 1, -10, 10,"%.2f", ImGuiSliderFlags_AlwaysClamp);

		mFollowActor->SetPosition(mPos);
	}
	ImGui::End();
}
