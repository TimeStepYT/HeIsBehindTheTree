#pragma once

#include <Geode/Geode.hpp>
#include "DialogueObject.hpp"

class EggRoomLayer : public cocos2d::CCLayer {
protected:
    int m_buttonInteractCounter = 0;

    DialogueObject* m_objStart = nullptr;
    DialogueObject* m_objChoice = nullptr;
    DialogueObject* m_objReceived = nullptr;
    DialogueObject* m_objGone = nullptr;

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