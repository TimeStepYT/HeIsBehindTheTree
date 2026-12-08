#pragma once

#include <Geode/Geode.hpp>
#include "../api//API.hpp"

class EggRoomLayer : public cocos2d::CCLayer {
protected:
    int m_buttonInteractCounter = 0;

    heisbehindthetree::EggDialogueObject m_objStart;
    heisbehindthetree::EggDialogueObject m_objChoice;
    heisbehindthetree::EggDialogueObject m_objReceived;
    heisbehindthetree::EggDialogueObject m_objGone;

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
    static EggRoomLayer* create();
    static cocos2d::CCScene* scene();
};