#pragma once

#include "components/simple_scene.h"
#include <iostream>
#include <vector>


namespace m1
{

    struct punct
    {
        int x;
        int y;
    };


    class Tema1 : public gfxc::SimpleScene
    {
    public:
        Tema1();
        ~Tema1();
        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void SpawnWave(int waveNumber);
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
		void OnKeyPress(int key, int mods) override;
		void OnKeyRelease(int key, int mods) override;
        bool ValidateShip();
        bool IsShipConnected();
        void DrawScore(int score, float x, float y);
        void DrawDigit(int digit, float x, float y, float size);
        void DrawLetter(char c, float x, float y, float size);
        void DrawTextPixel(const std::string& text, float x, float y, float size);
        float GetTextWidth(const std::string& text, float size);
        void DrawLives(int lives, float x, float y);


    protected:

        struct PlacedBlock {
			int type;      // tipul blocului (0-3) 0 - bumper 1 - motor 2 - cannon 3 - block
            int gridRow;   // pozitia în grila
            int gridCol;
        };
        std::vector<PlacedBlock> placedBlocks;


        struct PanelCell {
            float x, y;
            float width, height;
        };

        struct PlayerShip {
            float x, y; // pozitia navei in joc
            std::vector<PlacedBlock> blocks; // copierea din placedBlocks
            float speed;
        };
        PlayerShip player;


        struct Bullet {
            float x, y;
            float speed;
            bool active;
        };

        std::vector<Bullet> bullets;


        struct Enemy {
            float x, y;
            float speed;
            bool alive;
            float baseX;        // pozitia X de baza (centrul oscilatiei)
            float oscillationTime;  // timp pentru calculul sinusului
        };
        std::vector<Enemy> enemies;


        struct Egg {
            float x, y;
            float speed;
            bool active;
        };

        std::vector<Egg> enemyBullets;
        float enemyShootTimer = 0; // cronometru pentru trageri


        int selectedBlockType = -1;   // -1 = nimic selectat
        bool isDragging = false;      // dacă ținem click stânga apăsat
        std::vector<PanelCell> leftPanelCells;  // chenarele roșii din stânga


        float mouseXWorld = 0;        // coordonata mouse-ului (actualizată la mișcare)
        float mouseYWorld = 0;
        int availableBlocks = 10;  // câte pătrate verzi sunt disponibile la început
        bool isShipValid = false;
        bool inEditorMode = true;   // inițial suntem în editor

        bool moveLeft = false;
        bool moveRight = false;
		bool moveUp = false;
		bool moveDown = false;

        int currentWave = 1;
        int maxWaves = 5;
        bool waveActive = false;
        float waveSpawnDelay = 2.0f;  // delay între valuri
        float waveTimer = 0.0f;
        float shakeTime = 0.0f;
        float shakeDuration = 0.4f;
        float shakeIntensity = 20.0f;

        int score = 0;
        int playerLives = 3;

        glm::mat3 modelMatrix;
        std::vector<std::vector<punct>> gridBlocks;

    };
}
