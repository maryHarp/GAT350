
#include "Engine.h"
#include "Core/File.h"
#include "Framework/Scene.h"
#include "Resources/ResourceManager.h"

//#define RTT
#define POST_PROCESS


using namespace nu;

int main()
{
    SetWorkingDirectory("Assets");
   
    //INITIAL

    Engine::Get().Initialize();

    auto& renderer = Engine::Get().GetRenderer();
    auto colorTexture = std::make_shared<Texture>();
    colorTexture->Create(
        renderer.GetWidth(),
        renderer.GetHeight(),
        SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM,
        SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER,
        renderer
    );
    Resources().AddResource("render_texture", colorTexture);

    auto depthTexture = std::make_shared<Texture>();
    depthTexture->Create(
        renderer.GetWidth(),
        renderer.GetHeight(),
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

#ifdef RTT
        if (renderer.BeginFrame())
        {
            // render to texture
            scene.GetActorByName("CameraA")->SetActive(false);
            scene.GetActorByName("CameraB")->SetActive(true);
            scene.GetActorByName("Cube")->SetActive(false);

            renderer.BeginRenderPass(*colorTexture, *depthTexture);
            scene.Draw(renderer);
            Engine::Get().GetRenderer().EndRenderPass();

            // render to screen
            scene.GetActorByName("CameraA")->SetActive(true);
            scene.GetActorByName("CameraB")->SetActive(false);
            scene.GetActorByName("Cube")->SetActive(true);

            renderer.BeginRenderPass();
            scene.Draw(renderer);
            Engine::Get().GetRenderer().EndRenderPass();

            Engine::Get().GetEditor().Draw(renderer);
            renderer.EndFrame();
        }
#elif defined(POST_PROCESS)
        if (renderer.BeginFrame())
        {
            // render to texture

            renderer.BeginRenderPass(*colorTexture, *depthTexture);
            scene.Draw(renderer);
            Engine::Get().GetRenderer().EndRenderPass();

            // render to screen

            renderer.BeginRenderPass();
            scene.GetActorByName("PostProcess")->Draw(renderer);
            Engine::Get().GetRenderer().EndRenderPass();

            Engine::Get().GetEditor().Draw(renderer);
            renderer.EndFrame();
        }
#else
        renderer.BeginFrame();
        renderer.BeginRenderPass();

        scene.Draw(renderer);

        Engine::Get().GetRenderer().EndRenderPass();
        Engine::Get().GetEditor().Draw(renderer);

        renderer.EndFrame();
        
#endif
    }



    //shutdown 
    Engine::Get().Shutdown();

    return 0;
}

