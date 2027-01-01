#include "Car2D.h"
#include "glm/glm.hpp"

#include "Car.h"

Car2D::Car2D(Car* car)
    :UIScreen(), mCar(car), mBumpAmplitude(0), mDelay(0), mRollApplied(0), mBumpAnimEnabled(false), mSteeringEnabled(true),
    inputRoll(0), inputBump(0), inputWishboneDist(0), inputlWishboneLen(0), inputTyreCamber(0)
{
    Car::WishboneParameters p = mCar->GetWishboneParameters();
    mWishboneData.initialTyreCamber = glm::degrees(p.initialTyreCamber);
    mWishboneData.lWishboneLen = p.lWishboneLen;
    mWishboneData.uWishboneLen = p.uWishboneLen;
    mWishboneData.wishboneDist = p.wishboneDist;
    mWishboneData.tyreWishboneDist = p.tyreWishboneDist;

    inputWishboneDist = p.wishboneDist * 1000.0f;
    inputTyreCamber = mWishboneData.initialTyreCamber;
    inputlWishboneLen = p.lWishboneLen * 1000.0f;

    mRollAxis = mCar->GetRollAxis();
    inputRollHeight = mRollAxis.y;
}

void Car2D::Update(float deltaTime)
{
    UpdateSuspensionOutputs(deltaTime);
    ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(380, 400));
    if (ImGui::Begin("Suspension Data"), &isOpened)
    {
        if (ImGui::TreeNode("Suspension Configuration"))
        {
            ImGui::Text("Initial Tyre Camber: %.1f degrees", mWishboneData.initialTyreCamber);
            ImGui::Text("Lower Wishbone Length: %.2f mm", mWishboneData.lWishboneLen * 1000.0f);
            ImGui::Text("Upper Wishbone Length: %.2f mm", mWishboneData.uWishboneLen * 1000.0f);
            ImGui::Text("Distance between connectors on car: %.2f mm", mWishboneData.wishboneDist * 1000.0f);
            ImGui::Text("Distance between connectors on tyre: %.2f mm", mWishboneData.tyreWishboneDist * 1000.0f);

            ImGui::SeparatorText("Configure Wishbone");
            ImGui::PushItemWidth(100);
            ImGui::InputFloat("Tyre Camber", &inputTyreCamber);
            ImGui::InputFloat("Lower Wishbone Len", &inputlWishboneLen);
            ImGui::InputFloat("Wishbone Dist", &inputWishboneDist);
            ImGui::PopItemWidth();

            if (ImGui::Button("Configure"))
            {
                mCar->SetSuspensionConfig(inputWishboneDist, inputlWishboneLen, glm::radians(inputTyreCamber));
                Car::WishboneParameters p = mCar->GetWishboneParameters();
                mWishboneData.initialTyreCamber = inputTyreCamber;
                mWishboneData.lWishboneLen = p.lWishboneLen;
                mWishboneData.uWishboneLen = p.uWishboneLen;
                mWishboneData.wishboneDist = p.wishboneDist;
                mWishboneData.tyreWishboneDist = p.tyreWishboneDist;
            }

            ImGui::TreePop();
            ImGui::Spacing();
        }

        if (ImGui::TreeNode("Input"))
        {
            ImGui::Checkbox("Bump Animation", &mBumpAnimEnabled);
            mCar->EnableBumpAnimation(mBumpAnimEnabled); ImGui::SameLine(200);
            ImGui::Checkbox("Enable Steering", &mSteeringEnabled);
            mCar->EnableSteering(mSteeringEnabled);

            ImGui::PushItemWidth(50);
            ImGui::DragFloat("Apply Roll", &inputRoll, 0.1, -4.0f, 4, "%.2f", ImGuiSliderFlags_AlwaysClamp); ImGui::SameLine(200);
            ImGui::PopItemWidth();
            if (ImGui::Button("Apply##1"))
            {
                if (!(mSteeringEnabled || mBumpAnimEnabled))
                {
                    mCar->Roll(glm::radians(inputRoll));
                    mRollApplied = inputRoll;
                }
            }

            ImGui::PushItemWidth(50);
            ImGui::DragInt("Apply Bump", &inputBump, 1, -100, 100, "%3d cm", ImGuiSliderFlags_AlwaysClamp); ImGui::SameLine(200);
            ImGui::PopItemWidth();
            if (ImGui::Button("Apply##2"))
            {
                if (!(mSteeringEnabled || mBumpAnimEnabled))
                {
                    mCar->Bump(inputBump);
                    mBumpAmplitude = inputBump / 1000.0f;
                }
            }

            ImGui::PushItemWidth(100);
            ImGui::SliderFloat("Ride Height", &inputRollHeight, 0.3f, 1, "%.2f meters");

            ImGui::PopItemWidth();
            if (ImGui::Button("Set As Default##3"))
            {
                mCar->SetCurrentAsDefault();
            }

            ImGui::TreePop();
            ImGui::Spacing();
        }
        ImGui::Text("Bump Applied: %2d mm", (int)(mBumpAmplitude * 1000.0f)); ImGui::SameLine(200);
        ImGui::Text("Scrub: %.2f mm", (mScrub * 1000.0f));
        ImGui::Text("Roll Applied: %2d degrees", (int)mRollApplied);
        ImGui::Text("Right Camber: %.1f degrees", lTyreCamber); ImGui::SameLine(200);
        ImGui::Text("Left Camber: %.1f degrees", rTyreCamber);
        ImGui::Text("Roll Axis: (%.2f , %.2f)", mRollAxis.x, mRollAxis.y);

        ImVec2 canvas_p0 = ImGui::GetCursorScreenPos();      // ImDrawList API uses screen coordinates!
        ImVec2 canvas_sz = ImGui::GetContentRegionAvail();   // Resize canvas to what's available
        mCanvasSize = canvas_sz;
        if (canvas_sz.x < 50.0f) canvas_sz.x = 50.0f;
        if (canvas_sz.y < 50.0f) canvas_sz.y = 50.0f;
        ImVec2 canvas_p1 = ImVec2(canvas_p0.x + canvas_sz.x, canvas_p0.y + canvas_sz.y);

        // Draw border and background color
        ImGuiIO& io = ImGui::GetIO();
        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        draw_list->AddRectFilled(canvas_p0, canvas_p1, IM_COL32(50, 50, 50, 255));
        draw_list->AddRect(canvas_p0, canvas_p1, IM_COL32(255, 255, 255, 255));

        // Draw grid and suspension
        UpdateSuspensionGeometry();
        draw_list->PushClipRect(canvas_p0, canvas_p1, true);

        const float GRID_STEP = 64.0f;
        for (float x = fmodf(0, GRID_STEP); x < canvas_sz.x; x += GRID_STEP)
            draw_list->AddLine(ImVec2(canvas_p0.x + x, canvas_p0.y), ImVec2(canvas_p0.x + x, canvas_p1.y), IM_COL32(200, 200, 200, 40));
        for (float y = fmodf(0, GRID_STEP); y < canvas_sz.y; y += GRID_STEP)
            draw_list->AddLine(ImVec2(canvas_p0.x, canvas_p0.y + y), ImVec2(canvas_p1.x, canvas_p0.y + y), IM_COL32(200, 200, 200, 40));
        //for (int n = 0; n < points.Size; n += 2)
        //    draw_list->AddLine(ImVec2(origin.x + points[n].x, origin.y + points[n].y), ImVec2(origin.x + points[n + 1].x, origin.y + points[n + 1].y), IM_COL32(255, 255, 0, 255), 2.0f);
        draw_list->AddLine(lConfig.a1, lConfig.a2, IM_COL32(255, 255, 0, 255), 5.0f);
        draw_list->AddLine(lConfig.b1, lConfig.b2, IM_COL32(255, 255, 0, 255), 5.0f);
        draw_list->AddLine(rConfig.a1, rConfig.a2, IM_COL32(255, 255, 0, 255), 5.0f);
        draw_list->AddLine(rConfig.b1, rConfig.b2, IM_COL32(255, 255, 0, 255), 5.0f);

        // draw car body rect
        // ToDo: Use PolyLine instead of AddLine
        ImVec2 carRect[4] = { rConfig.a1, lConfig.a1, lConfig.b1, rConfig.b1};
        draw_list->AddPolyline(carRect, 4, IM_COL32(255, 255, 255, 255), ImDrawFlags_Closed, 5.0f);


        draw_list->AddConvexPolyFilled(&lTyreConfig.a1, 4, IM_COL32(0, 0, 0, 255));
        draw_list->AddConvexPolyFilled(&rTyreConfig.a1, 4, IM_COL32(0, 0, 0, 255));

        // Draw roll Axis & next possible roll axis
        draw_list->AddCircleFilled(mInputRollAxis, 4.0f, IM_COL32(0, 255, 0, 255));
        draw_list->AddCircleFilled(rAxis, 6, IM_COL32(255, 0, 0, 255));

        draw_list->PopClipRect();
    }
    ImGui::End();
}

void Car2D::UpdateSuspensionGeometry()
{
    ImVec2 canvas_p0 = ImGui::GetCursorScreenPos();
    Car::SuspensionConfig lc, rc;
    lc = mCar->GetLeftSuspensionConfig();
    rc = mCar->GetRightSuspensionConfig();
    glm::vec2 rollAxis = mCar->GetRollAxis();
    glm::vec2 nextRollAxis = glm::vec2(0, inputRollHeight);
    float scale = 80.0f;

    Car::SuspensionConfig lcTyre;
    Car::SuspensionConfig rcTyre;

    glm::vec2 tyreCenter = (lc.a2 + lc.b2) * 0.5f;
    glm::vec2 dir = glm::normalize(lc.b2 - lc.a2);
    float tyreRadius = 0.48f;
    float tyreWidth = 0.4f;
    lcTyre.a1 = glm::vec3(tyreCenter.x + (dir.x * tyreRadius), tyreCenter.y + (dir.y * tyreRadius), 0);
    lcTyre.a2 = glm::vec3(tyreCenter.x - (dir.x * tyreRadius), tyreCenter.y - (dir.y * tyreRadius), 0);
    lcTyre.b1 = lcTyre.a2 + glm::vec3(tyreWidth, 0, 0);
    lcTyre.b2 = lcTyre.a1 + glm::vec3(tyreWidth, 0, 0);

    tyreCenter = (rc.a2 + rc.b2) * 0.5f;
    dir = glm::normalize(rc.b2 - rc.a2);
    rcTyre.a1 = glm::vec3(tyreCenter.x + (dir.x * tyreRadius), tyreCenter.y + (dir.y * tyreRadius), 0);
    rcTyre.a2 = glm::vec3(tyreCenter.x - (dir.x * tyreRadius), tyreCenter.y - (dir.y * tyreRadius), 0);
    rcTyre.b1 = rcTyre.a2 - glm::vec3(tyreWidth, 0, 0);
    rcTyre.b2 = rcTyre.a1 - glm::vec3(tyreWidth, 0, 0);

    lc.a1 *= scale; lc.a1.y *= -1;
    lc.b1 *= scale; lc.b1.y *= -1;
    lc.a2 *= scale; lc.a2.y *= -1;
    lc.b2 *= scale; lc.b2.y *= -1;
    lc.a1 += glm::vec3(mCanvasSize.x / 2.0f, (mCanvasSize.y / 2.0f) + 100, 0);
    lc.b1 += glm::vec3(mCanvasSize.x / 2.0f, (mCanvasSize.y / 2.0f) + 100, 0);
    lc.a2 += glm::vec3(mCanvasSize.x / 2.0f, (mCanvasSize.y / 2.0f) + 100, 0);
    lc.b2 += glm::vec3(mCanvasSize.x / 2.0f, (mCanvasSize.y / 2.0f) + 100, 0);


    rc.a1 *= scale; rc.a1.y *= -1;
    rc.b1 *= scale; rc.b1.y *= -1;
    rc.a2 *= scale; rc.a2.y *= -1;
    rc.b2 *= scale; rc.b2.y *= -1;
    rc.a1 += glm::vec3(mCanvasSize.x / 2.0f, (mCanvasSize.y / 2.0f) + 100, 0);
    rc.b1 += glm::vec3(mCanvasSize.x / 2.0f, (mCanvasSize.y / 2.0f) + 100, 0);
    rc.a2 += glm::vec3(mCanvasSize.x / 2.0f, (mCanvasSize.y / 2.0f) + 100, 0);
    rc.b2 += glm::vec3(mCanvasSize.x / 2.0f, (mCanvasSize.y / 2.0f) + 100, 0);

    lcTyre.a1 *= scale; lcTyre.a1.y *= -1;
    lcTyre.b1 *= scale; lcTyre.b1.y *= -1;
    lcTyre.a2 *= scale; lcTyre.a2.y *= -1;
    lcTyre.b2 *= scale; lcTyre.b2.y *= -1;
    lcTyre.a1 += glm::vec3(mCanvasSize.x / 2.0f, (mCanvasSize.y / 2.0f) + 100, 0);
    lcTyre.b1 += glm::vec3(mCanvasSize.x / 2.0f, (mCanvasSize.y / 2.0f) + 100, 0);
    lcTyre.a2 += glm::vec3(mCanvasSize.x / 2.0f, (mCanvasSize.y / 2.0f) + 100, 0);
    lcTyre.b2 += glm::vec3(mCanvasSize.x / 2.0f, (mCanvasSize.y / 2.0f) + 100, 0);

    rcTyre.a1 *= scale; rcTyre.a1.y *= -1;
    rcTyre.b1 *= scale; rcTyre.b1.y *= -1;
    rcTyre.a2 *= scale; rcTyre.a2.y *= -1;
    rcTyre.b2 *= scale; rcTyre.b2.y *= -1;
    rcTyre.a1 += glm::vec3(mCanvasSize.x / 2.0f, (mCanvasSize.y / 2.0f) + 100, 0);
    rcTyre.b1 += glm::vec3(mCanvasSize.x / 2.0f, (mCanvasSize.y / 2.0f) + 100, 0);
    rcTyre.a2 += glm::vec3(mCanvasSize.x / 2.0f, (mCanvasSize.y / 2.0f) + 100, 0);
    rcTyre.b2 += glm::vec3(mCanvasSize.x / 2.0f, (mCanvasSize.y / 2.0f) + 100, 0);

    rollAxis *= scale; rollAxis.y *= -1;
    rollAxis += glm::vec2(mCanvasSize.x / 2.0f, (mCanvasSize.y / 2.0f) + 100);

    nextRollAxis *= scale; nextRollAxis *= -1;
    nextRollAxis += glm::vec2(mCanvasSize.x / 2.0f, (mCanvasSize.y / 2.0f) + 100);

    lConfig.a1 = ImVec2(lc.a1.x + canvas_p0.x, lc.a1.y + canvas_p0.y);
    lConfig.a2 = ImVec2(lc.a2.x + canvas_p0.x, lc.a2.y + canvas_p0.y);
    lConfig.b1 = ImVec2(lc.b1.x + canvas_p0.x, lc.b1.y + canvas_p0.y);
    lConfig.b2 = ImVec2(lc.b2.x + canvas_p0.x, lc.b2.y + canvas_p0.y);

    rConfig.a1 = ImVec2(rc.a1.x + canvas_p0.x, rc.a1.y + canvas_p0.y);
    rConfig.a2 = ImVec2(rc.a2.x + canvas_p0.x, rc.a2.y + canvas_p0.y);
    rConfig.b1 = ImVec2(rc.b1.x + canvas_p0.x, rc.b1.y + canvas_p0.y);
    rConfig.b2 = ImVec2(rc.b2.x + canvas_p0.x, rc.b2.y + canvas_p0.y);

    lTyreConfig.a1 = ImVec2(lcTyre.a1.x + canvas_p0.x, lcTyre.a1.y + canvas_p0.y);
    lTyreConfig.a2 = ImVec2(lcTyre.a2.x + canvas_p0.x, lcTyre.a2.y + canvas_p0.y);
    lTyreConfig.b1 = ImVec2(lcTyre.b1.x + canvas_p0.x, lcTyre.b1.y + canvas_p0.y);
    lTyreConfig.b2 = ImVec2(lcTyre.b2.x + canvas_p0.x, lcTyre.b2.y + canvas_p0.y);

    rTyreConfig.a1 = ImVec2(rcTyre.a1.x + canvas_p0.x, rcTyre.a1.y + canvas_p0.y);
    rTyreConfig.a2 = ImVec2(rcTyre.a2.x + canvas_p0.x, rcTyre.a2.y + canvas_p0.y);
    rTyreConfig.b1 = ImVec2(rcTyre.b1.x + canvas_p0.x, rcTyre.b1.y + canvas_p0.y);
    rTyreConfig.b2 = ImVec2(rcTyre.b2.x + canvas_p0.x, rcTyre.b2.y + canvas_p0.y);

    rAxis = ImVec2(rollAxis.x + canvas_p0.x, rollAxis.y + canvas_p0.y);
    mInputRollAxis = ImVec2(nextRollAxis.x + canvas_p0.x, nextRollAxis.y + canvas_p0.y);
}

void Car2D::UpdateSuspensionOutputs(float deltaTime)
{
    mDelay += deltaTime;

    if (mDelay >= 0.2)
    {
        mBumpAmplitude = mCar->GetBumpAmplitude();
        mScrub = mCar->GetScrub();
        lTyreCamber = glm::degrees(mCar->GetLeftTyreCamber());
        rTyreCamber = glm::degrees(mCar->GetRightTyreCamber());
        mRollApplied = glm::degrees(mCar->GetRollAngle());
        mRollAxis = mCar->GetRollAxis();
        mDelay = 0;
    }
}
