#pragma once

#include <Geode/Geode.hpp>

class EggTree : public cocos2d::CCNode {
protected:
    cocos2d::CCSprite* m_backLeaves = nullptr;
    cocos2d::CCSprite* m_frontLeaves = nullptr;
    cocos2d::CCSprite* m_particle = nullptr;
    cocos2d::CCNode* m_particleArea = nullptr;
    cocos2d::CCNode* m_leaves = nullptr;
    cocos2d::CCNode* m_stump = nullptr;

    float m_animTimer{};
    float m_particleTimer{};

    bool init() override;
    void update(float dt) override;
    void resetParticle();
    void updateParticle(float dt);
public:
    [[nodiscard]] static EggTree* create();

};