#pragma once

#include <Geode/Geode.hpp>
#include "../api/API.hpp"

class EggRoomLayer : public cocos2d::CCLayer {
protected:
    int m_buttonInteractCounter = 0;

    geode::Ref<heisbehindthetree::EggDialogueObject> m_objStart;

    bool init() override;
    void onExit() override;
    void keyBackClicked() override;

    static void receiveEgg();
    static void showAlert(std::string const& text);
    static void showDefaultMessage();
    void initDialogueObjects();
    void eggSequence();
    void dialogButtonClicked(cocos2d::CCMenuItem* sender);

public:
    [[nodiscard]] static EggRoomLayer* create();
    [[nodiscard]] static cocos2d::CCScene* scene();
};