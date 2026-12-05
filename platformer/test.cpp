void testScene(Engine& engine) { 
    std::shared_ptr<ECSEngine::SceneView<COMPONENTS>> scene = engine.MakeScene();

	ECSEngine::ParticleComponent particleComp(5, 30, 100, 0, 0.25, 2, 5, 0, sf::Color::Yellow);

	ECSEngine::ShaderManager& shaderManager = scene->GetShaderManager();
    shaderManager.RegisterShader("blur.frag", "blur");

	ECSEngine::EntityID parEmitterID = scene->GetEntityManager().CreateEntity("ParticleEmitter");

	ECSEngine::LocationComponent locComp;
    locComp.loc = {512, 512};

    scene->GetEntityManager().AddComponent(parEmitterID, locComp);
    scene->GetEntityManager().AddComponent(parEmitterID, particleComp);

    // add systems

    scene->GetSystemManager().AddSystem(std::make_unique<ECSEngine::ParticleSystem<COMPONENTS>>());
    scene->GetSystemManager().AddSystem(std::make_unique<ECSEngine::MovementSystem<COMPONENTS>>());
    scene->GetSystemManager().AddSystem(std::make_unique<ECSEngine::SpriteSystem<COMPONENTS>>());
    
    engine.AddScene(scene);
}