
#include "Engine.h"
#include "Core/File.h"
#include "Framework/Scene.h"


using namespace nu;



int main()
{
    SetWorkingDirectory("Assets");
   
    //INITIAL

    Engine::Get().Initialize();

    auto& renderer = Engine::Get().GetRenderer();
    auto colorTexture = std::make_shared<Texture>();
    colorTexture->Create(
        512,
        512,
        SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM,
        SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER,
        renderer
    );

    auto depthTexture = std::make_shared<Texture>();
    depthTexture->Create(
        512,
        512,
        SDL_GPU_TEXTUREFORMAT_D32_FLOAT,
        SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET,
        renderer
    );

    Scene scene;
    scene.Load("scenes/scene-skybox.json");


    //main loop
    bool quit = false;
    while (!quit) {
    
        

        //update
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            Engine::Get().GetEditor().ProcessEvent(event);
            if (event.type == SDL_EVENT_QUIT) {
                quit = true;
            }
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_ESCAPE) {
                quit = true;
            }

        }

        Engine::Get().Update();
   
        float dt = Engine::Get().GetTime().GetDeltaTime();
        float time = Engine::Get().GetTime().GetTime();

        scene.Update(dt);


        Engine::Get().GetEditor().BeginFrame();
        Engine::Get().GetEditor().Update(scene);

        //render
        
        renderer.BeginFrame();

        scene.Draw(renderer);

        Engine::Get().GetRenderer().EndRenderPass();
        Engine::Get().GetEditor().Draw(renderer);

        renderer.EndFrame();
    }


    //shutdown 
    Engine::Get().Shutdown();

    return 0;
}

