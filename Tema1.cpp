#include "lab_m1/Tema1/Tema1.h"
#include "lab_m1/Tema1/transform2D.h"
#include "lab_m1/Tema1/object2D.h"
#include <queue>

#include <vector>
#include <iostream>
#include "core/engine.h"

using namespace std;
using namespace m1;

Tema1::Tema1() {
    
}
Tema1::~Tema1() {}


void Tema1::Init()
{
    // === Setup camera 2D ===
    glm::ivec2 resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

    // === Setam grila 17x9 ===
    int rows = 17;
    int cols = 9;
    int cellStep = 50;   // dist dintre celule
    int offsetX = 380;   // mutam grila mai in dreapta; era 450 inainte
    int offsetY = 70;

    gridBlocks.resize(rows, std::vector<punct>(cols));

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            gridBlocks[i][j].x = offsetX + i * cellStep;
            gridBlocks[i][j].y = offsetY + j * cellStep;
        }
    }

    // === Cream patratul albastru ===
    Mesh* blueSquare = object2D::CreateSquare("blueSquare",
        glm::vec3(0, 0, 0), 30, glm::vec3(0, 0.75, 1), true);
    AddMeshToList(blueSquare);

    Mesh* darkBlueSquare = object2D::CreateSquare("darkBlueSquare",
        glm::vec3(0, 0, 0), 30, glm::vec3(0, 0.2f, 0.6f), true);
    AddMeshToList(darkBlueSquare);

    Mesh* redSquare = object2D::CreateSquare("redSquare", glm::vec3(0, 0, 0), 30, glm::vec3(1, 0, 0), true);
    AddMeshToList(redSquare);

    Mesh* greenSquare = object2D::CreateSquare("greenSquare", glm::vec3(0, 0, 0), 30, glm::vec3(0, 1, 0), true);
    AddMeshToList(greenSquare);
    
    Mesh* redOutline = object2D::CreateSquare("redOutline", glm::vec3(0, 0, 0), 120, glm::vec3(1, 0, 0), false);
    AddMeshToList(redOutline);


    Mesh* block1 = object2D::CreateSquare("block1", glm::vec3(0, 0, 0), 40, glm::vec3(0.8f, 0.8f, 0.8f), true);   // gri
    AddMeshToList(block1);

    Mesh* block2 = object2D::CreateSquare("block2", glm::vec3(0, 0, 0), 40, glm::vec3(0.2f, 0.2f, 0.2f), true);   // negru-gri
    AddMeshToList(block2);

    Mesh* block3 = object2D::CreateSquare("block3", glm::vec3(0, 0, 0), 40, glm::vec3(1, 0.4f, 0), true);         // portocaliu
    AddMeshToList(block3);

    Mesh* block4 = object2D::CreateSquare("block4", glm::vec3(0, 0, 0), 40, glm::vec3(0.6f, 0.6f, 0.6f), true);   // gri deschis
    AddMeshToList(block4);

    Mesh* blueOutline = object2D::CreateSquare("blueOutline", glm::vec3(0, 0, 0), 120, glm::vec3(0, 0, 1), false);
    AddMeshToList(blueOutline);

    // === Elemente verzi (bara de sus) ===
    Mesh* greenSquareTop = object2D::CreateSquare("greenSquareTop",
        glm::vec3(0, 0, 0), 40, glm::vec3(0, 1, 0), true);
    AddMeshToList(greenSquareTop);


    Mesh* greenVRight = object2D::CreateCutSquareVRight(
        "greenVRight",
        glm::vec3(0, 0, 0),
        40,      // dimensiunea patratului
        20,      // adancimea taieturii in interior
        40,      // inaltimea deschiderii triunghiului
        glm::vec3(0, 1, 0),
        true
    );
    AddMeshToList(greenVRight);

    //------------------------------------------------------------------

    Mesh* solidBlock = object2D::CreateBlockSolid("solidBlock",
        glm::vec3(1, 0, 0), 50, glm::vec3(0.6f, 0.6f, 0.6f), true);
    AddMeshToList(solidBlock);


    Mesh* bumper = object2D::CreateBumper(
        "bumper",
        glm::vec3(0, 0, 0),
        40,
        glm::vec3(0.7f, 0.7f, 0.7f),     // baza gri deschis
        glm::vec3(0.95f, 0.95f, 0.75f)); // semicercul crem
    AddMeshToList(bumper);


    Mesh* cannon = object2D::CreateCannon(
        "cannon",
        glm::vec3(0, 0, 0),
        40,      // latimea blocului
        120,     // inaltimea totala (3x1)
        glm::vec3(0.15f, 0.15f, 0.15f), // corpul - gri inchis
        glm::vec3(0.25f, 0.25f, 0.25f), // teava - putin mai deschis
        glm::vec3(0.9f, 0.9f, 0.9f));   // baza semicerc - gri deschis
    AddMeshToList(cannon);


    Mesh* motor = object2D::CreateMotor(
        "motor",
        glm::vec3(0, 0, 0),
        50,      // latime
        100,     // inaltime
        3,       // 3 triunghiuri in partea de jos
        15,      // adancimea triunghiurilor
        glm::vec3(1, 0.5f, 0),  // portocaliu
        true
    );
    AddMeshToList(motor);

	//------------------------------------------------------------------

    float screenWidth = (float)resolution.x;
    float screenHeight = (float)resolution.y;

    float leftPanelWidth = screenWidth / 4.0f;
    float cellHeight = screenHeight / 4.0f;

    for (int i = 0; i < 4; i++) {
        leftPanelCells.push_back({ 0, i * cellHeight, leftPanelWidth, cellHeight });
    }

    Mesh* chicken = object2D::CreateChicken("chicken", glm::vec3(0, 0, 0), 1.0f);
    AddMeshToList(chicken);

    float startX = 400;
    float startY = 600;
    float spacingX = 120;
    float spacingY = 120;

    for (int row = 0; row < 2; row++) {
        for (int col = 0; col < 5; col++) {
            enemies.push_back({ startX + col * spacingX, startY - row * spacingY, 20.0f, true });
        }
    }


    Mesh* egg = object2D::CreateEgg(
        "egg",
        glm::vec3(0, 0, 0),
        10.0f,   // latime
        15.0f,   // inaltime
        glm::vec3(1.0f, 1.0f, 1.0f),   // alb
        glm::vec3(1.0f, 0.9f, 0.4f),   // galben pal pentru contur
        true
    );
    AddMeshToList(egg);

    Mesh* heart = object2D::CreateHeart("heart", glm::vec3(0, 0, 0), 40, glm::vec3(1, 0, 0), true);
    AddMeshToList(heart);
}




void Tema1::FrameStart()
{
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    glViewport(0, 0, resolution.x, resolution.y);
}



void Tema1::Update(float deltaTimeSeconds)
{
    if (inEditorMode) {

        glDisable(GL_DEPTH_TEST);
        glm::ivec2 resolution = window->GetResolution();
        float screenHeight = (float)resolution.y;
        float screenWidth = (float)resolution.x;

        // === Chenarul mare care incadreaza tot ecranul ===
        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(0, 0);
        modelMatrix *= transform2D::Scale(screenWidth / 120.0f, screenHeight / 120.0f);
        RenderMesh2D(meshes["redOutline"], shaders["VertexColor"], modelMatrix);

        // === impartim partea din stanga in 4 chenare egale ===
        float leftPanelWidth = screenWidth / 4.0f;  // un sfert din ecran
        float cellHeight = screenHeight / 4.0f;     // 4 chenare egale

        for (int i = 0; i < 4; i++) {
            modelMatrix = glm::mat3(1);
            modelMatrix *= transform2D::Translate(0, i * cellHeight);
            modelMatrix *= transform2D::Scale(leftPanelWidth / 120.0f, cellHeight / 120.0f);
            RenderMesh2D(meshes["redOutline"], shaders["VertexColor"], modelMatrix);
        }



        // === Blocurile colorate (centrate in fiecare chenar) ===
        float blockSize = 80;
        float centerX = leftPanelWidth / 2 - blockSize / 2;

        for (int i = 0; i < 4; i++) {
            float centerY = (cellHeight * i) + (cellHeight / 2) - (blockSize / 2);

            modelMatrix = glm::mat3(1);
            modelMatrix *= transform2D::Translate(centerX, centerY);

            switch (i) {
            case 0: RenderMesh2D(meshes["bumper"], shaders["VertexColor"], modelMatrix); break;
            case 1: RenderMesh2D(meshes["motor"], shaders["VertexColor"], modelMatrix); break;
            case 2: RenderMesh2D(meshes["cannon"], shaders["VertexColor"], modelMatrix); break;
            case 3: RenderMesh2D(meshes["solidBlock"], shaders["VertexColor"], modelMatrix); break;
            }
        }


        // Grila 17x9 de patrate albastre
        int centerRow = gridBlocks.size() / 2;
        int centerCol = gridBlocks[0].size() / 2;

        for (int i = 0; i < gridBlocks.size(); i++) {
            for (int j = 0; j < gridBlocks[i].size(); j++) {
                modelMatrix = glm::mat3(1);
                modelMatrix *= transform2D::Translate(gridBlocks[i][j].x, gridBlocks[i][j].y);

                if (i == centerRow && j == centerCol) {
                    // patratul din centru — culoare mai inchisa
                    RenderMesh2D(meshes["darkBlueSquare"], shaders["VertexColor"], modelMatrix);
                }
                else {
                    // restul patratelor — culoarea normala
                    RenderMesh2D(meshes["blueSquare"], shaders["VertexColor"], modelMatrix);
                }
            }
        }

        float rows = 17;
        float cols = 9;
        float cellStep = 50;
        float gridWidth = rows * cellStep;
        float gridHeight = cols * cellStep;
        float offsetX = 375;
        float offsetY = 65;

        modelMatrix = glm::mat3(1);
        // un mic offset ca sa incadreze perfect grila
        modelMatrix *= transform2D::Translate(offsetX - 10, offsetY - 10);
        modelMatrix *= transform2D::Scale((gridWidth + 20) / 120.0f, (gridHeight + 20) / 120.0f);
        RenderMesh2D(meshes["blueOutline"], shaders["VertexColor"], modelMatrix);





        // === Bara de sus: patrate verzi + triunghi ===
        float squareSize = 60;
        float spacing = 30;
        float startX = 330;     // de unde incepe bara pe axa X
        float startY = 620;     // pozitia pe axa Y (in partea de sus)
        int numSquares = 10;    // cate patrate verzi sa fie

        // desenam patratele verzi
        for (int i = 0; i < availableBlocks; i++) {
            modelMatrix = glm::mat3(1);
            modelMatrix *= transform2D::Translate(startX + i * (squareSize + spacing), startY);
            RenderMesh2D(meshes["greenSquareTop"], shaders["VertexColor"], modelMatrix);
        }

        float x = startX + numSquares * (squareSize + spacing);  // dupa ultimul patrat verde
        float y = startY;

        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(x, y);
        if (isShipValid)
            RenderMesh2D(meshes["greenVRight"], shaders["VertexColor"], modelMatrix);
        else {
            // daca nava nu e valida, desenam o versiune rosie
            Mesh* redVRight = object2D::CreateCutSquareVRight(
                "redVRight",
                glm::vec3(0, 0, 0),
                40, 20, 40,
                glm::vec3(1, 0, 0),
                true
            );
            AddMeshToList(redVRight);
            RenderMesh2D(meshes["redVRight"], shaders["VertexColor"], modelMatrix);
        }

        //=========================================

        for (const auto& block : placedBlocks) {
            modelMatrix = glm::mat3(1);

            float drawX = gridBlocks[block.gridRow][block.gridCol].x + cellStep / 2 - 33;
            float drawY = gridBlocks[block.gridRow][block.gridCol].y + cellStep / 2 - 33;

            // Pentru motor: deseneaza mai jos pentru ca am salvat corpul, dar focul e vizual jos
            if (block.type == 1) {
                drawY -= 50; // coboara cu o celula pentru ca focul e jos
            }

            modelMatrix *= transform2D::Translate(drawX, drawY);

            switch (block.type) {
            case 0: RenderMesh2D(meshes["bumper"], shaders["VertexColor"], modelMatrix); break;
            case 1: RenderMesh2D(meshes["motor"], shaders["VertexColor"], modelMatrix); break;
            case 2: RenderMesh2D(meshes["cannon"], shaders["VertexColor"], modelMatrix); break;
            case 3: RenderMesh2D(meshes["solidBlock"], shaders["VertexColor"], modelMatrix); break;
            }
        }

        // in sectiunea de drag (la final in Update()):
        if (isDragging && selectedBlockType != -1) {
            modelMatrix = glm::mat3(1);
            // Centrare corecta in functie de tipul blocului
            float offsetX = (selectedBlockType == 3) ? 40 : 20; // solidBlock e mai mare
            float offsetY = 20;

            if (selectedBlockType == 2) offsetY = 60; // cannon e inalt (120)

            modelMatrix *= transform2D::Translate(mouseXWorld - offsetX, mouseYWorld - offsetY);

            switch (selectedBlockType) {
            case 0: RenderMesh2D(meshes["bumper"], shaders["VertexColor"], modelMatrix); break;
            case 1: RenderMesh2D(meshes["motor"], shaders["VertexColor"], modelMatrix); break;
            case 2: RenderMesh2D(meshes["cannon"], shaders["VertexColor"], modelMatrix); break;
            case 3: RenderMesh2D(meshes["solidBlock"], shaders["VertexColor"], modelMatrix); break;
            }
        }
	}
    else {
        // Logica pentru modul de joc (dupa lansare) va fi aici

        // === Efect Camera Shake ===
        if (shakeTime > 0) {
            shakeTime -= deltaTimeSeconds;

            // intensitatea scade treptat
            float currentIntensity = shakeIntensity * (shakeTime / shakeDuration);

            // mică deplasare random
            float offsetX = (rand() % 100 / 100.0f - 0.5f) * 2 * currentIntensity;
            float offsetY = (rand() % 100 / 100.0f - 0.5f) * 2 * currentIntensity;

            auto camera = GetSceneCamera();
            camera->SetPosition(glm::vec3(offsetX, offsetY, 50));
            camera->Update();
        }
        else {
            // revenim la poziția normală
            auto camera = GetSceneCamera();
            camera->SetPosition(glm::vec3(0, 0, 50));
            camera->Update();
        }

        if (moveLeft)
            player.x -= player.speed * deltaTimeSeconds;
        if (moveRight)
            player.x += player.speed * deltaTimeSeconds;
        if (moveUp)
            player.y += player.speed * deltaTimeSeconds;
        if (moveDown)
            player.y -= player.speed * deltaTimeSeconds;

        // limiteaza nava in ecran
        float minBlockX = 999999, maxBlockX = -999999;
        float minBlockY = 999999, maxBlockY = -999999;

        // Găsește extinderea navei
        for (auto& b : player.blocks) {
            float blockX = b.gridRow * 50;
            float blockY = b.gridCol * 50;

            if (blockX < minBlockX) minBlockX = blockX;
            if (blockX + 50 > maxBlockX) maxBlockX = blockX + 50;  // +50 pentru lățimea blocului
            if (blockY < minBlockY) minBlockY = blockY;
            if (blockY + 50 > maxBlockY) maxBlockY = blockY + 50;  // +50 pentru înălțimea blocului
        }

        // Calculează dimensiunile totale ale navei
        float shipWidth = maxBlockX - minBlockX;
        float shipHeight = maxBlockY - minBlockY;

        // Limitează poziția navei (ținând cont de offset-ul blocurilor)
        float screenWidth = (float)window->GetResolution().x;
        float screenHeight = (float)window->GetResolution().y;

        float minX = -minBlockX;  // compensează offset-ul cel mai din stânga
        float maxX = screenWidth - shipWidth - minBlockX;
        player.x = glm::clamp(player.x, minX, maxX);

        float minY = -minBlockY;  // compensează offset-ul cel mai de jos
        float maxY = screenHeight - shipHeight - minBlockY;
        player.y = glm::clamp(player.y, minY, maxY);

        glClearColor(0, 0, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT);

        // Desenam nava jucatorului pe baza block-urilor din player.blocks
        for (auto& b : player.blocks) {
            modelMatrix = glm::mat3(1);

            float drawX = player.x + (b.gridRow * 50);
            float drawY = player.y + (b.gridCol * 50);

            // Pentru motor: deseneaza mai jos
            if (b.type == 1) {
                drawY -= 50;
            }

            modelMatrix *= transform2D::Translate(drawX, drawY);

            switch (b.type) {
            case 0: RenderMesh2D(meshes["bumper"], shaders["VertexColor"], modelMatrix); break;
            case 1: RenderMesh2D(meshes["motor"], shaders["VertexColor"], modelMatrix); break;
            case 2: RenderMesh2D(meshes["cannon"], shaders["VertexColor"], modelMatrix); break;
            case 3: RenderMesh2D(meshes["solidBlock"], shaders["VertexColor"], modelMatrix); break;
            }
        }

		// === INAMICI ===
        // ----------------------------------------------------------------
        enemyShootTimer += deltaTimeSeconds;

        // fiecare 1.5 secunde — o gaina aleatorie trage un ou
        if (enemyShootTimer > 1.5f) {
            enemyShootTimer = 0;

            std::vector<Enemy*> aliveChickens;
            for (auto& e : enemies)
                if (e.alive)
                    aliveChickens.push_back(&e);

            // daca mai exista macar una vie, trage una aleator
            if (!aliveChickens.empty()) {
                Enemy* shooter = aliveChickens[rand() % aliveChickens.size()];

                // doar daca gaina mai e vie, trage
                if (shooter && shooter->alive) {
                    enemyBullets.push_back({
                        shooter->x + 40.0f,
                        shooter->y - 10.0f,
                        200.0f,
                        true
                        });
                }
            }
        }

        // === Gaini ===
        for (auto& e : enemies) {
            if (!e.alive) continue;
            float amplitude = 50.0f;      // cat de mult oscileaza
            float frequency = 2.0f;

            // miscare lenta in jos
            e.y -= e.speed * deltaTimeSeconds;
            e.oscillationTime += deltaTimeSeconds;
            e.x = e.baseX + amplitude * sin(frequency * e.oscillationTime);

            // desen
            modelMatrix = glm::mat3(1);
            modelMatrix *= transform2D::Translate(e.x, e.y);
            modelMatrix *= transform2D::Scale(0.8f, 0.8f);
            RenderMesh2D(meshes["chicken"], shaders["VertexColor"], modelMatrix);
        }



        // === PROIECTILE INAMICE (oua) ===
        for (auto& egg : enemyBullets) {
            if (!egg.active) continue;

            egg.y -= egg.speed * deltaTimeSeconds;

            // desenam oul (cerc alb)
            modelMatrix = glm::mat3(1);
            modelMatrix *= transform2D::Translate(egg.x, egg.y);
            modelMatrix *= transform2D::Scale(0.5f, 0.7f);
            RenderMesh2D(meshes["egg"], shaders["VertexColor"], modelMatrix);

            // daca iese din ecran, dezactivam
            if (egg.y < -20)
                egg.active = false;
        }
        enemyBullets.erase(
            std::remove_if(enemyBullets.begin(), enemyBullets.end(),
                [](const Egg& e) { return !e.active; }),
            enemyBullets.end()
        );



        for (int i = 0; i < bullets.size(); i++) {
            bullets[i].y += bullets[i].speed * deltaTimeSeconds;

            // desenam glontul
            modelMatrix = glm::mat3(1);
            modelMatrix *= transform2D::Translate(bullets[i].x, bullets[i].y);
            modelMatrix *= transform2D::Scale(0.3f, 0.6f);
            RenderMesh2D(meshes["redSquare"], shaders["VertexColor"], modelMatrix);
        }

        // === Coliziune glont->ou ===
        float enemyRadius = 40.0f; // aproximare pentru corpul gainii

        for (auto& bullet : bullets) {
            if (!bullet.active) continue;

            for (auto& e : enemies) {
                if (!e.alive) continue;

                float chickenCenterX = e.x + 40.0f;
                float chickenCenterY = e.y + 48.0f;

                float dx = bullet.x - chickenCenterX;
                float dy = bullet.y - chickenCenterY;
                float dist = sqrt(dx * dx + dy * dy);

                if (dist < enemyRadius) {
                    bullet.active = false;
                    e.alive = false;
                    score += 1;
                    std::cout << " Inamic distrus! +1 punct\n";
                    break;
                }
            }
        }

        bullets.erase(
            std::remove_if(bullets.begin(), bullets.end(),
                [](const Bullet& b) { return !b.active; }),
            bullets.end());

        // === Coliziune ou → nava ===
        float eggRadius = 10.0f;  // raza oului

        for (auto& egg : enemyBullets) {
            if (!egg.active) continue;

            // Verificam coliziunea cu fiecare bloc al navei
            for (auto& block : player.blocks) {
                // Calculam pozitia reala a blocului in joc
                float blockX = player.x + (block.gridRow * 50);
                float blockY = player.y + (block.gridCol * 50);

                // Dimensiunile aproximative ale blocurilor
                float blockWidth = 50.0f;
                float blockHeight = 50.0f;

                // Verificare coliziune cerc-dreptunghi
                // Gasim punctul cel mai apropiat din dreptunghi fata de centrul oului
                float closestX = glm::clamp(egg.x, blockX, blockX + blockWidth);
                float closestY = glm::clamp(egg.y, blockY, blockY + blockHeight);

                // Calculam distanta
                float dx = egg.x - closestX;
                float dy = egg.y - closestY;
                float dist = sqrt(dx * dx + dy * dy);

                if (dist < eggRadius) {
                    egg.active = false;

                    //Daca blocul e bumper, oul e absorbit si nu ia damage
                    if (block.type == 0) { // 0 = bumper
                        float bumperWidth = 50.0f;
                        float bumperHeight = 40.0f;   // partea dreptunghiulara
                        float radius = bumperWidth / 2.0f;

                        // centru semicercului (mijlocul blocului, sus)
                        float circleCenterX = blockX + bumperWidth / 2.0f;
                        float circleCenterY = blockY + bumperHeight;

                        // distanta ou semicerc
                        float dx2 = egg.x - circleCenterX;
                        float dy2 = egg.y - circleCenterY;
                        float distCircle = sqrt(dx2 * dx2 + dy2 * dy2);

                        // verificam daca oul e în dreptunghi sau n semicerc
                        bool hitRect = (dist < eggRadius);
                        bool hitSemi = (distCircle < radius + eggRadius && egg.y >= circleCenterY - radius);

                        if (hitRect || hitSemi) {
                            std::cout << "Bumperul a absorbit un ou!\n";
                            break;
                        }
                    }

                    // Altfel, e coliziune normala
                    playerLives--;

                    if (playerLives <= 0) {
                        std::cout << "Nava a fost distrusa! GAME OVER.\n";
                        inEditorMode = true;
                        availableBlocks = 10;
                        score = 0;
                        playerLives = 3; // resetez vietile
                        placedBlocks.clear();
                        enemies.clear();
                        bullets.clear();
                        enemyBullets.clear();
                        return;
                    }
                    else {
                        std::cout << "Ai pierdut o viata! Vieti ramase: " << playerLives << "\n";
                    }
                }
            }
        }

        // === Coliziune nava → gaini ===
        for (auto& e : enemies) {
            if (!e.alive) continue;

            // Centrul gainii (scalata 0.8)
            float chickenCenterX = e.x + 40.0f;
            float chickenCenterY = e.y + 48.0f;
            float chickenRadius = 40.0f;

            // Verificam coliziunea cu fiecare bloc al navei
            for (auto& block : player.blocks) {
                float blockX = player.x + (block.gridRow * 50);
                float blockY = player.y + (block.gridCol * 50);
                float blockCenterX = blockX + 25.0f;  // centrul blocului
                float blockCenterY = blockY + 25.0f;

                // Distanta intre centrul blocului si centrul gainii
                float dx = blockCenterX - chickenCenterX;
                float dy = blockCenterY - chickenCenterY;
                float dist = sqrt(dx * dx + dy * dy);

                // Coliziune detectata (raza bloc ~25 + raza gaina ~40)
                if (dist < 65.0f) {
                    std::cout << "Nava s-a ciocnit de o gaina! GAME OVER.\n";

                    inEditorMode = true;
                    availableBlocks = 10;
                    score = 0;
                    placedBlocks.clear();
                    player.blocks.clear();
                    enemies.clear();
                    bullets.clear();
                    enemyBullets.clear();
                    return;
                }
            }
        }

        float groundLevel = 30.0f;
        for (auto& e : enemies) {
            if (!e.alive) continue;
            if (e.y < groundLevel) {
                std::cout << " Gainile au ajuns jos! GAME OVER.\n";
                inEditorMode = true;
                availableBlocks = 10;

                score = 0;
                enemies.clear();
                bullets.clear();
                enemyBullets.clear();
                break;
            }
        }

        if (waveActive) {
            // Verifica daca toate gainile sunt moarte
            int aliveCount = 0;
            for (auto& e : enemies) {
                if (e.alive) aliveCount++;
            }

            if (aliveCount == 0) {
                std::cout << " VAL " << currentWave << " COMPLETAT!\n";
                waveActive = false;
                waveTimer = 0;
                currentWave++;

                if (currentWave > maxWaves) {
                    std::cout << " AI CASTIGAT! Toate valurile completate!\n";
                    inEditorMode = true;
                    availableBlocks = 10;

                    score = 0;
                    placedBlocks.clear();
                    player.blocks.clear();
                    enemies.clear();
                    bullets.clear();
                    enemyBullets.clear();
                    currentWave = 1;
                }
            }
        }

        // Daca valul nu e activ, numara pana la spawn-ul urmatorului
        if (!waveActive && !inEditorMode) {
            waveTimer += deltaTimeSeconds;

            if (waveTimer >= waveSpawnDelay) {
                SpawnWave(currentWave);
                waveTimer = 0;
            }
        }
        DrawScore(score, 20, window->GetResolution().y - 50);
        DrawLives(playerLives, window->GetResolution().x - 200, window->GetResolution().y - 50);


        }
}

void Tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    mouseY = window->GetResolution().y - mouseY;

    // === Verificam click pe butonul de START (triunghiul verde) ===
    float squareSize = 60;
    float spacing = 30;
    float startX = 330;
    float startY = 620;
    int numSquares = 10;

    // Pozitia triunghiului (ultimul element verde din bara)
    float xTri = startX + numSquares * (squareSize + spacing);
    float yTri = startY;
    float triWidth = 40;
    float triHeight = 40;

    if (button == 1) {
        if (mouseX >= xTri && mouseX <= xTri + triWidth &&
            mouseY >= yTri && mouseY <= yTri + triHeight)
        {
            std::cout << " Ai apasat butonul de START\n";

            // Actualizeaza validitatea navei
            isShipValid = ValidateShip();

            if (isShipValid) {
                std::cout << " Vehicul valid — lansare joc!\n";

                // ===Initializam nava jucatorului ===
                player.x = 350;   // centru pe orizontala
                player.y = -100;   // pozitionare jos
                player.blocks = placedBlocks;

                // Calculam viteza in functie de numarul de motoare
                int motorCount = 0;
                for (auto& b : player.blocks)
                    if (b.type == 1) motorCount++;

                player.speed = 300 + 300 * motorCount;

				currentWave = 1;
				SpawnWave(currentWave);
                // === Trecem in modul de joc ===
                inEditorMode = false;

                std::cout << " Gameplay start — viteza navei: " << player.speed << "\n";
            }
            else {
                std::cout << " Vehicul invalid — verifica constrangerile!\n";
            }

            return; // iesim din functie dupa apasarea butonului Start
        }
    }

    // ===Logica de editor — doar daca suntem in editor ===
    if (inEditorMode)
    {
        if (button == 1) {
            // Click pe panoul din stanga - selectare bloc
            for (int i = 0; i < leftPanelCells.size(); i++) {
                PanelCell c = leftPanelCells[i];
                if (mouseX >= c.x && mouseX <= c.x + c.width &&
                    mouseY >= c.y && mouseY <= c.y + c.height) {

                    selectedBlockType = i;
                    isDragging = true;
                    std::cout << "Ai selectat blocul " << i << std::endl;
                    return;
                }
            }
        }

        // Click dreapta - sterge bloc din grila
        if (button == 2) {
            for (int i = 0; i < placedBlocks.size(); i++) {
                float cellX = gridBlocks[placedBlocks[i].gridRow][placedBlocks[i].gridCol].x;
                float cellY = gridBlocks[placedBlocks[i].gridRow][placedBlocks[i].gridCol].y;

                if (mouseX >= cellX && mouseX <= cellX + 30 &&
                    mouseY >= cellY && mouseY <= cellY + 30) {

                    placedBlocks.erase(placedBlocks.begin() + i);
                    std::cout << "Bloc sters!" << std::endl;
                    availableBlocks++;  // returneaza un patrat verde

                    // actualizeaza validitatea
                    isShipValid = ValidateShip();
                    break;
                }
            }
        }
    }
}

void Tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    if (button == 1 && isDragging) {
        mouseY = window->GetResolution().y - mouseY;

        // Verifica daca mouse-ul e in grila
        int gridRow = -1, gridCol = -1;
        float cellStep = 50;
        float offsetX = 380;
        float offsetY = 70;

        for (int i = 0; i < gridBlocks.size(); i++) {
            for (int j = 0; j < gridBlocks[i].size(); j++) {
                float cellX = gridBlocks[i][j].x;
                float cellY = gridBlocks[i][j].y;

                if (mouseX >= cellX && mouseX <= cellX + 50 &&
                    mouseY >= cellY && mouseY <= cellY + 50) {
                    gridRow = i;
                    gridCol = j;
                    break;
                }
            }
            if (gridRow != -1) break;
        }

        // Ajustez celula pentru motor
        if (gridRow != -1 && gridCol != -1 && selectedBlockType == 1) {
            // Corpul solid e o celula MAI SUS
            if (gridCol + 1 < gridBlocks[0].size()) {
                gridCol += 1; // salvez corpul solid (deasupra focului)
            }
            else {
                // Daca e pe ultimul rand, nu poate plasa motorul
                std::cout << "Nu e spatiu pentru motor aici!\n";
                isDragging = false;
                selectedBlockType = -1;
                return;
            }
        }

        // Daca am gasit o celula valida, plaseaza blocul
        if (gridRow != -1 && gridCol != -1) {
            // Verifica daca celula e libera
            bool occupied = false;
            for (const auto& block : placedBlocks) {
                if (block.gridRow == gridRow && block.gridCol == gridCol) {
                    occupied = true;
                    break;
                }
            }

            if (!occupied && availableBlocks > 0) {
                placedBlocks.push_back({ selectedBlockType, gridRow, gridCol });
                availableBlocks--;
                std::cout << "Bloc plasat la (" << gridRow << ", " << gridCol << ")" << std::endl;
                isShipValid = ValidateShip();
            }
        }

        isDragging = false;
        selectedBlockType = -1;
    }
}

void Tema1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    mouseY = window->GetResolution().y - mouseY; // inversam axa Y
    mouseXWorld = mouseX;
    mouseYWorld = mouseY;
}


bool Tema1::IsShipConnected() {
    if (placedBlocks.empty()) return false;

    int n = gridBlocks.size();
    int m = gridBlocks[0].size();

    std::vector<std::vector<bool>> occupied(n, std::vector<bool>(m, false));
    for (auto& b : placedBlocks)
        occupied[b.gridRow][b.gridCol] = true;

    std::vector<std::vector<bool>> visited(n, std::vector<bool>(m, false));
    std::queue<std::pair<int, int>> q;

    q.push({ placedBlocks[0].gridRow, placedBlocks[0].gridCol });
    visited[placedBlocks[0].gridRow][placedBlocks[0].gridCol] = true;

    int connectedCount = 0;
    int dx[4] = { 1, -1, 0, 0 };
    int dy[4] = { 0, 0, 1, -1 };

    while (!q.empty()) {
        auto front = q.front();
        int r = front.first;
        int c = front.second;
        q.pop();
        connectedCount++;

        for (int k = 0; k < 4; k++) {
            int nr = r + dx[k];
            int nc = c + dy[k];
            if (nr >= 0 && nr < n && nc >= 0 && nc < m &&
                occupied[nr][nc] && !visited[nr][nc]) {
                visited[nr][nc] = true;
                q.push({ nr, nc });
            }
        }
    }

    return connectedCount == placedBlocks.size();
}


bool Tema1::ValidateShip() {
    //  Cel putin un bloc
    if (placedBlocks.empty()) {
        std::cout << " Vehiculul nu contine niciun bloc!\n";
        return false;
    }

    //  Maxim 10 blocuri
    if (placedBlocks.size() > 10) {
        std::cout << " Vehiculul are prea multe blocuri! (" << placedBlocks.size() << ")\n";
        return false;
    }

    // Trebuie sa fie conex
    if (!IsShipConnected()) {
        std::cout << " Vehiculul nu este conex!\n";
        return false;
    }

    // Cautam coordonatele speciale
    std::vector<std::pair<int, int>> bumpers, motors, cannons, solids;

    for (auto& b : placedBlocks) {
        if (b.type == 0) bumpers.push_back({ b.gridRow, b.gridCol });
        if (b.type == 1) motors.push_back({ b.gridRow, b.gridCol });
        if (b.type == 2) cannons.push_back({ b.gridRow, b.gridCol });
		if (b.type == 3) solids.push_back({ b.gridRow, b.gridCol });
    }

	//  Trebuie sa aiba cel putin un bloc solid
    if (solids.empty()) {
        std::cout << "Nava trebuie sa contina cel putin un bloc solid!\n";
        return false;
    }

    //  Trebuie sa aiba cel putin un tun pentru a porni jocul
    if (cannons.empty()) {
        std::cout << "Nava trebuie sa contina cel putin un tun pentru a putea incepe jocul!\n";
        return false;
    }

    // Niciun bloc sub motor
    if (!motors.empty()) {
        // Pentru fiecare motor, verifica daca exista blocuri sub el
        for (auto& motor : motors) {
            for (auto& b : placedBlocks) {
                // Verifica daca blocul b este sub motor (aceeasi coloana, rand mai jos)
                if (b.gridRow == motor.first && b.gridCol < motor.second) {
                    std::cout << "Bloc plasat sub motor!\n";
                    return false;
                }
            }
        }
    }

    //  Niciun bloc deasupra tunului
    if (!cannons.empty()) {
        // Pentru fiecare tun, verifica daca exista blocuri deasupra lui
        for (auto& cannon : cannons) {
            for (auto& b : placedBlocks) {
                // Verifica daca blocul b este deasupra tunului (aceeasi coloana, rand mai sus)
                if (b.gridRow == cannon.first && b.gridCol > cannon.second) {
                    std::cout << " Bloc plasat deasupra tunului!\n";
                    return false;
                }
            }
        }
    }

    //  Niciun bloc deasupra bumperului, pe 3 coloane
    if(!bumpers.empty()) {
        for (auto& bumper : bumpers) {
            for (auto& b : placedBlocks) {
                if (b.gridRow >= bumper.first - 1 && b.gridRow <= bumper.first + 1 &&
                    b.gridCol > bumper.second) {
                    std::cout << " Bloc plasat deasupra bumperului!\n";
                    return false;
                }
            }
        }
	}

    // Nici doi bumperi vecini
    for (int i = 0; i < bumpers.size(); i++) {
        for (int j = i + 1; j < bumpers.size(); j++) {
            int dr = abs(bumpers[i].first - bumpers[j].first);
            int dc = abs(bumpers[i].second - bumpers[j].second);
            if (dr + dc == 1) {
                std::cout << " Doi bumperi plasati vecini!\n";
                return false;
            }
        }
	}

    for (auto& bumper : bumpers) {
        for (auto& cannon : cannons) {
            int dr = abs(bumper.first - cannon.first);
            int dc = abs(bumper.second - cannon.second);
            if (dr == 1 && dc == 0) {
                std::cout << " Tun plasat prea aproape de un bumper (stânga/dreapta)!\n";
                return false;
            }
        }
    }

    std::cout << " Vehicul valid!\n";
    return true;
}

void Tema1::OnKeyPress(int key, int mods)
{
    if (!inEditorMode) {
        if (key == GLFW_KEY_A || key == GLFW_KEY_LEFT)
            moveLeft = true;
        if (key == GLFW_KEY_D || key == GLFW_KEY_RIGHT)
            moveRight = true;
        if (key == GLFW_KEY_W || key == GLFW_KEY_UP)
			moveUp = true;
		if (key == GLFW_KEY_S || key == GLFW_KEY_DOWN)
			moveDown = true;
        if (key == GLFW_KEY_SPACE) {
            // trage din toate tunurile
            for (auto& b : player.blocks) {
                if (b.type == 2) { // 2 = cannon
                    float bulletX = player.x + b.gridRow * 50 + 20;
                    float bulletY = player.y + b.gridCol * 50 + 120; // ies deasupra tunului
                    if (score >= 20) {
                        bullets.push_back({ bulletX - 10.0f, bulletY, 400.0f, true });
                        bullets.push_back({ bulletX + 10.0f, bulletY, 400.0f, true });
                    }
                    else {
                        bullets.push_back({ bulletX, bulletY, 400.0f, true });
                    }
                }
            }
        }
    }
}

void Tema1::OnKeyRelease(int key, int mods)
{
    if (!inEditorMode) {
        if (key == GLFW_KEY_A || key == GLFW_KEY_LEFT)
            moveLeft = false;
        if (key == GLFW_KEY_D || key == GLFW_KEY_RIGHT)
            moveRight = false;
		if (key == GLFW_KEY_W || key == GLFW_KEY_UP)
			moveUp = false;
		if (key == GLFW_KEY_S || key == GLFW_KEY_DOWN)
			moveDown = false;

    }
}

void Tema1::SpawnWave(int waveNumber)
{
    std::cout << " VAL " << waveNumber << " INCEPE!\n";

    enemies.clear();

    float startX = 200;  //prima coloana
    float startY = 800;  //inaltimea la care se spawneaza primul rand de gaini
    float spacingX = 120;// distantele dintre gaini
    float spacingY = 120;

    int rows = 4 + (waveNumber - 1) / 2; //cate randuri de gaini are valul
	int cols = 7;                        //cate gaini pe rand
    float speed = 20.0f + waveNumber * 5.0f;

    if (rows > 4) rows = 4;

    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            float posX = startX + col * spacingX;
            enemies.push_back({
                posX,                    // x
                startY - row * spacingY, // y
                speed,                   // speed
                true,                    // alive
                posX,                    // baseX - pozitia de pornire
                0.0f                     // oscillationTime - incepe de la 0
                });
        }
    }

    waveActive = true;
    shakeTime = shakeDuration;
    std::cout << "Gaini spawned: " << (rows * cols) << " | Viteza: " << speed << "\n";
}


void Tema1::DrawScore(int score, float x, float y)
{
    // === SCOR ===
    DrawTextPixel("SCOR:", x, y + 20, 15);

    float scoreTextWidth = GetTextWidth("SCOR:", 15);
    std::string scoreStr = std::to_string(score);
    float digitSpacing = 18;

    for (int i = 0; i < scoreStr.length(); i++) {
        int digit = scoreStr[i] - '0';
        DrawDigit(digit, x + scoreTextWidth + 10 + i * digitSpacing, y + 20, 15);
    }

    // === INAMICI RĂMAȘI ===
    int aliveEnemies = 0;
    for (auto& e : enemies)
        if (e.alive) aliveEnemies++;

    DrawTextPixel("INAMICI RAMASI:", x, y - 10, 15);

    float enemyTextWidth = GetTextWidth("INAMICI RAMASI:", 15);

    std::string enemyStr = std::to_string(aliveEnemies);
    for (int i = 0; i < enemyStr.length(); i++) {
        int digit = enemyStr[i] - '0';
        DrawDigit(digit, x + enemyTextWidth + 10 + i * digitSpacing, y - 10, 15);
    }
}

float Tema1::GetTextWidth(const std::string& text, float size)
{
    float letterSpacing = size * 0.8f;
    int visibleChars = 0;

    for (char c : text) {
        if (c != ' ') visibleChars++;
        else visibleChars++;  // conteaza si spatiile pentru latime
    }

    return visibleChars * letterSpacing;
}

void Tema1::DrawTextPixel(const std::string& text, float x, float y, float size)
{
    float letterSpacing = size * 0.8f;
    float currentX = x;

    for (int i = 0; i < text.length(); i++) {
        char c = text[i];
        if (c == ' ') {
            currentX += letterSpacing * 0.5f;  // spatiu mai mic
            continue;
        }
        DrawLetter(c, currentX, y, size);
        currentX += letterSpacing;
    }
}

void Tema1::DrawLetter(char c, float x, float y, float size)
{
    std::map<char, std::vector<std::vector<int>>> letters = {
        {'S', {{1,1,1},{1,0,0},{1,1,1},{0,0,1},{1,1,1}}},
        {'C', {{1,1,1},{1,0,0},{1,0,0},{1,0,0},{1,1,1}}},
        {'O', {{1,1,1},{1,0,1},{1,0,1},{1,0,1},{1,1,1}}},
        {'R', {{1,1,1},{1,0,1},{1,1,1},{1,0,1},{1,0,1}}},
        {'I', {{1,1,1},{0,1,0},{0,1,0},{0,1,0},{1,1,1}}},
        {'N', {{1,0,1},{1,1,1},{1,1,1},{1,1,1},{1,0,1}}},
        {'A', {{0,1,0},{1,0,1},{1,1,1},{1,0,1},{1,0,1}}},
        {'M', {{1,0,1},{1,1,1},{1,1,1},{1,0,1},{1,0,1}}},
        {'V', {{1,0,1},{1,0,1},{1,0,1},{0,1,0},{0,1,0}}},
        {'T', {{1,1,1},{0,1,0},{0,1,0},{0,1,0},{0,1,0}}},
        {'E', {{1,1,1},{1,0,0},{1,1,1},{1,0,0},{1,1,1}}},
        {':', {{0,0,0},{0,1,0},{0,0,0},{0,1,0},{0,0,0}}}
    };

    if (letters.find(c) == letters.end()) return;

    float pixelSize = size / 5.0f;
    auto pattern = letters[c];

    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 3; col++) {
            if (pattern[row][col]) {
                modelMatrix = glm::mat3(1);
                modelMatrix *= transform2D::Translate(
                    x + col * pixelSize,
                    y + (4 - row) * pixelSize
                );
                modelMatrix *= transform2D::Scale(pixelSize / 30.0f, pixelSize / 30.0f);
                RenderMesh2D(meshes["greenSquare"], shaders["VertexColor"], modelMatrix);
            }
        }
    }
}

void Tema1::DrawDigit(int digit, float x, float y, float size)
{
    bool patterns[10][5][3] = {
        // 0
        {{1,1,1}, {1,0,1}, {1,0,1}, {1,0,1}, {1,1,1}},
        // 1
        {{0,1,0}, {1,1,0}, {0,1,0}, {0,1,0}, {1,1,1}},
        // 2
        {{1,1,1}, {0,0,1}, {1,1,1}, {1,0,0}, {1,1,1}},
        // 3
        {{1,1,1}, {0,0,1}, {1,1,1}, {0,0,1}, {1,1,1}},
        // 4
        {{1,0,1}, {1,0,1}, {1,1,1}, {0,0,1}, {0,0,1}},
        // 5
        {{1,1,1}, {1,0,0}, {1,1,1}, {0,0,1}, {1,1,1}},
        // 6
        {{1,1,1}, {1,0,0}, {1,1,1}, {1,0,1}, {1,1,1}},
        // 7
        {{1,1,1}, {0,0,1}, {0,0,1}, {0,0,1}, {0,0,1}},
        // 8
        {{1,1,1}, {1,0,1}, {1,1,1}, {1,0,1}, {1,1,1}},
        // 9
        {{1,1,1}, {1,0,1}, {1,1,1}, {0,0,1}, {1,1,1}}
    };

    float pixelSize = size / 5.0f;

    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 3; col++) {
            if (patterns[digit][row][col]) {
                modelMatrix = glm::mat3(1);
                modelMatrix *= transform2D::Translate(
                    x + col * pixelSize,
                    y + (4 - row) * pixelSize
                );
                modelMatrix *= transform2D::Scale(pixelSize / 30.0f, pixelSize / 30.0f);
                RenderMesh2D(meshes["greenSquare"], shaders["VertexColor"], modelMatrix);
            }
        }
    }
}

void Tema1::DrawLives(int lives, float x, float y)
{
    DrawTextPixel("VIETI:", x, y, 15);
    float heartSpacing = 25.0f;

    for (int i = 0; i < lives; i++) {
        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(x + 100 + i * heartSpacing, y);
        modelMatrix *= transform2D::Scale(0.6f, 0.6f);
        RenderMesh2D(meshes["heart"], shaders["VertexColor"], modelMatrix);
    }
}
