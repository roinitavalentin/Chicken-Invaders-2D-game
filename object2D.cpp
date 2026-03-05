#include "object2D.h"

#include <vector>

#include "core/engine.h"
#include "utils/gl_utils.h"


Mesh* object2D::CreateSquare(
    const std::string &name,
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(length, length, 0), color),
        VertexFormat(corner + glm::vec3(0, length, 0), color)
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3 };

    if (!fill) {
        square->SetDrawMode(GL_LINE_LOOP);
    } else {
        // Draw 2 triangles. Add the remaining 2 indices
        indices.push_back(0);
        indices.push_back(2);
    }

    square->InitFromData(vertices, indices);
    return square;
}

Mesh* object2D::CreateTriangle(
    const std::string& name,
    glm::vec3 corner,
    float sideLength,
    glm::vec3 color,
    bool fill)
{
    std::vector<VertexFormat> vertices;
    float h = sideLength * sqrt(3) / 2;

    vertices.push_back(VertexFormat(corner, color));
    vertices.push_back(VertexFormat(corner + glm::vec3(sideLength, 0, 0), color));
    vertices.push_back(VertexFormat(corner + glm::vec3(sideLength / 2, h, 0), color));

    Mesh* triangle = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2 };

    if (!fill)
        triangle->SetDrawMode(GL_LINE_LOOP);
    else
        triangle->SetDrawMode(GL_TRIANGLES);

    triangle->InitFromData(vertices, indices);
    return triangle;
}

Mesh* object2D::CreateCutSquareVRight(
    const std::string& name,
    glm::vec3 corner,     // colțul stânga-jos
    float length,         // latura pătratului
    float notchDepth,     // cât de mult intră tăietura spre interior
    float notchHeight,    // înălțimea tăieturii (vârful triunghiului)
    glm::vec3 color,
    bool fill)
{
    // Calcule pentru poziționarea tăieturii în centru
    float midY = length / 2.0f;
    float notchX = length - notchDepth; // poziția vârfului pe axa X

    // Vârfurile formei (originea e în colțul stânga-jos)
    std::vector<VertexFormat> vertices = {
        VertexFormat(corner + glm::vec3(0, 0, 0), color),             // v0 - stânga jos
        VertexFormat(corner + glm::vec3(length, 0, 0), color),        // v1 - dreapta jos (baza)
        VertexFormat(corner + glm::vec3(length, length, 0), color),   // v2 - dreapta sus (baza)
        VertexFormat(corner + glm::vec3(0, length, 0), color),        // v3 - stânga sus
        VertexFormat(corner + glm::vec3(notchX, midY, 0), color)      // v4 - vârful triunghiului (interior)
    };

    // Triangulare — pătratul cu triunghi lipsă
    std::vector<unsigned int> indices = {
        0, 1, 4,    // triunghi jos (de la colț la vârf)
        0, 4, 2,    // triunghi mare central
        0, 2, 3     // triunghi sus-stânga
    };

    Mesh* m = new Mesh(name);
    if (fill) {
        m->SetDrawMode(GL_TRIANGLES);
        m->InitFromData(vertices, indices);
    }
    else {
        // Contur pentru modul outline
        std::vector<unsigned int> outline = { 0, 1, 4, 2, 3, 0 };
        m->SetDrawMode(GL_LINE_STRIP);
        m->InitFromData(vertices, outline);
    }

    return m;
}


Mesh* object2D::CreateBlockSolid(
    const std::string& name,
    glm::vec3 corner,
    float length,
    glm::vec3 color,
    bool fill)
{
    // Pătrat simplu de tip „bloc solid”
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(length, length, 0), color),
        VertexFormat(corner + glm::vec3(0, length, 0), color)
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3 };

    if (!fill) {
        square->SetDrawMode(GL_LINE_LOOP);
    }
    else {
        indices.push_back(0);
        indices.push_back(2);
    }

    square->InitFromData(vertices, indices);
    return square;
}

Mesh* object2D::CreateBumper(
    const std::string& name,
    glm::vec3 corner,
    float squareSize,
    glm::vec3 colorSquare,
    glm::vec3 colorSemicircle)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;
    Mesh* bumper = new Mesh(name);

    // === Baza: pătrat ===
    vertices.push_back(VertexFormat(corner, colorSquare));
    vertices.push_back(VertexFormat(corner + glm::vec3(squareSize, 0, 0), colorSquare));
    vertices.push_back(VertexFormat(corner + glm::vec3(squareSize, squareSize, 0), colorSquare));
    vertices.push_back(VertexFormat(corner + glm::vec3(0, squareSize, 0), colorSquare));

    indices.insert(indices.end(), { 0, 1, 2, 3, 0, 2 });

    // === Semicercul deasupra ===
    int segments = 40;
    float radius = squareSize * 1.5f; // 3x1 – mai lat decât pătratul
    float centerX = corner.x + squareSize / 2.0f;
    float centerY = corner.y + squareSize;

    int startIndex = vertices.size();
    vertices.push_back(VertexFormat(glm::vec3(centerX, centerY, 0), colorSemicircle)); // centru semicerc

    for (int i = 0; i <= segments; i++) {
        float angle = glm::pi<float>() * i / segments;  // 0 -> π
        float x = centerX + radius * cos(angle);
        float y = centerY + radius * sin(angle);
        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), colorSemicircle));
    }

    for (int i = 0; i < segments; i++) {
        indices.push_back(startIndex);
        indices.push_back(startIndex + i + 1);
        indices.push_back(startIndex + i + 2);
    }

    bumper->InitFromData(vertices, indices);
    return bumper;
}


Mesh* object2D::CreateCannon(
    const std::string& name,
    glm::vec3 corner,
    float width,
    float height,
    glm::vec3 colorBody,
    glm::vec3 colorPipe,
    glm::vec3 colorBase)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    // === Dimensiuni generale ===
    float cellHeight = height / 3.0f;  // înălțimea unei celule

    // === Pătrat jos ===
    glm::vec3 squareCorner = corner;
    vertices.push_back(VertexFormat(squareCorner, colorBase));                                    // v0
    vertices.push_back(VertexFormat(squareCorner + glm::vec3(width, 0, 0), colorBase));           // v1
    vertices.push_back(VertexFormat(squareCorner + glm::vec3(width, cellHeight, 0), colorBase));  // v2
    vertices.push_back(VertexFormat(squareCorner + glm::vec3(0, cellHeight, 0), colorBase));      // v3

    indices.insert(indices.end(), { 0, 1, 2, 0, 2, 3 });

    // === Semicercul SUS (deasupra pătratului) ===
    int segments = 40;
    float radius = width / 2.0f;
    float centerX = corner.x + width / 2.0f;
    float centerY = corner.y + cellHeight;  // sus, la marginea superioară a pătratului

    int startSemi = vertices.size();
    vertices.push_back(VertexFormat(glm::vec3(centerX, centerY, 0), colorBase)); // centrul semicercului

    // Semicercul orientat în sus (de la 0 la π)
    for (int i = 0; i <= segments; i++) {
        float angle = glm::pi<float>() * i / segments;  // 0 -> π
        float x = centerX + radius * cos(angle);
        float y = centerY + radius * sin(angle);
        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), colorBase));
    }

    for (int i = 0; i < segments; i++) {
        indices.push_back(startSemi);
        indices.push_back(startSemi + i + 1);
        indices.push_back(startSemi + i + 2);
    }

    // === Corpul principal ===
    glm::vec3 bodyCorner = corner + glm::vec3(0, cellHeight, 0);
    unsigned int startBody = vertices.size();

    vertices.push_back(VertexFormat(bodyCorner, colorBody));                                    // jos-stânga
    vertices.push_back(VertexFormat(bodyCorner + glm::vec3(width, 0, 0), colorBody));           // jos-dreapta
    vertices.push_back(VertexFormat(bodyCorner + glm::vec3(width, cellHeight, 0), colorBody));  // sus-dreapta
    vertices.push_back(VertexFormat(bodyCorner + glm::vec3(0, cellHeight, 0), colorBody));      // sus-stânga

    indices.insert(indices.end(), {
        startBody, startBody + 1, startBody + 2,
        startBody, startBody + 2, startBody + 3
        });

    // === Țeava ===
    float pipeWidth = width * 0.5f;  // 50% din lățimea totală (2 linii din 1 coloană)
    float pipeOffsetX = (width - pipeWidth) / 2.0f;
    glm::vec3 pipeCorner = corner + glm::vec3(pipeOffsetX, 2 * cellHeight, 0);

    unsigned int startPipe = vertices.size();

    vertices.push_back(VertexFormat(pipeCorner, colorPipe));                                       // jos-stânga
    vertices.push_back(VertexFormat(pipeCorner + glm::vec3(pipeWidth, 0, 0), colorPipe));          // jos-dreapta
    vertices.push_back(VertexFormat(pipeCorner + glm::vec3(pipeWidth, cellHeight, 0), colorPipe)); // sus-dreapta
    vertices.push_back(VertexFormat(pipeCorner + glm::vec3(0, cellHeight, 0), colorPipe));         // sus-stânga

    indices.insert(indices.end(), {
        startPipe, startPipe + 1, startPipe + 2,
        startPipe, startPipe + 2, startPipe + 3
        });

    // === Finalizare ===
    Mesh* cannon = new Mesh(name);
    cannon->SetDrawMode(GL_TRIANGLES);
    cannon->InitFromData(vertices, indices);
    return cannon;
}


Mesh* object2D::CreateMotor(
    const std::string& name,
    glm::vec3 corner,
    float width,
    float height,
    int numTriangles,      // câte triunghiuri în partea de jos
    float triangleDepth,   // cât de adânci sunt triunghiurile
    glm::vec3 color,
    bool fill)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    // === Vârfuri de bază ===
    // Colțurile dreptunghiului (fără partea de jos)
    vertices.push_back(VertexFormat(corner + glm::vec3(0, triangleDepth, 0), color));      // v0 - stânga jos (după triunghiuri)
    vertices.push_back(VertexFormat(corner + glm::vec3(width, triangleDepth, 0), color));  // v1 - dreapta jos (după triunghiuri)
    vertices.push_back(VertexFormat(corner + glm::vec3(width, height, 0), color));         // v2 - dreapta sus
    vertices.push_back(VertexFormat(corner + glm::vec3(0, height, 0), color));             // v3 - stânga sus

    // === Generăm vârfurile pentru triunghiurile de jos ===
    float triangleWidth = width / numTriangles;
    int startZigzag = vertices.size();

    for (int i = 0; i <= numTriangles; i++) {
        float x = i * triangleWidth;

        // Punct pe linia de bază (sus, unde încep triunghiurile)
        vertices.push_back(VertexFormat(corner + glm::vec3(x, triangleDepth, 0), color));

        // Vârful triunghiului (jos, în zigzag)
        if (i < numTriangles) {
            float xMid = x + triangleWidth / 2.0f;
            vertices.push_back(VertexFormat(corner + glm::vec3(xMid, 0, 0), color));
        }
    }

    // === Triangulare corpul principal (dreptunghiul de sus) ===
    indices.insert(indices.end(), {
        0, 1, 2,
        0, 2, 3
        });

    // === Triangulare zigzag-ul de jos ===
    for (int i = 0; i < numTriangles; i++) {
        unsigned int baseLeft = startZigzag + i * 2;
        unsigned int peak = baseLeft + 1;
        unsigned int baseRight = baseLeft + 2;

        indices.insert(indices.end(), {
            baseLeft, peak, baseRight
            });
    }

    Mesh* flag = new Mesh(name);
    if (fill) {
        flag->SetDrawMode(GL_TRIANGLES);
    }
    else {
        flag->SetDrawMode(GL_LINE_LOOP);
    }
    flag->InitFromData(vertices, indices);

    return flag;
}



Mesh* object2D::CreateChicken(
    const std::string& name,
    glm::vec3 corner,
    float scale)  // factor de scalare pentru întreaga găină
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    glm::vec3 colorGray(0.7f, 0.7f, 0.7f);      // corp, aripi
    glm::vec3 colorBlue(0.2f, 0.5f, 1.0f);      // corp mijloc
    glm::vec3 colorOrange(1.0f, 0.6f, 0.0f);    // cioc, picioare
    glm::vec3 colorRed(0.9f, 0.1f, 0.1f);       // creastă
    glm::vec3 colorBlack(0.0f, 0.0f, 0.0f);     // ochi

    // === CAPUL ===
    float headRadius = 20 * scale;
    float headCenterX = 50 * scale;
    float headCenterY = 80 * scale;
    int segments = 30;

    int headStart = vertices.size();
    vertices.push_back(VertexFormat(corner + glm::vec3(headCenterX, headCenterY, 0), colorGray));

    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * glm::pi<float>() * i / segments;
        float x = headCenterX + headRadius * cos(angle);
        float y = headCenterY + headRadius * sin(angle);
        vertices.push_back(VertexFormat(corner + glm::vec3(x, y, 0), colorGray));
    }

    for (int i = 0; i < segments; i++) {
        indices.push_back(headStart);
        indices.push_back(headStart + i + 1);
        indices.push_back(headStart + i + 2);
    }

    // === OCHII ===
    float eyeRadius = 4 * scale;
    float eyeY = 88 * scale;

    // OCHIUL STÂNGA
    float eyeLeftX = 45 * scale;

    int eyeLeftStart = vertices.size();
    vertices.push_back(VertexFormat(corner + glm::vec3(eyeLeftX, eyeY, 0), colorBlack));

    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * glm::pi<float>() * i / segments;
        float x = eyeLeftX + eyeRadius * cos(angle);
        float y = eyeY + eyeRadius * sin(angle);
        vertices.push_back(VertexFormat(corner + glm::vec3(x, y, 0), colorBlack));
    }

    for (int i = 0; i < segments; i++) {
        indices.push_back(eyeLeftStart);
        indices.push_back(eyeLeftStart + i + 1);
        indices.push_back(eyeLeftStart + i + 2);
    }

    // OCHIUL DREAPTA
    float eyeRightX = 55 * scale;

    int eyeRightStart = vertices.size();
    vertices.push_back(VertexFormat(corner + glm::vec3(eyeRightX, eyeY, 0), colorBlack));

    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * glm::pi<float>() * i / segments;
        float x = eyeRightX + eyeRadius * cos(angle);
        float y = eyeY + eyeRadius * sin(angle);
        vertices.push_back(VertexFormat(corner + glm::vec3(x, y, 0), colorBlack));
    }

    for (int i = 0; i < segments; i++) {
        indices.push_back(eyeRightStart);
        indices.push_back(eyeRightStart + i + 1);
        indices.push_back(eyeRightStart + i + 2);
    }

    // === CIOCUL ===
    unsigned int beakStart = vertices.size();
    vertices.push_back(VertexFormat(corner + glm::vec3(55 * scale, 85 * scale, 0), colorOrange));  // stânga
    vertices.push_back(VertexFormat(corner + glm::vec3(55 * scale, 75 * scale, 0), colorOrange));  // jos
    vertices.push_back(VertexFormat(corner + glm::vec3(70 * scale, 80 * scale, 0), colorOrange));  // vârf
    indices.insert(indices.end(), { beakStart, beakStart + 1, beakStart + 2 });

    // === CREASTA ===
    unsigned int crestStart = vertices.size();
    // Triunghi 1
    vertices.push_back(VertexFormat(corner + glm::vec3(45 * scale, 95 * scale, 0), colorRed));
    vertices.push_back(VertexFormat(corner + glm::vec3(50 * scale, 105 * scale, 0), colorRed));
    vertices.push_back(VertexFormat(corner + glm::vec3(55 * scale, 95 * scale, 0), colorRed));
    indices.insert(indices.end(), { crestStart, crestStart + 1, crestStart + 2 });

    // Triunghi 2
    unsigned int crest2Start = vertices.size();
    vertices.push_back(VertexFormat(corner + glm::vec3(52 * scale, 95 * scale, 0), colorRed));
    vertices.push_back(VertexFormat(corner + glm::vec3(58 * scale, 105 * scale, 0), colorRed));
    vertices.push_back(VertexFormat(corner + glm::vec3(62 * scale, 95 * scale, 0), colorRed));
    indices.insert(indices.end(), { crest2Start, crest2Start + 1, crest2Start + 2 });

    // === CORPUL ===
    unsigned int bodyStart = vertices.size();
    float bodyWidth = 35 * scale;
    float bodyHeight = 30 * scale;
    float bodyX = 32 * scale;
    float bodyY = 35 * scale;

    vertices.push_back(VertexFormat(corner + glm::vec3(bodyX, bodyY, 0), colorBlue));
    vertices.push_back(VertexFormat(corner + glm::vec3(bodyX + bodyWidth, bodyY, 0), colorBlue));
    vertices.push_back(VertexFormat(corner + glm::vec3(bodyX + bodyWidth, bodyY + bodyHeight, 0), colorBlue));
    vertices.push_back(VertexFormat(corner + glm::vec3(bodyX, bodyY + bodyHeight, 0), colorBlue));
    indices.insert(indices.end(), { bodyStart, bodyStart + 1, bodyStart + 2, bodyStart, bodyStart + 2, bodyStart + 3 });

    // === ARIPA STÂNGA ===
    unsigned int wingLStart = vertices.size();
    vertices.push_back(VertexFormat(corner + glm::vec3(32 * scale, 65 * scale, 0), colorGray));  // vârf sus
    vertices.push_back(VertexFormat(corner + glm::vec3(32 * scale, 35 * scale, 0), colorGray));  // jos
    vertices.push_back(VertexFormat(corner + glm::vec3(10 * scale, 40 * scale, 0), colorGray));  // stânga
    indices.insert(indices.end(), { wingLStart, wingLStart + 1, wingLStart + 2 });

    // === ARIPA DREAPTA ===
    unsigned int wingRStart = vertices.size();
    vertices.push_back(VertexFormat(corner + glm::vec3(67 * scale, 65 * scale, 0), colorGray));  // vârf sus
    vertices.push_back(VertexFormat(corner + glm::vec3(67 * scale, 35 * scale, 0), colorGray));  // jos
    vertices.push_back(VertexFormat(corner + glm::vec3(90 * scale, 40 * scale, 0), colorGray));  // dreapta
    indices.insert(indices.end(), { wingRStart, wingRStart + 1, wingRStart + 2 });

    // === PICIOR STÂNGA ===
    unsigned int footLStart = vertices.size();
    vertices.push_back(VertexFormat(corner + glm::vec3(38 * scale, 35 * scale, 0), colorOrange));  // sus
    vertices.push_back(VertexFormat(corner + glm::vec3(32 * scale, 10 * scale, 0), colorOrange));  // jos stânga
    vertices.push_back(VertexFormat(corner + glm::vec3(44 * scale, 10 * scale, 0), colorOrange));  // jos dreapta
    indices.insert(indices.end(), { footLStart, footLStart + 1, footLStart + 2 });

    // === PICIOR DREAPTA ===
    unsigned int footRStart = vertices.size();
    vertices.push_back(VertexFormat(corner + glm::vec3(56 * scale, 35 * scale, 0), colorOrange));  // sus
    vertices.push_back(VertexFormat(corner + glm::vec3(50 * scale, 10 * scale, 0), colorOrange));  // jos stânga
    vertices.push_back(VertexFormat(corner + glm::vec3(62 * scale, 10 * scale, 0), colorOrange));  // jos dreapta
    indices.insert(indices.end(), { footRStart, footRStart + 1, footRStart + 2 });

    // === FINALIZARE ===
    Mesh* chicken = new Mesh(name);
    chicken->SetDrawMode(GL_TRIANGLES);
    chicken->InitFromData(vertices, indices);
    return chicken;
}

Mesh* object2D::CreateEgg(
    const std::string& name,
    glm::vec3 corner,
    float radiusX,       // raza orizontală
    float radiusY,       // raza verticală
    glm::vec3 colorFill, // culoarea de umplere
    glm::vec3 colorEdge, // culoarea conturului
    bool fill)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    int segments = 40;
    int centerIndex = 0;
    vertices.push_back(VertexFormat(corner, colorFill));

    for (int i = 0; i <= segments; i++) {
        float angle = 2 * glm::pi<float>() * i / segments;

        // forma usor deformata pentru a semana cu un ou
        float deform = 1.0f - 0.2f * sin(angle);  // aplatizare jos
        float x = radiusX * cos(angle);
        float y = radiusY * sin(angle) * deform;

        vertices.push_back(VertexFormat(corner + glm::vec3(x, y, 0), colorFill));
    }

    // umplere
    for (int i = 0; i < segments; i++) {
        indices.push_back(centerIndex);
        indices.push_back(i + 1);
        indices.push_back(i + 2);
    }

    // contur (galben)
    if (!fill) {
        for (int i = 1; i <= segments; i++)
            indices.push_back(i);
        Mesh* egg = new Mesh(name);
        egg->SetDrawMode(GL_LINE_LOOP);
        egg->InitFromData(vertices, indices);
        return egg;
    }

    Mesh* egg = new Mesh(name);
    egg->SetDrawMode(GL_TRIANGLES);
    egg->InitFromData(vertices, indices);
    return egg;
}

Mesh* object2D::CreateHeart(
    const std::string& name,
    glm::vec3 corner,
    float size,
    glm::vec3 color,
    bool fill)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    float centerX = size / 2.0f;
    float centerY = size / 2.0f;

    // Centrul inimii
    int centerIdx = vertices.size();
    vertices.push_back(VertexFormat(corner + glm::vec3(centerX, centerY, 0), color));

    // Generăm punctele pe conturul inimii folosind ecuația parametrică
    int segments = 100;  // multe segmente pentru formă netedă

    for (int i = 0; i <= segments; i++) {
        float t = 2.0f * glm::pi<float>() * i / segments;

        // Ecuația parametrică a inimii
        // x = 16 * sin^3(t)
        // y = 13 * cos(t) - 5 * cos(2t) - 2 * cos(3t) - cos(4t)
        float sinT = sin(t);
        float cosT = cos(t);

        float x = 16.0f * sinT * sinT * sinT;
        float y = 13.0f * cosT - 5.0f * cos(2.0f * t) - 2.0f * cos(3.0f * t) - cos(4.0f * t);

        // Scalare și translatare
        float scale = size / 35.0f;  // scalează pentru a se potrivi în dimensiunea dorită
        x = centerX + x * scale;
        y = centerY + y * scale;

        vertices.push_back(VertexFormat(corner + glm::vec3(x, y, 0), color));
    }

    // Triangulare - conectăm centrul cu fiecare pereche de puncte consecutive
    for (int i = 0; i < segments; i++) {
        indices.push_back(centerIdx);
        indices.push_back(centerIdx + i + 1);
        indices.push_back(centerIdx + i + 2);
    }

    Mesh* heart = new Mesh(name);
    if (fill) {
        heart->SetDrawMode(GL_TRIANGLES);
    }
    else {
        heart->SetDrawMode(GL_LINE_LOOP);
    }
    heart->InitFromData(vertices, indices);

    return heart;
}