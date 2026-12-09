#pragma once

namespace ECSEngine {
/*
    PlanetSystem: 
    @brief Handles the spawning of planets in the background. It randomly generates planets at
   intervals and adds them to the scene.
*/
template <typename... Components>
class PlanetSystem : public System<Components...> {
public:
    const std::string& GetName() const override {
        static std::string name("PlanetSystem");
        return name;
    }

    tSystemReturn Run(SceneView<Components...>* engine) override { 
        std::random_device random;
        std::mt19937 gen(random());
        std::uniform_real_distribution<float> size(0.3, 1.7);

        sf::Vector2f windowSize(engine->GetWindowManager().GetWindowBounds().width,
                                engine->GetWindowManager().GetWindowBounds().height);
        float factor = windowSize.x / 1920;
        float sizeAdjustment = size(gen);
        factor *= sizeAdjustment;
        int time = 0;
        uint8_t checked = 0;
        EntityManager<Components...>& entityManager = engine->GetEntityManager();
        
        for (PlanetComponent& planetComp : entityManager.template GetComponentStorage<PlanetComponent>().mStorage) {
            checked = 1;
            planetComp.timeSinceSpawn++;
            //std::cout << planetComp.timeSinceSpawn << std::endl;
            time = std::max(time, planetComp.timeSinceSpawn);
        }

        if ((time % 150 != 0) && checked) {
            //std::cout << time << std::endl;
            return kContinue;
        }

        Rect windowBounds = engine->GetWindowManager().GetWindowBounds();
        
        std::uniform_int_distribution<int> xRandom(-1*((128*factor)/2), windowBounds.width);
        std::uniform_int_distribution<int> typeRandom(0, 4);
        std::uniform_int_distribution<int> sideRandom(0, 5);
        std::string types[5] = {"Crystal", "Hot", "Icy", "Radiated", "Terrestrial"};

        std::string selectedPlanetPath =
            gResourcePath + "planets/" + types[typeRandom(gen)] + "-128x128.png";
        //std::cout << selectedPlanetPath << std::endl;
        EntityID planet = entityManager.CreateEntity("Planet");
        SpriteID sprite = engine->GetSpriteManager().RegisterTexture(selectedPlanetPath, 
                Rect(Point2D(sideRandom(gen) * 128, 0), 128, 128));
        engine->GetSpriteManager().GetSprite(sprite).setScale({factor, factor});

        SpriteComponent spriteComp;
        spriteComp.textureID = sprite;
        spriteComp.bounds = Rect(Point2D(0, 0), 128, 128);
        spriteComp.layer = 1;

        LocationComponent locComp;
        locComp.loc = Point2D(xRandom(gen), -128);

        MovementComponent moveComp;
        moveComp.velocity = Point2D(0.f, 10.f / sizeAdjustment);

        PlanetComponent planetComp;

        entityManager.template AddComponent<SpriteComponent>(planet, spriteComp);
        entityManager.template AddComponent<LocationComponent>(planet, locComp);
        entityManager.template AddComponent<MovementComponent>(planet, moveComp);
        entityManager.template AddComponent<PlanetComponent>(planet, planetComp);

        return kContinue; 
    }
};

}  // namespace ECSEngine