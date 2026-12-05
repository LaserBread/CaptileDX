#pragma once 

#include "entity.hpp"
#include "audioengine.hpp"
#include "object.hpp"
#include "camera.hpp"
#include <random>

class FishBall : public Object{
    float spawnTime;
    glm::vec3 direction;
    public:
    FishBall(double spawnT): Object("unnamed FishBall", "../models/sphere.obj",shaderRegistry.phongShader.get(),"../models/tamos.png"){
        setShininess(100.0f);
        direction = glm::vec3(
            static_cast <float> (rand()) / static_cast <float> (RAND_MAX),
            static_cast <float> (rand()) / static_cast <float> (RAND_MAX),
            static_cast <float> (rand()) / static_cast <float> (RAND_MAX)
        );
        spawnTime = spawnT;
    };

    void logic(double time, double delta) override{
        moveAlong(direction, 3*delta);

        if(time > spawnTime + 30.0f)
            scene.requestDestroy(selfHandle());
    };
};

class FishCube : public Object{
    float next = 0.0f;
    public:
    FishCube(): Object("unnamed FishCube", "../models/tamosCube.obj", shaderRegistry.phongShader.get(), "../models/tamos.png"){
        setShininess(100);
    }

    void logic(double time, double delta) override{
        rotate(delta*20, glm::vec3(1.0f,1.0f,0.0f));
        if(time > next){
            next = time +20;
            scene.create<FishBall>(time);
            scene.getAudioEngine()->playEffect("fish");
        }
    }
};

class Fishinator : public Scene{
    public:
    Camera cam;
    PointLight l;
    Fishinator(std::shared_ptr<AudioEngine> audio) : Scene(audio){
        _audioEngine->registerEffect("fish", "/home/LaserBread/Music/Soundboard/Fish.mp3", 1);
        create<FishCube>();
    };
};