#define GRAPHICS_API_OPENGL_43
#include <raylib.h>
#include <rlgl.h>
#include <stdio.h>
#include <stdlib.h>
#include <raymath.h>

int main() {
    InitWindow(1280, 800, "game of life");

    ToggleFullscreen();
    float ratio = (float)GetScreenWidth()/GetScreenHeight();
    int GRID_WIDTH = 100;
    int GRID_HEIGHT = (int)GRID_WIDTH/ratio;
    Vector2 mousePosBefore = (Vector2){0., 0.};
    Vector2 mousePosAfter = (Vector2){0., 0.};
    bool wasClicking = false;
    bool isClicking = false;
    bool isPaused = false;

    int isClickingUniform = 0;
    int wasClickingUniform = 0;
    int isPausedUniform = 0;

    Shader renderer = LoadShader(0, "ressources/shaderRenderer.glsl");
    RenderTexture2D target = LoadRenderTexture(GetScreenWidth(), GetScreenHeight());

    char* logicShaderFile = LoadFileText("ressources/shaderLogic.comp");
    unsigned int logic = rlLoadShader(logicShaderFile, RL_COMPUTE_SHADER);
    unsigned int logicProgram = rlLoadShaderProgramCompute(logic);
    UnloadFileText(logicShaderFile);

    int widthLoc1 = GetShaderLocation(renderer, "width");
    int heightLoc1 = GetShaderLocation(renderer, "height");
    SetShaderValue(renderer, widthLoc1, &GRID_WIDTH, SHADER_UNIFORM_UINT);
    SetShaderValue(renderer, heightLoc1, &GRID_HEIGHT, SHADER_UNIFORM_UINT);

    rlEnableShader(logicProgram);
        int widthLoc2 = rlGetLocationUniform(logicProgram, "width");
        int heightLoc2 = rlGetLocationUniform(logicProgram, "height");
        int mousePosBeforeLoc = rlGetLocationUniform(logicProgram, "mousePosBefore");
        int mousePosAfterLoc = rlGetLocationUniform(logicProgram, "mousePosAfter");
        int wasClickingLoc = rlGetLocationUniform(logicProgram, "wasClickingUniform");
        int isClickingLoc = rlGetLocationUniform(logicProgram, "isClickingUniform");
        int isPausedLoc = rlGetLocationUniform(logicProgram, "isPausedUniform");
        rlSetUniform(widthLoc2, &GRID_WIDTH, RL_SHADER_UNIFORM_UINT, 1);
        rlSetUniform(heightLoc2, &GRID_HEIGHT, RL_SHADER_UNIFORM_UINT, 1);
        rlSetUniform(mousePosBeforeLoc, &mousePosBefore, RL_SHADER_UNIFORM_VEC2, 1);
        rlSetUniform(mousePosAfterLoc, &mousePosAfter, RL_SHADER_UNIFORM_VEC2, 1);
        rlSetUniform(wasClickingLoc, &wasClickingUniform, RL_SHADER_UNIFORM_INT, 1);
        rlSetUniform(isClickingLoc, &isClickingUniform, RL_SHADER_UNIFORM_INT, 1);
        rlSetUniform(isPausedLoc, &isPausedUniform, RL_SHADER_UNIFORM_INT, 1);
    rlDisableShader();

    uint* baseBuffer = malloc(GRID_WIDTH*GRID_HEIGHT*sizeof(uint));
    for(int i = 0; i<GRID_WIDTH*GRID_HEIGHT; i++) {
        baseBuffer[i] = rand()%2;
        //baseBuffer[i] = 0;
    }

    int ssboA = rlLoadShaderBuffer(GRID_WIDTH*GRID_HEIGHT*sizeof(uint), baseBuffer, RL_DYNAMIC_COPY);
    int ssboB = rlLoadShaderBuffer(GRID_WIDTH*GRID_HEIGHT*sizeof(uint), NULL, RL_DYNAMIC_COPY);

    SetTargetFPS(60);

    while(!WindowShouldClose()) {

        mousePosBefore = mousePosAfter;
        wasClicking = isClicking;
        mousePosAfter = Vector2Divide(GetMousePosition(), (Vector2){GetScreenWidth(), GetScreenHeight()});
        isClicking = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
        isPaused = IsKeyPressed(KEY_SPACE) ^ isPaused;

        wasClickingUniform = wasClicking ? 1 : 0;
        isClickingUniform = isClicking ? 1 : 0;
        isPausedUniform = isPaused ? 1 : 0;

        rlEnableShader(logicProgram);
            rlBindShaderBuffer(ssboA, 1);
            rlBindShaderBuffer(ssboB, 2);

            rlSetUniform(mousePosBeforeLoc, &mousePosBefore, RL_SHADER_UNIFORM_VEC2, 1);
            rlSetUniform(mousePosAfterLoc, &mousePosAfter, RL_SHADER_UNIFORM_VEC2, 1);
            rlSetUniform(wasClickingLoc, &wasClickingUniform, RL_SHADER_UNIFORM_INT, 1);
            rlSetUniform(isClickingLoc, &isClickingUniform, RL_SHADER_UNIFORM_INT, 1);
            rlSetUniform(isPausedLoc, &isPausedUniform, RL_SHADER_UNIFORM_INT, 1);

            rlComputeShaderDispatch((GRID_WIDTH-1) / 16 + 1, (GRID_HEIGHT-1) / 16 + 1, 1);
        rlDisableShader();

        // swap buffers
        int temp = ssboA;
        ssboA = ssboB;
        ssboB = temp;

        rlBindShaderBuffer(ssboA, 1);

        BeginTextureMode(target);
			DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), RAYWHITE); // clear render texture
		EndTextureMode();

		BeginDrawing();
			ClearBackground(RAYWHITE); // clear background
			BeginShaderMode(renderer);
				DrawTexture(target.texture, 0, 0, RAYWHITE); // draw
			EndShaderMode();
			DrawFPS(0, 0);
		EndDrawing();
    }
    rlUnloadShaderBuffer(ssboA);
    rlUnloadShaderBuffer(ssboB);
    UnloadShader(renderer);
    rlUnloadShader(logic);
    rlUnloadShaderProgram(logicProgram);
    UnloadRenderTexture(target);
	CloseWindow();
    return 0;
}