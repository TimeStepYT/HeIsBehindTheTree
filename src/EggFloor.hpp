#pragma once

#include <Geode/Geode.hpp>

class EggFloor : public cocos2d::CCNode {
protected:
    bool initWithSize(cocos2d::CCSize size);

public:
    static EggFloor* create();
    static EggFloor* createWithSize(cocos2d::CCSize size);
};