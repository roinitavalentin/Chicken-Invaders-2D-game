#pragma once

#include <string>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"


namespace object2D
{

    // Create square with given bottom left corner, length and color
    Mesh* CreateSquare(const std::string& name, glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill = false);
    Mesh* CreateTriangle(const std::string& name, glm::vec3 corner, float sideLength, glm::vec3 color, bool fill);
    Mesh* CreateCutSquareVRight(
        const std::string& name,
        glm::vec3 corner,     // colțul stânga-jos
        float length,         // latura pătratului
        float notchDepth,     // cât de mult intră tăietura spre interior
        float notchHeight,    // înălțimea tăieturii (vârful triunghiului)
        glm::vec3 color,
        bool fill);

    Mesh* CreateBlockSolid(
        const std::string& name,
        glm::vec3 corner,
        float length,
        glm::vec3 color,
        bool fill);

    Mesh* CreateBumper(
        const std::string& name,
        glm::vec3 corner,
        float squareSize,
        glm::vec3 colorSquare,
        glm::vec3 colorSemicircle);

    Mesh* CreateCannon(
        const std::string& name,
        glm::vec3 corner,
        float width,
        float height,
        glm::vec3 colorBody,
        glm::vec3 colorPipe,
        glm::vec3 colorBase);

    Mesh* CreateMotor(
        const std::string& name,
        glm::vec3 corner,
        float width,
        float height,
        int numTriangles,      // câte triunghiuri în partea de jos
        float triangleDepth,   // cât de adânci sunt triunghiurile
        glm::vec3 color,
        bool fill);

    Mesh* CreateChicken(
        const std::string& name,
        glm::vec3 corner,
        float scale);

    Mesh* CreateEgg(
        const std::string& name,
        glm::vec3 corner,
        float radiusX,       // raza orizontală
        float radiusY,       // raza verticală
        glm::vec3 colorFill, // culoarea de umplere
        glm::vec3 colorEdge, // culoarea conturului
        bool fill);

    Mesh* CreateHeart(
        const std::string& name,
        glm::vec3 center,
        float size,
        glm::vec3 color,
        bool fill);

}
