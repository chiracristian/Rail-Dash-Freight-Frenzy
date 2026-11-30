#include "RailDashScene.h"

#include <vector>
#include <string>
#include <iostream>
#include <numbers>
#include <ctime>

#include "shapes/BasicShape.h"
#include "shapes/TrainPart.h"

constexpr LightingData GRASS_LIGHTING = { 0.8f, 0.5f, 2 };
constexpr LightingData ALUMINIUM_LIGHTING = { 0.3f, 0.9f, 128 };
constexpr LightingData WATER_LIGHTING = { 0.4f, 1.f, 256 };
constexpr LightingData ROCK_LIGHTING = { 0.7f, 0.5f, 8 };

using namespace m1;

constexpr float DEFAULT_FOV = std::numbers::pi / 3.f;
constexpr float CAMERA_MOVEMENT_SENSITIVITY = 0.001f;
constexpr glm::vec3 BACKGROUND_COLOR = { 0.f, 1.f, 1.f };
constexpr float TEXT_SIZE = 30.f;
constexpr glm::vec3 NEUTRAL_TEXT_COLOR = { 1.f, 1.f, 1.f };
constexpr glm::vec3 GAME_OVER_TEXT_COLOR = { 1.f, 0.f, 0.f };

constexpr float STATION_HEIGHT = 4.f * TRAIN_PART_HEIGHT;
constexpr glm::vec3 MAIN_STATION_COLOR = { 0.3f, 0.f, 1.0f };
constexpr glm::vec3 WOOD_STATION_COLOR_1 = { 0.55f, 0.3f, 0.1f };
constexpr glm::vec3 WOOD_STATION_COLOR_2 = { 0.35f, 0.25f, 0.2f };
constexpr glm::vec3 GOLD_STATION_COLOR = { 1.f, 0.85f, 0.2f };
constexpr glm::vec3 RUBY_STATION_COLOR = { 0.9f, 0.f, 1.f };

constexpr float TIME_PER_ROUND = 60.f;
constexpr size_t RESOURCES_PER_ROUND = 5;
constexpr float RESOURCES_COOLDOWN = 5.f;

RailDashScene::RailDashScene()
{
    camera = nullptr;

    grass = nullptr;
    water = nullptr;
    mountain = nullptr;
    rails = nullptr;

    mainStation = nullptr;
    woodStation = nullptr;
    goldStation = nullptr;
    rubyStation = nullptr;

    locomotive = nullptr;
    wagon = nullptr;

    HUDRenderer = nullptr;

    gameStarted = false;
    roundActive = false;
    gameOver = false;
    currentResourceIdx = 0;

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    timeLeft = TIME_PER_ROUND;
    woodCooldown = 0.f;
    goldCooldown = 0.f;
    rubyCooldown = 0.f;
}

RailDashScene::~RailDashScene()
{
    delete camera;

    delete grass;
    delete water;
    delete mountain;
    delete rails;

    delete mainStation;
    delete woodStation;
    delete goldStation;
    delete rubyStation;

    delete locomotive;
    delete wagon;

    delete HUDRenderer;
}

void RailDashScene::Init()
{
    // Disable the built-in camera input
    GetCameraInput()->SetActive(false);

    // Create our camera
    camera = new Camera();
    camera->setPerspectiveProjection(DEFAULT_FOV, window->props.aspectRatio);
    camera->setThirdPerson();
    camera->setDistanceFromTarget(5.f);

    // Load the shader
    {
        Shader* shader = new Shader("WorldShader");
        shader->AddShader(
            PATH_JOIN(
                window->props.selfDir, 
                SOURCE_PATH::M1, 
                "RailDashScene", 
                "shaders",
                "VertexShader.glsl"
            ),
            GL_VERTEX_SHADER
        );
        shader->AddShader(
            PATH_JOIN(
                window->props.selfDir,
                SOURCE_PATH::M1,
                "RailDashScene",
                "shaders",
                "FragmentShader.glsl"
            ),
            GL_FRAGMENT_SHADER
        );
        shader->CreateAndLink();
        shaders[shader->GetName()] = shader;
    }

    // Initialize HUD text renderer
    glm::ivec2 resolution = window->props.resolution;
    HUDRenderer = new gfxc::TextRenderer(
        window->props.selfDir,
        resolution.x,
        resolution.y
    );

    HUDRenderer->Load(
        PATH_JOIN(
            window->props.selfDir, RESOURCE_PATH::FONTS, "Hack-Bold.ttf"
        ),
        TEXT_SIZE
    );

    prepareMeshesAndLevel();
	prepareEntities();
}


void RailDashScene::prepareMeshesAndLevel()
{
    // Build train meshes
    {
        Shape3D locomotiveShape = trainLocomotive();
        Mesh* mesh = locomotiveShape.convertToMesh("locomotive");
        meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Shape3D wagonShape = trainWagon();
        Mesh* mesh = wagonShape.convertToMesh("wagon");
        meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Shape3D wheelShape = trainWheel();
        Mesh* mesh = wheelShape.convertToMesh("wheel");
        meshes[mesh->GetMeshID()] = mesh;
    }

    // Build station meshes
    {
        Shape3D mainStationShape = BasicShape::cone(
            TILE_LENGTH / 2.f,
            1.5f * STATION_HEIGHT,
            MAIN_STATION_COLOR,
            MAIN_STATION_COLOR
        );
		Mesh* mesh = mainStationShape.convertToMesh("main_station");
		meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Shape3D woodStationShape = BasicShape::cylinder(
            TILE_LENGTH / 2.f,
            STATION_HEIGHT,
            WOOD_STATION_COLOR_1,
            WOOD_STATION_COLOR_2
        );
        woodStationShape.applyTransform(transform3D::translate(0.f, STATION_HEIGHT / 2.f, 0.f));

		Mesh* mesh = woodStationShape.convertToMesh("wood_station");
        meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Shape3D goldStationShape = BasicShape::cuboid(
            TILE_LENGTH / 2.f,
            STATION_HEIGHT,
            TILE_LENGTH / 2.f,
            GOLD_STATION_COLOR
        );
        goldStationShape.applyTransform(transform3D::translate(0.f, STATION_HEIGHT / 2.f, 0.f));

		Mesh* mesh = goldStationShape.convertToMesh("gold_station");
        meshes[mesh->GetMeshID()] = mesh;
    }
    {
        Shape3D rubyStationShape = BasicShape::sphere(
            TILE_LENGTH / 2.f,
            RUBY_STATION_COLOR
        );
        rubyStationShape.applyTransform(transform3D::translate(0.f, TILE_LENGTH, 0.f));
        Mesh* mesh = rubyStationShape.convertToMesh("ruby_station");
		meshes[mesh->GetMeshID()] = mesh;
    }

    // Load the level and make a mesh out of it
    bool levelLoaded = level.load(PATH_JOIN(
        window->props.selfDir,
        SOURCE_PATH::M1,
        "RailDashScene",
        "level",
        "level.txt"
    ));

    if (!levelLoaded) {
        throw std::runtime_error("Failed to load the level");
    }

    {
        Shape3D grassShape = level.createGrassShape();
        Mesh* mesh = grassShape.convertToMesh("grass");
        meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Shape3D waterShape = level.createWaterShape();
        Mesh* mesh = waterShape.convertToMesh("water");
        meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Shape3D mountainShape = level.createMountainShape();
        Mesh* mesh = mountainShape.convertToMesh("mountain");
        meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Shape3D railsShape = level.createRailShape();
        Mesh* mesh = railsShape.convertToMesh("rails");
        meshes[mesh->GetMeshID()] = mesh;
    }
}

void m1::RailDashScene::prepareEntities()
{
	// Prepare the train entities
    locomotive = new Locomotive(meshes["locomotive"], meshes["wheel"]);
    locomotive->setLightingData(ALUMINIUM_LIGHTING);
    wagon = new Wagon(meshes["wagon"], meshes["wheel"]);
    wagon->setLightingData(ALUMINIUM_LIGHTING);
    
    // Simulate half a second
    for (int i = 0; i < 30; i++) {
        updateTrain(1.f / 60.f);
    }
    camera->setThirdPersonTarget(locomotive->getPosition());

	// Prepare the level entities
    grass = new Entity(meshes["grass"]);
    grass->lightingData = GRASS_LIGHTING;

    water = new Entity(meshes["water"]);
    water->lightingData = WATER_LIGHTING;

    mountain = new Entity(meshes["mountain"]);
    mountain->lightingData = ROCK_LIGHTING;

    rails = new Entity(meshes["rails"]);
    rails->lightingData = ALUMINIUM_LIGHTING;
    
	// Prepare the station entities
    mainStation = new Entity(meshes["main_station"]);
    {
        InterpolationState stationState = level.getMainStationInterpolationState();
        mainStation->setPosition(stationState.position);
        mainStation->setRotation(stationState.rotation);
        mainStation->changesColorOverTime = 1;
	}
    mainStation->lightingData = ALUMINIUM_LIGHTING;

    woodStation = new Entity(meshes["wood_station"]);
    {
        InterpolationState stationState = level.getResourceStationInterpolationState(Resource::WOOD);
        woodStation->setPosition(stationState.position);
        woodStation->setRotation(stationState.rotation);
	}
    woodStation->lightingData = GRASS_LIGHTING;

    goldStation = new Entity(meshes["gold_station"]);
    {
        InterpolationState stationState = level.getResourceStationInterpolationState(Resource::GOLD);
        goldStation->setPosition(stationState.position);
        goldStation->setRotation(stationState.rotation);
    }
    goldStation->lightingData = ALUMINIUM_LIGHTING;

    rubyStation = new Entity(meshes["ruby_station"]);
    {
        InterpolationState stationState = level.getResourceStationInterpolationState(Resource::RUBY);
        rubyStation->setPosition(stationState.position);
        rubyStation->setRotation(stationState.rotation);
	}
    rubyStation->lightingData = ALUMINIUM_LIGHTING;
}

void RailDashScene::FrameStart()
{
    // Clear the color buffer and depth buffer
    glClearColor(BACKGROUND_COLOR.r, BACKGROUND_COLOR.g, BACKGROUND_COLOR.b, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);

    // Set the screen area where to draw
    glm::ivec2 resolution = window->GetResolution();
    glViewport(0, 0, resolution.x, resolution.y);

    // Enable face culling
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
}


void RailDashScene::Update(float deltaTimeSeconds)
{
    if (gameStarted && !gameOver) {
        updateTrain(deltaTimeSeconds);
        camera->setThirdPersonTarget(locomotive->getPosition());

        if (roundActive) {
            // Decrease the time left
            timeLeft -= deltaTimeSeconds;
            if (timeLeft <= 0) {
                gameOver = true;
            } 
        }

        // Decrease the resources cooldowns
        woodCooldown -= deltaTimeSeconds;
        goldCooldown -= deltaTimeSeconds;
        rubyCooldown -= deltaTimeSeconds;
    }
    render();
}


void RailDashScene::FrameEnd()
{
    
}

void m1::RailDashScene::updateTrain(float deltaTimeSeconds)
{
    float trainSpeed = 4.f * TILE_LENGTH; // units per second
    level.update(deltaTimeSeconds, trainSpeed);

    locomotiveState = level.getLocomotiveInterpolationState();
    locomotive->setPosition(locomotiveState.position);
    locomotive->setRotation(locomotiveState.rotation);
    locomotive->rotateAxle(trainSpeed * deltaTimeSeconds / WHEEL_RADIUS);

	wagonState = level.getWagonInterpolationState();
    wagon->setPosition(wagonState.position);
    wagon->setRotation(wagonState.rotation);
	wagon->rotateAxle(trainSpeed * deltaTimeSeconds / WHEEL_RADIUS);

    // Start a round if passing by the main station
    if (!roundActive && level.isNextToMainStation()) {
        roundActive = true;
        timeLeft = TIME_PER_ROUND;

        // Generate the list of resources
        resourcesToTake.clear();
        currentResourceIdx = 0;
        for (size_t i = 0; i < RESOURCES_PER_ROUND; i++) {
            Resource resource = static_cast<Resource>(std::rand() % 3);
            resourcesToTake.push_back(resource);
        }
    }

    // If we are in a round
    if (roundActive) {
        Resource res = resourcesToTake[currentResourceIdx];

        switch (res) {
            case Resource::WOOD:
                if (level.isNextToResourceStation(res) && woodCooldown <= 0.f) {
                    woodCooldown = RESOURCES_COOLDOWN;
                    currentResourceIdx++;
                }
                
                break;

            case Resource::GOLD:
                if (level.isNextToResourceStation(res) && goldCooldown <= 0.f) {
                    goldCooldown = RESOURCES_COOLDOWN;
                    currentResourceIdx++;
                }

                break;

            case Resource::RUBY:
                if (level.isNextToResourceStation(res) && rubyCooldown <= 0.f) {
                    rubyCooldown = RESOURCES_COOLDOWN;
                    currentResourceIdx++;
                }

                break;
        }

        if (currentResourceIdx >= RESOURCES_PER_ROUND) {
            roundActive = false;
            timeLeft = TIME_PER_ROUND;
        }
    }
}

void RailDashScene::RenderEntity(const Entity* entity)
{
    Shader* shader;
    
    if (entity == grass) {
        shader = shaders["VertexColor"];
    }
    else {
        shader = shaders["WorldShader"];
    }
    

    shader->Use();

    // Bind Model matrix
    GLint loc_Model = glGetUniformLocation(shader->program, "Model");
    glUniformMatrix4fv(loc_Model, 1, GL_FALSE, glm::value_ptr(entity->getModelMatrix()));

    // Bind View matrix
    GLint loc_View = glGetUniformLocation(shader->program, "View");
    const glm::mat4& viewMatrix = camera->getViewMatrix();
    glUniformMatrix4fv(loc_View, 1, GL_FALSE, glm::value_ptr(viewMatrix));

    // Bind Projection matrix
    GLint loc_Proj = glGetUniformLocation(shader->program, "Projection");
    const glm::mat4& projMatrix = camera->getProjectionMatrix();
    glUniformMatrix4fv(loc_Proj, 1, GL_FALSE, glm::value_ptr(projMatrix));

    // Bind color changing property
    GLint loc_change_color_over_time = glGetUniformLocation(
        shader->program, 
        "change_color_over_time"
    );
    glUniform1i(loc_change_color_over_time, entity->changesColorOverTime);

    // Bind progress of color change
    GLint loc_change_color_progress = glGetUniformLocation(
        shader->program,
        "change_color_progress"
    );
    glUniform1f(loc_change_color_progress, entity->changeColorProgress);

    // Bind light direction
    glm::vec3 sunDirection = glm::normalize(glm::vec3(0.1f, -1.0f, 0.1f));
    GLint loc_light_direction = glGetUniformLocation(
        shader->program,
        "light_direction"
    );
    glUniform3fv(loc_light_direction, 1, glm::value_ptr(sunDirection));

    // Bind eye position
    GLint loc_eye_position = glGetUniformLocation(
        shader->program,
        "eye_position"
    );
    glUniform3fv(loc_eye_position, 1, glm::value_ptr(camera->getPosition()));

    // Bind material kd
    GLint loc_material_kd = glGetUniformLocation(
        shader->program,
        "material_kd"
    );
    glUniform1f(loc_material_kd, entity->lightingData.kd);

    // Bind material ks
    GLint loc_material_ks = glGetUniformLocation(
        shader->program,
        "material_ks"
    );
    glUniform1f(loc_material_ks, entity->lightingData.ks);

    // Bind material shininess
    GLint loc_material_shininess = glGetUniformLocation(
        shader->program,
        "material_shininess"
    );
    glUniform1i(loc_material_shininess, entity->lightingData.shininess);

    entity->getMesh()->Render();
}

void m1::RailDashScene::renderLevel()
{
    RenderEntity(grass);
    RenderEntity(water);
	RenderEntity(mountain);
}

void m1::RailDashScene::renderTrain()
{
    RenderEntity(wagon->getMainPart());
    for (Entity* wheel : wagon->getWheels()) {
        RenderEntity(wheel);
    }

    RenderEntity(locomotive->getMainPart());
    for (Entity* wheel : locomotive->getWheels()) {
        RenderEntity(wheel);
    }
}

std::string RailDashScene::getStringOfResource(Resource res) {
    switch (res) {
        case Resource::WOOD:
            return "Wood";
            
        case Resource::GOLD:
            return "Gold";

        case Resource::RUBY:
            return "Ruby";
    }
}

const glm::vec3& RailDashScene::getColorOfResource(Resource res)
{
    switch (res) {
    case Resource::WOOD:
        return WOOD_STATION_COLOR_1;

    case Resource::GOLD:
        return GOLD_STATION_COLOR;

    case Resource::RUBY:
        return RUBY_STATION_COLOR;
    }
}

void RailDashScene::renderHUD()
{
    // Before the game is started (or when paused)
    if (!gameStarted) {
        const std::string pauseMessage = "Press SPACE to start";
        HUDRenderer->RenderText(
            pauseMessage,
            window->GetResolution().x / 2.f - TEXT_SIZE * pauseMessage.length() / 4.f,
            window->GetResolution().y / 2.f,
            1.f,
            NEUTRAL_TEXT_COLOR
        );
    }

    // If there isn't a round active, we ask the player to go to the main station
    if (!roundActive) {
        const std::string goToMainStationMsg = "Go to the main station to take an order";
        HUDRenderer->RenderText(
            goToMainStationMsg,
            0.f,
            0.f,
            1.f,
            MAIN_STATION_COLOR
        );
    }
    else {
        // We display the time left
        std::string timeString = "Time left: " + std::to_string((int)timeLeft);
        HUDRenderer->RenderText(
            timeString,
            0.f,
            0.f,
            1.f,
            MAIN_STATION_COLOR
        );

        // For each resource we show a line
        for (size_t i = 0; i < RESOURCES_PER_ROUND; i++) {
            std::string currentLine;

            if (currentResourceIdx == i) {
                currentLine += " -> ";
            }
            else {
                currentLine += "    ";
            }

            currentLine += getStringOfResource(resourcesToTake[i]);
            if (i < currentResourceIdx) {
                currentLine += " - TAKEN";
            }

            HUDRenderer->RenderText(
                currentLine,
                0.f,
                (i + 1) * TEXT_SIZE,
                1.f,
                getColorOfResource(resourcesToTake[i])
            );
        }
    }

    // We display a game over message at the end
    if (gameOver) {
        const std::string gameOverMsg = "GAME OVER!";
        HUDRenderer->RenderText(
            gameOverMsg,
            window->GetResolution().x / 2.f - TEXT_SIZE * gameOverMsg.length(),
            window->GetResolution().y / 2.f,
            4.f,
            GAME_OVER_TEXT_COLOR
        );
    }
}

void RailDashScene::renderStations()
{
    mainStation->changeColorProgress = 1.f - timeLeft / TIME_PER_ROUND;
    RenderEntity(mainStation);

    if (woodCooldown <= 0.f) {
        RenderEntity(woodStation);
    }

    if (goldCooldown <= 0.f) {
        RenderEntity(goldStation);
    }

    if (rubyCooldown <= 0.f) {
        RenderEntity(rubyStation);
    }
}

void RailDashScene::render()
{
    renderLevel();
    RenderEntity(rails);

    renderTrain();

    renderStations();

    renderHUD();
}

void RailDashScene::OnInputUpdate(float deltaTime, int mods)
{
    float rotationSpeed = 2.f;
    float rotatedAngle = rotationSpeed * deltaTime;

    // The player should hold A or D to steer the train 
    // when passing by an intersection
    if (window->KeyHold(GLFW_KEY_A)) {
		level.setDesiredTurn(TrainTurn::LEFT);
	}
    else if (window->KeyHold(GLFW_KEY_D)) {
        level.setDesiredTurn(TrainTurn::RIGHT);
    }
    else {
		level.setDesiredTurn(TrainTurn::STRAIGHT);
    }
}


void RailDashScene::OnKeyPress(int key, int mods)
{
    
}


void RailDashScene::OnKeyRelease(int key, int mods)
{
    // Add key release event
    if (key == GLFW_KEY_SPACE) {
        gameStarted = true;
    }
    if (key == GLFW_KEY_P) {
        gameStarted = false;
    }
}


void RailDashScene::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // TODO later: make the camera movable with the mouse

    if (gameStarted && !gameOver) {
        camera->rotateYaw(-deltaX * CAMERA_MOVEMENT_SENSITIVITY);
        camera->rotatePitch(deltaY * CAMERA_MOVEMENT_SENSITIVITY);
        window->HidePointer();
        window->CenterPointer();
    }
    else {
        window->ShowPointer();
    }
}


void RailDashScene::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button press event
}


void RailDashScene::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button release event
}


void RailDashScene::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void RailDashScene::OnWindowResize(int width, int height)
{
}
