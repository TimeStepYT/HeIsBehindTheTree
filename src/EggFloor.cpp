#include "EggFloor.hpp"

using namespace geode::prelude;

EggFloor* EggFloor::create() {
    EggFloor* res = new EggFloor();

    CCDirector* director = CCDirector::get();

    if (res && res->initWithSize(director->getWinSize())) {
        res->autorelease();
        return res;
    }
    delete res;
    return nullptr;
}

EggFloor* EggFloor::createWithSize(CCSize size) {
    EggFloor* res = new EggFloor();

    if (res && res->initWithSize(size)) {
        res->autorelease();
        return res;
    }
    delete res;
    return nullptr;
}

bool EggFloor::initWithSize(CCSize size) {
    if (!CCNode::init())
        return false;

    this->setContentSize(size);

    CCSprite* floorCircle = CCSprite::create("floorCircle.png"_spr);
    floorCircle->setPosition(this->getContentSize() / 2.f);
    floorCircle->setID("floor-circle");

    auto floorSquare = CCLayerColor::create();
    floorSquare->setColor({98, 43, 98});
    floorSquare->setOpacity(255);
    floorSquare->setAnchorPoint({0.5f, 1.f});
    floorSquare->ignoreAnchorPointForPosition(false);
    floorSquare->setPosition(floorCircle->getPosition());
    floorSquare->setContentWidth(60.f);
    floorSquare->setContentHeight(this->getContentHeight() / 2);
    floorSquare->setID("floor-square");

    this->addChild(floorCircle);
    this->addChild(floorSquare);

    return true;
}