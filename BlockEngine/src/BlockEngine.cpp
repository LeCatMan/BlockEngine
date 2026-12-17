#include "BlockEngine.hpp"
#include "Assets/BlockEngine/GeneratedAssets/GeneratedAssets.hpp"


int main() {
    // here we initialize the (Logger, Rendering, Input, Audio ...).
    InitializeBlockEngine(1.0f);


    // You will have to put it in in {} because the AudioObject and (MyTriangle,MySquare) will have to destroy there resources before shutdown
    {
        const int WindowWidth  = 800;
        const int WindowHeight = 600;

        BlockWindow Window;
        Window.CreateWindow(WindowWidth, WindowHeight, "Block Engine", BLOCK_KEY_ESCAPE, true, false, 0, NULL, true);

        // Camera: X = forward, Y = right, Z = up (left-handed).
        // The camera starts behind the shapes (x = -3) looking along +X.
        FloatVector3 CameraPosition = {-3.0f, 0.0f, 0.0f};
        float CameraYaw   = 0.0f;   // degrees, turn left/right (around Z)
        float CameraPitch = 0.0f;   // degrees, look up/down    (around Y)
        float CameraRoll  = 0.0f;   // degrees, tilt sideways   (around X)

        BlockCamera Camera;
        Camera.Create(WindowWidth, WindowHeight, CameraPosition, {0.0f, 0.0f, 0.0f}, {CameraRoll, CameraPitch, CameraYaw}, 0.1f, 1000.0f, false, false);

        // This is an audio object it make
        Audio AudioObject[2];

        AudioObject[0].LoadSound("src/Assets/BlockEngine/Audio/StartUp/start.mp3", BLOCK_SOUND_FLAG_NO_SPATIAL | BLOCK_SOUND_FLAG_NO_PITCH);
        AudioObject[1].LoadSound("src/Assets/BlockEngine/Audio/Sounds/Correct.mp3", BLOCK_SOUND_FLAG_NO_SPATIAL | BLOCK_SOUND_FLAG_NO_PITCH);

        Triangle MyTriangle;
        MyTriangle.Create(Color(0.0f, 0.0f, 0.0f, 255.0f), &Window.Window, 1, true);
        Square MySquare;
        MySquare.Create(Color(134.0f, 17.0f, 63.0f, 255.0f), &Window.Window, 1, true);

        Texture2D Brick;
        Brick.LoadTexture2D("src/Assets/BlockEngine/Images/Block-Engine/Brick-icon.png", BLOCK_NEAREST, BLOCK_NEAREST, true);
        Brick.LoadTextureMesh2D("src/Assets/BlockEngine/Shaders/BasicVertexTextureShader.vert", "src/Assets/BlockEngine/Shaders/BasicFragmentTextureShader.frag", SquareVerticesUV, sizeof(SquareVerticesUV), SquareIndices, sizeof(SquareIndices), sizeof(SquareIndices[0]), false, BLOCK_TEXTURE_REPEAT, Color{255.0f, 0.0f, 255.0f, 255.0f}, Color{255.0f, 255.0f, 255.0f, 255.0f}, &Window.Window, 1);

        Texture2D EmbeddedBrick;
        EmbeddedBrick.LoadEmbeddedTexture2D((const char*)asset_Brick_icon_png, sizeof(asset_Brick_icon_png), BLOCK_LINEAR, BLOCK_LINEAR, true);
        EmbeddedBrick.LoadEmbeddedTextureMesh2D(asset_BasicVertexTextureShader_vert, asset_BasicFragmentTextureShader_frag, SquareVerticesUV, sizeof(SquareVerticesUV), SquareIndices, sizeof(SquareIndices), sizeof(SquareIndices[0]), false, BLOCK_TEXTURE_REPEAT, Color{255.0f, 0.0f, 255.0f, 255.0f}, Color{255.0f, 255.0f, 255.0f, 255.0f}, &Window.Window, 1);

        Color BGColor = {255.0f,255.0f,160.0f,255.0f};

        bool DrawBrick = true;
        bool DrawEmbeddedBrick = true;

        Color color = {255.0f,255.0f,255.0f,255.0f};
        float dirR = 1.0f, dirG = 1.0f, dirB = 1.0f;
        float speed = 0.005f;

        const float MoveSpeed = 3.0f;    // units per second
        const float TurnSpeed = 90.0f;   // degrees per second

        info("Entering Game Loop");
        while (!Window.WindowShouldClose())
        {
            // Change Audio
            if(KeyEvent(BLOCK_KEY_F,BLOCK_PRESS))
            {
                AudioObject[0].PlayOverlappingSound();
            }
            if(KeyEvent(BLOCK_KEY_G,BLOCK_RELEASE))
            {
                AudioObject[1].PlaySound();
            }
            if(KeyEvent(BLOCK_KEY_H,BLOCK_REPEAT))
            {
                AudioObject[1].PlaySound();
            }
            if(KeyEvent(BLOCK_KEY_Y,BLOCK_REPEAT))
            {
                AudioObject[0].PlayOverlappingSound();
            }

            // Change Rendering
            if(KeyEvent(BLOCK_KEY_TAB,BLOCK_PRESS))
            {
                BGColor = {(float)(rand() % 256), (float)(rand() % 256), (float)(rand() % 256), (float)(rand() % 256)};
            }
            if(KeyEvent(BLOCK_KEY_Q,BLOCK_PRESS))
            {
                DrawBrick = !DrawBrick;
            }
            if(KeyEvent(BLOCK_KEY_Z,BLOCK_PRESS))
            {
                DrawEmbeddedBrick = !DrawEmbeddedBrick;
            }

            // Movement
            // These must be read EVERY frame: Delta changes every frame and
            // Forward / Right change whenever the camera turns.
            const float Step = MoveSpeed * static_cast<float>(Window.Delta);
            const float Turn = TurnSpeed * static_cast<float>(Window.Delta);

            const FloatVector3 ForwardVector = Camera.GetForward();
            const FloatVector3 RightVector   = Camera.GetRight();

            // W / S: move where the camera looks
            if(KeyEvent(BLOCK_KEY_W,BLOCK_REPEAT))
            {
                CameraPosition.x += ForwardVector.x * Step;
                CameraPosition.y += ForwardVector.y * Step;
                CameraPosition.z += ForwardVector.z * Step;
            }
            if(KeyEvent(BLOCK_KEY_S,BLOCK_REPEAT))
            {
                CameraPosition.x -= ForwardVector.x * Step;
                CameraPosition.y -= ForwardVector.y * Step;
                CameraPosition.z -= ForwardVector.z * Step;
            }

            // D / A: strafe right and left
            if(KeyEvent(BLOCK_KEY_D,BLOCK_REPEAT))
            {
                CameraPosition.x += RightVector.x * Step;
                CameraPosition.y += RightVector.y * Step;
                CameraPosition.z += RightVector.z * Step;
            }
            if(KeyEvent(BLOCK_KEY_A,BLOCK_REPEAT))
            {
                CameraPosition.x -= RightVector.x * Step;
                CameraPosition.y -= RightVector.y * Step;
                CameraPosition.z -= RightVector.z * Step;
            }

            // Space / Shift: straight up and down (world Z)
            if(KeyEvent(BLOCK_KEY_SPACE,BLOCK_REPEAT))
            {
                CameraPosition.z += Step;
            }
            if(KeyEvent(BLOCK_KEY_LEFT_SHIFT,BLOCK_REPEAT))
            {
                CameraPosition.z -= Step;
            }

            // Arrow keys: look around (adjust these key names to match your engine)
            if(KeyEvent(BLOCK_KEY_RIGHT,BLOCK_REPEAT)) { CameraYaw   += Turn; }
            if(KeyEvent(BLOCK_KEY_LEFT,BLOCK_REPEAT))  { CameraYaw   -= Turn; }
            if(KeyEvent(BLOCK_KEY_UP,BLOCK_REPEAT))    { CameraPitch += Turn; }
            if(KeyEvent(BLOCK_KEY_DOWN,BLOCK_REPEAT))  { CameraPitch -= Turn; }

            // Looking straight up or down is not allowed (Forward would match world up)
            if (CameraPitch >  89.0f) { CameraPitch =  89.0f; }
            if (CameraPitch < -89.0f) { CameraPitch = -89.0f; }

            // LookAtTarget = false -> the camera is driven by the rotation angles.
            // The target argument is ignored in this mode.
            Camera.Update(WindowWidth, WindowHeight, CameraPosition, {0.0f, 0.0f, 0.0f}, {CameraRoll, CameraPitch, CameraYaw}, 0.1f, 1000.0f, false, false);

            // Draw
            Window.SetBackgroundColor(BGColor);
            MySquare.Draw(1, Camera, false, Color{255.0f, 255.0f, 255.0f, 255.0f}, FloatVector3{0.0f, 0.0f, 0.0f}, FloatVector3{0.0f, 90.0f, 90 + static_cast<float>(GetTime() * 100.0)}, FloatVector3{1.0f, 1.0f, 1.0f});
            MyTriangle.Draw(1, Camera, false, Color{255.0f, 255.0f, 255.0f, 255.0f}, FloatVector3{-1.0f, 0.0f, 0.0f}, FloatVector3{0.0f, 90.0f, 90.0f}, FloatVector3{1.0f, 1.0f, 1.0f});

            if (color.r >= 1.0f) { color.r = 1.0f; dirR = -1.0f; }
            if (color.r <= 0.0f) { color.r = 0.0f; dirR =  1.0f; }

            if (color.g >= 1.0f) { color.g = 1.0f; dirG = -1.0f; }
            if (color.g <= 0.0f) { color.g = 0.0f; dirG =  1.0f; }

            if (color.b >= 1.0f) { color.b = 1.0f; dirB = -1.0f; }
            if (color.b <= 0.0f) { color.b = 0.0f; dirB =  1.0f; }

            color.r += dirR * speed;
            color.g += dirG * speed;
            color.b += dirB * speed;

            if (DrawBrick) {Brick.Draw(1, Camera, false, color, FloatVector3{0.0f, 0.0f, 0.0f}, FloatVector3{0.0f, 90.0f, 90.0f}, FloatVector3{1.0f, 1.0f, 1.0f});}
            if (DrawEmbeddedBrick) {EmbeddedBrick.Draw(1, Camera, false, color, FloatVector3{0.0f, 0.0f, 0.0f}, FloatVector3{0.0f, 90.0f, 90.0f}, FloatVector3{1.0f, 1.0f, 1.0f});}

            printf("%f\n",Window.GetFPS());
            Window.UpdateWindow();
            Window.LimitFPS(60);
        }
        info("Exited Game Loop");
    }

    ShutDownBlockEngine();
    return 0;
}