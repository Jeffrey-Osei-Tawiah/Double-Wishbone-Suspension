#include "Car2D.h"
#include "glm/glm.hpp"

#include "Car.h"

Car2D::Car2D(Car* car)
    :UIScreen(), mCar(car)
{
}

void Car2D::Update(float deltaTime)
{
    UpdateSuspensionGeometry();
    ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(450, 300));
    if(ImGui::Begin("Suspension Data")) 
    {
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
        draw_list->PushClipRect(canvas_p0, canvas_p1, true);

        const float GRID_STEP = 64.0f;
        for (float x = fmodf(0, GRID_STEP); x < canvas_sz.x; x += GRID_STEP)
            draw_list->AddLine(ImVec2(canvas_p0.x + x, canvas_p0.y), ImVec2(canvas_p0.x + x, canvas_p1.y), IM_COL32(200, 200, 200, 40));
        for (float y = fmodf(0, GRID_STEP); y < canvas_sz.y; y += GRID_STEP)
            draw_list->AddLine(ImVec2(canvas_p0.x, canvas_p0.y + y), ImVec2(canvas_p1.x, canvas_p0.y + y), IM_COL32(200, 200, 200, 40));
        //for (int n = 0; n < points.Size; n += 2)
        //    draw_list->AddLine(ImVec2(origin.x + points[n].x, origin.y + points[n].y), ImVec2(origin.x + points[n + 1].x, origin.y + points[n + 1].y), IM_COL32(255, 255, 0, 255), 2.0f);
        draw_list->AddLine(lConfig.a1, lConfig.a2, IM_COL32(255, 255, 0, 255), 2.0f);
        draw_list->AddLine(lConfig.b1, lConfig.b2, IM_COL32(255, 255, 0, 255), 2.0f);
        draw_list->AddLine(rConfig.a1, rConfig.a2, IM_COL32(255, 255, 0, 255), 2.0f);
        draw_list->AddLine(rConfig.b1, rConfig.b2, IM_COL32(255, 255, 0, 255), 2.0f);

        // draw car body rect
        // ToDo: Use PolyLine instead of AddLine
        draw_list->AddLine(rConfig.a1, lConfig.a1, IM_COL32(255, 255, 255, 255), 4.0f);
        draw_list->AddLine(lConfig.a1, lConfig.b1, IM_COL32(255, 255, 255, 255), 4.0f);
        draw_list->AddLine(lConfig.b1, rConfig.b1, IM_COL32(255, 255, 255, 255), 4.0f);
        draw_list->AddLine(rConfig.b1, rConfig.a1, IM_COL32(255, 255, 255, 255), 4.0f);

        draw_list->AddConvexPolyFilled(&lTyreConfig.a1, 4, IM_COL32(0, 0, 0, 255));
        draw_list->AddConvexPolyFilled(&rTyreConfig.a1, 4, IM_COL32(0, 0, 0, 255));

        // Draw roll Axis
        draw_list->AddCircleFilled(rAxis, 3, IM_COL32(255, 0, 0, 255));

        draw_list->PopClipRect();
    }
    ImGui::End();
}

void Car2D::UpdateSuspensionGeometry()
{
    Car::SuspensionConfig lc, rc;
    lc = mCar->GetLeftSuspensionConfig();
    rc = mCar->GetRightSuspensionConfig();
    glm::vec2 rollAxis = mCar->GetRollAxis();
    float scale = 100.0f;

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

    lConfig.a1 = ImVec2(lc.a1.x, lc.a1.y);
    lConfig.a2 = ImVec2(lc.a2.x, lc.a2.y);
    lConfig.b1 = ImVec2(lc.b1.x, lc.b1.y);
    lConfig.b2 = ImVec2(lc.b2.x, lc.b2.y);

    rConfig.a1 = ImVec2(rc.a1.x, rc.a1.y);
    rConfig.a2 = ImVec2(rc.a2.x, rc.a2.y);
    rConfig.b1 = ImVec2(rc.b1.x, rc.b1.y);
    rConfig.b2 = ImVec2(rc.b2.x, rc.b2.y);

    lTyreConfig.a1 = ImVec2(lcTyre.a1.x, lcTyre.a1.y);
    lTyreConfig.a2 = ImVec2(lcTyre.a2.x, lcTyre.a2.y);
    lTyreConfig.b1 = ImVec2(lcTyre.b1.x, lcTyre.b1.y);
    lTyreConfig.b2 = ImVec2(lcTyre.b2.x, lcTyre.b2.y);

    rTyreConfig.a1 = ImVec2(rcTyre.a1.x, rcTyre.a1.y);
    rTyreConfig.a2 = ImVec2(rcTyre.a2.x, rcTyre.a2.y);
    rTyreConfig.b1 = ImVec2(rcTyre.b1.x, rcTyre.b1.y);
    rTyreConfig.b2 = ImVec2(rcTyre.b2.x, rcTyre.b2.y);

    rAxis = ImVec2(rollAxis.x, rollAxis.y);
}