#include "Scene.h"
#include"Camera.h"
#include<iostream>
Scene::Scene() {
    ground = nullptr;
    barTemplate = nullptr;
    corridor_room_left_wall = nullptr;
    corridor_right_wall = nullptr;
    corridor_left_door = nullptr;
    corridor_right_door = nullptr;
    corridor_room_roof = nullptr;
    corridor_room_ground = nullptr;
    corridor_turn = nullptr;
    corridor_prison_wall = nullptr;
    corridor_prison_roof = nullptr;
    corridor_prison_ground = nullptr;
    room_prison_interior_wall = nullptr;
    room_prison_middle_eall = nullptr;
    room_left_door = nullptr;
    room_right_door = nullptr;
    box1 = nullptr;
    box2 = nullptr;
    box3 = nullptr;
    portrait = nullptr;
    bed = nullptr;
    zombie = nullptr;
    topBarFoot = nullptr;
    topBarHead = nullptr;
}

void Scene::setupLevel() {

    float wallY = 1.0f;
    //local function
    auto initPart = [&](GameObject*& obj, glm::vec3 pos, glm::vec3 scale, const char* texPath) {
        obj = new GameObject();
        obj->texture = obj->loadTexture(texPath);
        obj->position = pos;
        obj->scale = scale;
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, pos);
        model = glm::scale(model, scale);

        Parts.push_back(obj);
        partMatrices.push_back(model);
        };

    initPart(corridor_right_wall, glm::vec3(6.0f, wallY, 12.5f), glm::vec3(0.1f, 4.0f, 25.0f), "Wall.jpg");
    initPart(corridor_room_left_wall, glm::vec3(0.0f, wallY, 0.0f), glm::vec3(0.1f, 4.0f, 50.0f), "Wall.jpg");
    initPart(corridor_turn, glm::vec3(13.0f, wallY, 0.0f), glm::vec3(14.0f, 4.0f, 0.1f), "Wall.jpg");
    initPart(room_prison_interior_wall, glm::vec3(20.0f, wallY, -12.5f), glm::vec3(0.1f, 4.0f, 25.5f), "Wall.jpg");
    initPart(corridor_prison_wall, glm::vec3(10.0f, wallY, -25.0f), glm::vec3(20.0f, 4.0f, 0.1f), "Wall.jpg");

    initPart(corridor_room_ground, glm::vec3(3.0f, -1.0f, 0.0f), glm::vec3(6.1f, 0.1f, 50.0f), "Ground.png");
    initPart(corridor_room_roof, glm::vec3(3.0f, 3.0f, 0.0f), glm::vec3(6.1f, 0.1f, 50.0f), "Wall.jpg");
    initPart(corridor_prison_ground, glm::vec3(13.0f, -1.0f, -12.5f), glm::vec3(14.0f, 0.1f, 25.0f), "Ground.png");
    initPart(corridor_prison_roof, glm::vec3(13.0f, 3.0f, -12.5f), glm::vec3(13.9f, 0.1f, 25.0f), "Wall.jpg");

    initPart(room_prison_middle_eall, glm::vec3(10.0f, wallY, -16.5f), glm::vec3(0.1f, 4.0f, 17.0f), "Wall.jpg");

    initPart(corridor_left_door, glm::vec3(1.0f, wallY, 25.0f), glm::vec3(2.0f, 4.0f, 0.1f), "Door.jpg");
    initPart(corridor_right_door, glm::vec3(5.0f, wallY, 25.0f), glm::vec3(2.0f, 4.0f, 0.1f), "Door.jpg");

    initPart(room_left_door, glm::vec3(1.5f, wallY, -8.0f), glm::vec3(3.0f, 4.0f, 0.1f), "Wall.jpg");
    initPart(room_right_door, glm::vec3(8.5f, wallY, -8.0f), glm::vec3(3.0f, 4.0f, 0.1f), "Wall.jpg");

    //Prison Bars
    barTemplate = new GameObject();
    barTemplate->texture = barTemplate->loadTexture("Iron.jpeg");

    float startX = 10.0f;
    ;
    for (int i = 0; i < 30; i++) {
        // leave space for a door
        if (i >= 12 && i <= 16) continue;
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(startX + (i * 0.35f), wallY, -8.5f));
        model = glm::scale(model, glm::vec3(0.08f, 4.0f, 0.08f));
        barMatrices.push_back(model);
    }
    ground = new Ground();
    ground->gtexture = ground->loadTexture("Grass.jpeg");

}
void Scene::initRE4() {
    auto initExtra = [&](GameObject*& obj, glm::vec3 pos, glm::vec3 scale, const char* texPath) {
        obj = new GameObject();
        obj->texture = obj->loadTexture(texPath);
        obj->position = pos;
        obj->scale = scale;
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, pos);
        model = glm::scale(model, scale);
        RE4Matrices.push_back(model);
        RE4.push_back(obj);
        };
    initExtra(box1, glm::vec3(1.3f, -0.2f, -22.0f), glm::vec3(1.5f, 1.5f, 1.5f), "BloodiBox.png");
    initExtra(box2, glm::vec3(1.3f, 1.15f, -22.0f), glm::vec3(1.2f, 1.2f, 1.2f), "Crate.bmp");
    initExtra(box3, glm::vec3(2.65f, -0.35f, -22.0f), glm::vec3(1.2f, 1.2f, 1.2f), "Crate.bmp");
    initExtra(portrait, glm::vec3(9.81f, 1.0f, -16.5f), glm::vec3(0.05f, 3.0f, 3.0f), "Map.jpeg");

    auto initBed = [&](GameObject*& obj, glm::vec3 pos, glm::vec3 scale, const char* texPath) {
        obj = new GameObject();
        obj->texture = obj->loadTexture(texPath);
        obj->position = pos;
        obj->scale = scale;
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, pos);
        model = glm::scale(model, scale);
        BedMatrices.push_back(model);
        BedParts.push_back(obj);
        };
    initBed(bed, glm::vec3(19.0f, -0.15f, -18.95f), glm::vec3(1.5f, 0.05f, 7.0f), "Iron.jpeg");
    initBed(zombie, glm::vec3(19.0f, 0.025f, -18.95f), glm::vec3(1.5f, 0.3f, 7.0f), "BedCloth.jpg");

    barTemplate = new GameObject();
    barTemplate->texture = barTemplate->loadTexture("Iron.jpeg");

    float xbed = 19.0f;       // مركز السرير أو بدايته حسب الـ init
    float zbed = -18.95f;
    float bedwidth = 1.5f;    // العرض (X)
    float bedlength = 7.0f;   // الطول (Z)
    float groundLevel = -1.0f;
    float topLevel = 1.0f;
    float zombieY = 0.125f;

    float zHead = zbed + 3.5f;
    float zFoot = zbed - bedlength + 3.5f;

    int numcols = 8;
    float xStart = (19.0f - (1.5f / 2.0f)) + 0.025f; // سحبناه لجوا نتفة
    float xEnd = (19.0f + (1.5f / 2.0f)) - 0.025f; // سحبناه من الجهة التانية نتفة
    float spacing = (xEnd - xStart) / (numcols - 1);

    float currY;
    for (int i = 0; i < numcols; i++) {
        float xpos = xStart + (i * spacing);
        float currScaleY;
        if (i == 0 || i == numcols - 1) {
            currScaleY = topLevel - groundLevel; // 1.0 - (-1.0) = 2.0
            currY = (topLevel + groundLevel) / 2.0f; // 0.0
        }
        else {
            float barBottom = zombieY + 0.05f;
            currScaleY = topLevel - barBottom; // 1.0 - 0.175 = 0.825
            currY = (topLevel + barBottom) / 2.0f;
        }
        glm::mat4 mHead = glm::translate(glm::mat4(1.0f), glm::vec3(xpos, currY, zHead));
        mHead = glm::scale(mHead, glm::vec3(0.05f, currScaleY, 0.05f));

        glm::mat4 mFoot = glm::translate(glm::mat4(1.0f), glm::vec3(xpos, currY, zFoot));
        mFoot = glm::scale(mFoot, glm::vec3(0.05f, currScaleY, 0.05f));

        BedMatrices.push_back(mHead);
        BedMatrices.push_back(mFoot);

        BedParts.push_back(barTemplate);
        BedParts.push_back(barTemplate);
    }
}

void Scene::render(glm::mat4 view, glm::mat4 projection, glm::vec3  CameraPosition) {
    for (size_t i = 0; i < Parts.size(); ++i) {
        if (Parts[i]) {
            glBindTexture(GL_TEXTURE_2D, Parts[i]->texture);
            Parts[i]->drawObject(partMatrices[i], view, projection, CameraPosition);
        }
    }
    for (size_t i = 0; i < RE4.size(); i++) {
        if (RE4[i]) {
            glBindTexture(GL_TEXTURE_2D, RE4[i]->texture);
            RE4[i]->drawObject(RE4Matrices[i], view, projection, CameraPosition);
        }
    }
    //draw bars and make sure the matrix is not empty
    if (barTemplate && !barMatrices.empty()) {
        glBindTexture(GL_TEXTURE_2D, barTemplate->texture);
        for (const auto& matrix : barMatrices) {
            barTemplate->drawObject(matrix, view, projection, CameraPosition);
        }
    }
    for (size_t i = 0; i < BedParts.size(); i++) {
        if (BedParts[i]) {
            glBindTexture(GL_TEXTURE_2D, BedParts[i]->texture);
            BedParts[i]->drawObject(BedMatrices[i], view, projection, CameraPosition);
        }
    }
    if (ground) {
      
        ground->drawGround(view, projection);
    }

}
bool Scene::isColliding(glm::vec3 nextPos, GameObject* obj) {
    if (!obj) return false;

    float playerRadius = 0.3f;

    // حساب الحدود الدنيا والعليا للجسم (AABB)
    float minX = obj->position.x - (obj->scale.x / 2.0f) - playerRadius;
    float maxX = obj->position.x + (obj->scale.x / 2.0f) + playerRadius;
    float minZ = obj->position.z - (obj->scale.z / 2.0f) - playerRadius;
    float maxZ = obj->position.z + (obj->scale.z / 2.0f) + playerRadius;

    // إذا كان موقع الكاميرا الجديد داخل هاد المربع، معناها فيه اصطدام
    if (nextPos.x >= minX && nextPos.x <= maxX &&
        nextPos.z >= minZ && nextPos.z <= maxZ) {
        return true;
    }

    return false;
}
bool Scene::checkAllCollisions(glm::vec3 nextPos) {
    // 1. الجدران (Parts)
    for (auto& wall : Parts) {
        if (!wall || wall->scale.y < 0.5f) continue;
        if (isColliding(nextPos, wall)) return true;
    }

    // 2. أغراض RE4 (الأعمدة المفردة أو الصناديق)
    for (auto& item : RE4) {
        if (!item) continue;
        if (isColliding(nextPos, item)) return true;
    }

    // 3. السرير (BedParts)
    for (auto& bedPart : BedParts) {
        if (!bedPart) continue;
        if (isColliding(nextPos, bedPart)) return true;
    }

    // 4. أعمدة السجن (مصفوفة الـ Matrices)
    if (barTemplate) {
        for (const auto& modelMatrix : barMatrices) {
            // 1. استخراج الموقع من المصفوفة
            glm::vec3 currentBarPos = glm::vec3(modelMatrix[3]);

            // 2. صنع أوبجكت وهمي "متين" للتصادم
            GameObject tempBar;
            tempBar.position = currentBarPos;

            // 3. تضخيم العرض برمجياً (0.3f بدل 0.08) عشان يمسك الكاميرا
            tempBar.scale = glm::vec3(0.3f, 4.0f, 0.3f);

            // 4. الفحص
            if (isColliding(nextPos, &tempBar)) {
                return true; // إذا خبط بأي عمود، وقف الحركة
            }
        }
    }

    return false;
}