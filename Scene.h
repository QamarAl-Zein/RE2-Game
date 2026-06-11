#pragma once
#include "GameObject.h"
#include "Ground.h"
#include <vector>
#include <GLM/glm.hpp>
#include <GLM/gtc/matrix_transform.hpp>
#include <GLM/gtc/type_ptr.hpp>


class Scene {
private:
    Ground* ground;

    std::vector<GameObject*> Parts;  // contain the 14 object (cubes)
    std::vector<glm::mat4> partMatrices;   // model matrix for each cube
    std::vector<GameObject*>RE4;
    std::vector<glm::mat4> RE4Matrices;
    std::vector<GameObject*>BedParts;
    std::vector<glm::mat4>BedMatrices;
    // Prison Bars
    GameObject* barTemplate;
    std::vector<glm::mat4> barMatrices;

    // pointers for direct access to objects

    GameObject* corridor_room_left_wall;
    GameObject* corridor_right_wall;
    GameObject* corridor_left_door;
    GameObject* corridor_right_door;
    GameObject* corridor_room_roof;
    GameObject* corridor_room_ground;
    GameObject* corridor_turn;
    GameObject* corridor_prison_wall;
    GameObject* corridor_prison_roof;
    GameObject* corridor_prison_ground;
    GameObject* room_prison_interior_wall;
    GameObject* room_prison_middle_eall;
    GameObject* room_left_door;
    GameObject* room_right_door;
    GameObject* box1, * box2, * box3;
    GameObject* portrait;
    GameObject* bed;
    GameObject* zombie;
    GameObject* topBarHead;
    GameObject* topBarFoot;
public:
    Scene();
    // نمرر مسارات الصور (Textures)
    void setupLevel();
    void initRE4();
    // نمرر مصفوفات العرض والإسقاط (View & Projection)
    void render(glm::mat4 view, glm::mat4 projection, glm::vec3  CameraPosition);

    // 1. هاد التابع بيلف على كل الأجسام ويشوف إذا خبطنا بواحد منهم
    bool checkAllCollisions(glm::vec3 nextPos);

    // 2. هاد التابع بياخد جسم واحد بس وبيحسب المسافة بينك وبينه
    bool isColliding(glm::vec3 nextPos, GameObject* obj);
};