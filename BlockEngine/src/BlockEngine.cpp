#include <cstdio>
#include <cstdlib>
#include <vector>

#include "BlockEngine.hpp"
#include "Assets/BlockEngine/GeneratedAssets/GeneratedAssets.hpp"

// ------------------------------------------------------------
// Settings
// ------------------------------------------------------------
static const int   WindowWidth  = 800;
static const int   WindowHeight = 600;
static const float MoveSpeed    = 3.0f;    // units per second
static const float TurnSpeed    = 90.0f;   // degrees per second
static const float ColorSpeed   = 0.3f;    // color cycle speed, per second

static const char *TrenchBroomModelPath = "src/Assets/BlockEngine/BasicShapes/Models/3D/TrenchBroom/TrenchBroomTest.map";
static const char *ModelPath = "src/Assets/BlockEngine/BasicShapes/Models/3D/cylinder/cylinder.glb";
static const char *BrickTexturePath = "src/Assets/BlockEngine/Images/Block-Engine/Brick-icon.png";
static const char *TextureVertexShaderPath   = "src/Assets/BlockEngine/Shaders/BasicVertexTextureShader.vert";
static const char *TextureFragmentShaderPath = "src/Assets/BlockEngine/Shaders/BasicFragmentTextureShader.frag";
static const char *ModelVertexShaderPath   = "src/Assets/BlockEngine/Shaders/ModelVertexShader.vert";
static const char *ModelFragmentShaderPath = "src/Assets/BlockEngine/Shaders/ModelFragmentShader.frag";


// Moves one color channel back and forth between 0 and 1.
static void BounceChannel(float &Value, float &Direction, float Amount)
{
    Value += Direction * Amount;
    if (Value >= 1.0f) { Value = 1.0f; Direction = -1.0f; }
    if (Value <= 0.0f) { Value = 0.0f; Direction =  1.0f; }
}

int main()
{
    // Initializes the Logger, Rendering, Input, Audio ...
    InitializeBlockEngine(1.0f);

    // Everything that owns GL or audio resources lives inside this scope,
    // so it is destroyed BEFORE ShutDownBlockEngine().
    {
        // --------------------------------------------------------
        // Window
        // --------------------------------------------------------
        BlockWindow Window;
        Window.CreateWindow(WindowWidth, WindowHeight, "Block Engine", BLOCK_KEY_ESCAPE, true, false, 0, NULL, true);

        // --------------------------------------------------------
        // Camera: X = forward, Y = right, Z = up.
        // Starts behind the shapes (x = -3) looking along +X.
        // --------------------------------------------------------
        FloatVector3 CameraPosition = {-3.0f, 0.0f, 0.0f};
        float CameraYaw   = 0.0f;   // degrees, turn left/right (around Z)
        float CameraPitch = 0.0f;   // degrees, look up/down    (around Y)
        float CameraRoll  = 0.0f;   // degrees, tilt sideways   (around X)

        BlockCamera Camera;
        Camera.Create(WindowWidth, WindowHeight, CameraPosition, {0.0f, 0.0f, 0.0f}, {CameraRoll, CameraPitch, CameraYaw}, 0.1f, 1000.0f, false, false);

        // --------------------------------------------------------
        // Audio
        // --------------------------------------------------------
        Audio AudioObject[2];
        AudioObject[0].LoadSound("src/Assets/BlockEngine/Audio/StartUp/start.mp3",  BLOCK_SOUND_FLAG_NO_SPATIAL | BLOCK_SOUND_FLAG_NO_PITCH);
        AudioObject[1].LoadSound("src/Assets/BlockEngine/Audio/Sounds/Correct.mp3", BLOCK_SOUND_FLAG_NO_SPATIAL | BLOCK_SOUND_FLAG_NO_PITCH);

        // --------------------------------------------------------
        // Basic shapes
        // --------------------------------------------------------
        const Color MagentaBorder(255.0f, 0.0f, 255.0f, 255.0f);
        const Color White(255.0f, 255.0f, 255.0f, 255.0f);

        Triangle MyTriangle;
        if (MyTriangle.LoadTriangle(true, false, BLOCK_TEXTURE_REPEAT, MagentaBorder, White, &Window.Window, 1) < 0)
        {
            error("Failed to load the triangle");
        }

        Square MySquare;
        if (MySquare.LoadSquare(true, false, BLOCK_TEXTURE_REPEAT, MagentaBorder, White, &Window.Window, 1) < 0)
        {
            error("Failed to load the square");
        }

        // --------------------------------------------------------
        // Textured square #1: texture and shaders loaded from files
        // --------------------------------------------------------
        std::vector<TextureData> FileTextures(1);
        FileTextures[0].Type            = "texture_diffuse";
        FileTextures[0].Embedded        = false;
        FileTextures[0].RGBA            = false;
        FileTextures[0].Image           = BrickTexturePath;
        FileTextures[0].MinifyFilter    = BLOCK_NEAREST;
        FileTextures[0].MagnifyingFilter = BLOCK_NEAREST;

        Model MyModel;
        MyModel.Load(ModelPath, ModelVertexShaderPath, ModelFragmentShaderPath, false, White, &Window.Window, 1);

        Mesh Brick;
        bool BrickLoaded = false;
        if (Brick.LoadTexture(FileTextures) >= 0 &&
            Brick.LoadMesh(TextureVertexShaderPath, TextureFragmentShaderPath,
                           SquareVerticesUV, sizeof(SquareVerticesUV),
                           SquareIndices, sizeof(SquareIndices), sizeof(SquareIndices[0]),
                           false, true, false, BLOCK_TEXTURE_REPEAT,
                           MagentaBorder, White, &Window.Window, 1) >= 0)
        {
            BrickLoaded = true;
        }
        else
        {
            error("Failed to load the file brick");
        }

        // --------------------------------------------------------
        // Textured square #2: texture and shaders embedded in the program
        // --------------------------------------------------------
        std::vector<TextureData> EmbeddedTextures(1);
        EmbeddedTextures[0].Type             = "texture_diffuse";
        EmbeddedTextures[0].Embedded         = true;
        EmbeddedTextures[0].RGBA             = true;
        EmbeddedTextures[0].Image            = (const char *)asset_Brick_icon_png;
        EmbeddedTextures[0].ImageSize        = sizeof(asset_Brick_icon_png);
        EmbeddedTextures[0].MinifyFilter     = BLOCK_NEAREST;
        EmbeddedTextures[0].MagnifyingFilter = BLOCK_NEAREST;

        Mesh EmbeddedBrick;
        bool EmbeddedBrickLoaded = false;
        if (EmbeddedBrick.LoadTexture(EmbeddedTextures) >= 0 &&
            EmbeddedBrick.LoadMesh(asset_BasicVertexTextureShader_vert, asset_BasicFragmentTextureShader_frag,
                                   SquareVerticesUV, sizeof(SquareVerticesUV),
                                   SquareIndices, sizeof(SquareIndices), sizeof(SquareIndices[0]),
                                   false, true, true, BLOCK_TEXTURE_REPEAT,
                                   MagentaBorder, White, &Window.Window, 1) >= 0)
        {
            EmbeddedBrickLoaded = true;
        }
        else
        {
            error("Failed to load the embedded brick");
        }

        // --------------------------------------------------------
        // State
        // --------------------------------------------------------
        Color BGColor = {0.0f, 0.0f, 0.0f, 255.0f};

        bool DrawBrick         = true;
        bool DrawEmbeddedBrick = true;

        // Animated tint (values are 0-1 floats, like Color stores them).
        Color Tint = {255.0f, 255.0f, 255.0f, 255.0f};
        float DirR = 1.0f, DirG = 1.0f, DirB = 1.0f;

        info("Entering Game Loop");
        while (!Window.WindowShouldClose())
        {
            const float Delta = static_cast<float>(Window.Delta);
            const float Step  = MoveSpeed * Delta;
            const float Turn  = TurnSpeed * Delta;

            // ----- Audio -----
            if (KeyEvent(BLOCK_KEY_F, BLOCK_PRESS))   { AudioObject[0].PlayOverlappingSound(); }
            if (KeyEvent(BLOCK_KEY_G, BLOCK_RELEASE)) { AudioObject[1].PlaySound(); }
            if (KeyEvent(BLOCK_KEY_H, BLOCK_REPEAT))  { AudioObject[1].PlaySound(); }
            if (KeyEvent(BLOCK_KEY_Y, BLOCK_REPEAT))  { AudioObject[0].PlayOverlappingSound(); }

            // ----- Rendering toggles -----
            if (KeyEvent(BLOCK_KEY_TAB, BLOCK_PRESS))
            {
                BGColor = {(float)(rand() % 256), (float)(rand() % 256), (float)(rand() % 256), 255.0f};
            }
            if (KeyEvent(BLOCK_KEY_Q, BLOCK_PRESS)) { DrawBrick         = !DrawBrick; }
            if (KeyEvent(BLOCK_KEY_Z, BLOCK_PRESS)) { DrawEmbeddedBrick = !DrawEmbeddedBrick; }

            // ----- Movement -----
            // Forward and Right change whenever the camera turns, so read them every frame.
            const FloatVector3 Forward = Camera.GetForward();
            const FloatVector3 Right   = Camera.GetRight();

            if (KeyEvent(BLOCK_KEY_W, BLOCK_REPEAT))
            {
                CameraPosition.x += Forward.x * Step;
                CameraPosition.y += Forward.y * Step;
                CameraPosition.z += Forward.z * Step;
            }
            if (KeyEvent(BLOCK_KEY_S, BLOCK_REPEAT))
            {
                CameraPosition.x -= Forward.x * Step;
                CameraPosition.y -= Forward.y * Step;
                CameraPosition.z -= Forward.z * Step;
            }
            if (KeyEvent(BLOCK_KEY_D, BLOCK_REPEAT))
            {
                CameraPosition.x += Right.x * Step;
                CameraPosition.y += Right.y * Step;
                CameraPosition.z += Right.z * Step;
            }
            if (KeyEvent(BLOCK_KEY_A, BLOCK_REPEAT))
            {
                CameraPosition.x -= Right.x * Step;
                CameraPosition.y -= Right.y * Step;
                CameraPosition.z -= Right.z * Step;
            }

            // Straight up and down (world Z)
            if (KeyEvent(BLOCK_KEY_SPACE,      BLOCK_REPEAT)) { CameraPosition.z += Step; }
            if (KeyEvent(BLOCK_KEY_LEFT_SHIFT, BLOCK_REPEAT)) { CameraPosition.z -= Step; }

            // Look around with the arrow keys
            if (KeyEvent(BLOCK_KEY_RIGHT, BLOCK_REPEAT)) { CameraYaw   += Turn; }
            if (KeyEvent(BLOCK_KEY_LEFT,  BLOCK_REPEAT)) { CameraYaw   -= Turn; }
            if (KeyEvent(BLOCK_KEY_UP,    BLOCK_REPEAT)) { CameraPitch += Turn; }
            if (KeyEvent(BLOCK_KEY_DOWN,  BLOCK_REPEAT)) { CameraPitch -= Turn; }

            // Looking straight up or down isn't allowed (Forward would match world up)
            if (CameraPitch >  89.0f) { CameraPitch =  89.0f; }
            if (CameraPitch < -89.0f) { CameraPitch = -89.0f; }

            // LookAtTarget = false: the camera is driven by the rotation angles,
            // and the target argument is ignored.
            Camera.Update(WindowWidth, WindowHeight, CameraPosition, {0.0f, 0.0f, 0.0f}, {CameraRoll, CameraPitch, CameraYaw}, 0.1f, 1000.0f, false, false);

            // ----- Animate the tint -----
            BounceChannel(Tint.r, DirR, ColorSpeed * Delta);
            BounceChannel(Tint.g, DirG, ColorSpeed * Delta * 0.7f);
            BounceChannel(Tint.b, DirB, ColorSpeed * Delta * 1.3f);

            // ----- Draw -----
            Window.SetBackgroundColor(BGColor);

            MySquare.DrawSquare(1, false, Camera, false, White, FloatVector3{0.0f, 0.0f, 0.0f}, FloatVector3{0.0f, 90.0f, 90.0f + static_cast<float>(GetTime() * 100.0)}, FloatVector3{1.0f, 1.0f, 1.0f});

            MyTriangle.DrawTriangle(1, false, Camera, false, White, FloatVector3{-1.0f, 0.0f, 0.0f}, FloatVector3{0.0f, 90.0f, 90.0f}, FloatVector3{1.0f, 1.0f, 1.0f});

            MyModel.Draw(1, Camera, false, White, FloatVector3{3.0f, 1.0f, 3.0f}, FloatVector3{0.0f, 90.0f, 90.0f}, FloatVector3{1.0f, 1.0f, 1.0f});

            if (BrickLoaded && DrawBrick)
            {
                Brick.DrawMesh(1, true, Camera, false, Tint, FloatVector3{-2.0f, 2.0f, 0.0f}, FloatVector3{0.0f, 90.0f, 90.0f}, FloatVector3{1.0f, 1.0f, 1.0f});
            }
            if (EmbeddedBrickLoaded && DrawEmbeddedBrick)
            {
                EmbeddedBrick.DrawMesh(1, true, Camera, false, Tint, FloatVector3{0.0f, -2.0f, 0.0f}, FloatVector3{0.0f, 90.0f, 90.0f}, FloatVector3{1.0f, 1.0f, 1.0f});
            }

            printf("%f\n", Window.GetFPS());
            Window.UpdateWindow();
            Window.LimitFPS(60);
        }
        info("Exited Game Loop");
    }

    ShutDownBlockEngine();
    return 0;
}