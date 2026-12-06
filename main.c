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
    int GRID_WIDTH = 50000;
    int GRID_HEIGHT = (int)GRID_WIDTH/ratio;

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
    rlSetUniform(widthLoc2, &GRID_WIDTH, RL_SHADER_UNIFORM_UINT, 1);
    rlSetUniform(heightLoc2, &GRID_HEIGHT, RL_SHADER_UNIFORM_UINT, 1);
    rlDisableShader();

    uint* baseBuffer = malloc(GRID_WIDTH*GRID_HEIGHT*sizeof(uint));
    for(int i = 0; i<GRID_WIDTH*GRID_HEIGHT; i++) {
        baseBuffer[i] = rand()%2;
    }

    int ssboA = rlLoadShaderBuffer(GRID_WIDTH*GRID_HEIGHT*sizeof(uint), baseBuffer, RL_DYNAMIC_COPY);
    int ssboB = rlLoadShaderBuffer(GRID_WIDTH*GRID_HEIGHT*sizeof(uint), NULL, RL_DYNAMIC_COPY);

    SetTargetFPS(0);

    while(!WindowShouldClose()) {

        rlEnableShader(logicProgram);
        rlBindShaderBuffer(ssboA, 1);
        rlBindShaderBuffer(ssboB, 2);
        rlComputeShaderDispatch((GRID_WIDTH-1) / 16 +1, (GRID_HEIGHT-1) / 16 + 1, 1);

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