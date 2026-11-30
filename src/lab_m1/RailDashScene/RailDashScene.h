#pragma once

#include "components/simple_scene.h"
#include "Camera.h"
#include "Entity.h"
#include "train/Wagon.h"
#include "train/Locomotive.h"
#include "level/Level.h"
#include "components/text_renderer.h"

namespace m1
{
    class RailDashScene : public gfxc::SimpleScene
    {
     public:
        RailDashScene();
        ~RailDashScene();

        void Init() override;
		
     private:
        void prepareMeshesAndLevel();
		void prepareEntities();

        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

		void updateTrain(float deltaTimeSeconds);

        void RenderEntity(const Entity* entity);
        void renderLevel();
        void renderTrain();
        std::string getStringOfResource(Resource res);
        const glm::vec3& getColorOfResource(Resource res);
        void renderHUD();
        void renderStations();
        void render();

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

     protected:
        Camera* camera;
        Level level;

        Entity* grass;
		Entity* water;
		Entity* mountain;
        Entity* rails;
        
        Entity* mainStation;
		Entity* woodStation;
		Entity* goldStation;
		Entity* rubyStation;

        InterpolationState locomotiveState;
		InterpolationState wagonState;

        Locomotive* locomotive;
        Wagon* wagon;

        bool gameStarted;

        gfxc::TextRenderer* HUDRenderer;
        bool roundActive;
        float timeLeft;
        bool gameOver;
        std::vector<Resource> resourcesToTake;
        size_t currentResourceIdx;
        float woodCooldown;
        float goldCooldown;
        float rubyCooldown;
    };
}   // namespace m1
