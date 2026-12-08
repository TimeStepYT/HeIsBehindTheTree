#include "EggTree.hpp"
#include "Global.hpp"

#include <numbers>
#include <cmath>

using namespace geode::prelude;

CCPoint const leavesPos{101.f, 113.f};
CCPoint const backPos{0.f, 0.f};
CCPoint const frontPos{2.f, 3.f};
CCPoint const particlePos = {30.f, 54.f};

EggTree* EggTree::create() {
    EggTree* ret = new EggTree();

    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool EggTree::init() {
    if (!CCNode::init())
        return false;

    this->setContentSize({180.f, 180.f});
    this->setAnchorPoint({0.5f, 0.5f});

    CCSprite* stump = CCSprite::create("stump.png"_spr);
    stump->setID("tree-stump");
    stump->setPosition({
        this->getContentWidth()  / 2.f + 13.156f, 
        this->getContentHeight() / 2.f + 30.f
    });
    stump->setAnchorPoint({0.5f, 0.5f});
    this->m_stump = stump;

    CCNode* leaves = CCNode::create();
    leaves->setID("leaves");
    leaves->setAnchorPoint({0.5f, 0.5f});
    leaves->setContentSize({150.f, 120.f});
    leaves->setPosition(leavesPos);
    this->m_leaves = leaves;

    CCSprite* treeBack = CCSprite::create("treeBack.png"_spr);
    treeBack->setID("tree-back");
    treeBack->setPosition(backPos);
    treeBack->setAnchorPoint({0.f, 0.f});
    this->m_backLeaves = treeBack;
    
    CCSprite* treeFront = CCSprite::create("treeFront.png"_spr);
    treeFront->setID("tree-front");
    treeFront->setPosition(frontPos);
    treeFront->setAnchorPoint({0.f, 0.f});
    this->m_frontLeaves = treeFront;

    CCSprite* particleSprite = CCSprite::create("particle.png"_spr);
    particleSprite->setID("particle");
    particleSprite->setPosition(particlePos);
    particleSprite->setOpacity(0);
    this->m_particle = particleSprite;

    CCNode* particleArea = CCNode::create();
    particleArea->setID("particle-area");
    particleArea->setContentSize({100.f, 42.f});
    particleArea->setPosition(particlePos);
    this->m_particleArea = particleArea;

    this->addChild(stump);
    leaves->addChild(treeBack);
    leaves->addChild(treeFront);
    leaves->addChild(particleArea);
    particleArea->addChild(particleSprite);
    this->addChild(leaves);

    this->scheduleUpdate();

    return true;
}

// I hate this formula
float sinHelper(float timer, float duration, float completedArchesAmount, float amplitude) {
    return std::sin(
        timer * (static_cast<float>(std::numbers::pi) / (duration / completedArchesAmount))
        ) * amplitude;
}

void EggTree::update(float dt) {
    float const duration = 12.f;

    this->m_particleTimer += dt;
    this->m_animTimer += dt;
    if (this->m_animTimer > duration)
        this->m_animTimer -= duration;

    CCPoint backOffset{
        sinHelper(this->m_animTimer, duration, 4.f, 1.75f),
        sinHelper(this->m_animTimer, duration, 2.f, 1.75f)
    };
    
    CCPoint frontOffset{
        -sinHelper(this->m_animTimer, duration, 4.f, 1.5f),
        -sinHelper(this->m_animTimer, duration, 2.f, 1.5f)
    };

    this->m_backLeaves->setPosition(backPos + backOffset);
    this->m_frontLeaves->setPosition(frontPos + frontOffset);

    this->updateParticle(dt);
}

float randFloat(float min, float max) {
    float const precision = 1000.f;
    return (global::mt() % static_cast<int>((max - min) * precision)) / precision + min;
}

void EggTree::resetParticle() {
    CCSize const spawnArea = this->m_particleArea->getContentSize();
    // I just want a random position around the base position within the spawnArea
    float xOffset = randFloat(0, spawnArea.width);
    float yOffset = randFloat(0, spawnArea.height);

    this->m_particle->setPositionX(xOffset);
    this->m_particle->setPositionY(yOffset);
}

void EggTree::updateParticle(float dt) {
    float constexpr particleInterval = 2.f;
    float constexpr turningPoint = particleInterval * 0.2f;
    float constexpr fadeoutPoint = particleInterval * 0.5f;

    if (this->m_particleTimer > particleInterval) {
        this->m_particleTimer -= particleInterval;
        this->resetParticle();
    }

    float const timer = this->m_particleTimer;
    CCSprite* particle = this->m_particle;

    if (timer < turningPoint) {
        particle->setOpacity(255.f * (timer / turningPoint));
    }
    else {
        float const remainingFactor = (timer - turningPoint) / (fadeoutPoint - turningPoint);
        particle->setOpacity(std::fmax(0, 255.f - 255.f * remainingFactor));
    }

    float const timeFactor = timer / particleInterval;

    float const xVel = timeFactor * 0.125f;
    float const yVel = -25.f * dt;

    particle->setPositionX(particle->getPositionX() + xVel);
    particle->setPositionY(particle->getPositionY() + yVel);
}