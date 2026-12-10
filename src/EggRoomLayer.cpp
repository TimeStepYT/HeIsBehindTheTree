#include "EggRoomLayer.hpp"
#include "EggTree.hpp"
#include "EggFloor.hpp"
#include "../api/API.hpp"
#include <timestepyt.deltarune_textboxes/API.hpp>

using namespace geode::prelude;

EggRoomLayer* EggRoomLayer::create() {
    EggRoomLayer* ret = new EggRoomLayer();
    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

CCScene* EggRoomLayer::scene() {
    EggRoomLayer* layer = EggRoomLayer::create();
    CCScene* scene = CCScene::create();
    layer->setID("main-layer");
    scene->addChild(layer);
    return scene;
}

bool EggRoomLayer::init() {
    if (!CCLayer::init())
        return false;

    // I want this to always be the default sound if you have Deltarune Textboxes
    deltarune_textboxes::lockTextSound("Default").unwrapOrDefault();
    deltarune_textboxes::setBypassDisabled(true);

    GameManager::get()->fadeInMusic("man.ogg"_spr);

    geode::addBackButton(this);

    this->setMouseEnabled(true);
    this->setTouchEnabled(true);
    this->setKeyboardEnabled(true);
    this->setKeypadEnabled(true);

    EggFloor* floor = EggFloor::create();
    floor->setID("floor");

    EggTree* tree = EggTree::create();
    tree->setPosition(floor->getPosition() + floor->getContentSize() / 2.f);
    tree->setID("tree");

    CCMenu* dialogMenu = CCMenu::create();
    dialogMenu->setID("dialog-menu");

    CCMenuItem* dialogButton = CCMenuItemExt::create([this](CCMenuItem* item){
        this->dialogButtonClicked(item);
    });
    dialogButton->setID("dialog-button");
    dialogButton->setPositionY(15.f);
    dialogButton->setContentSize({120.f, 85.f});

    dialogMenu->addChild(dialogButton);

    this->addChild(floor);
    this->addChild(tree);
    this->addChild(dialogMenu);


    return true;
}

void EggRoomLayer::initDialogueObjects() {
    using namespace heisbehindthetree;
    EggDialogueObject* objStart = EggDialogueObject::create("", "(Well, there is a man here.)");
    EggDialogueObject* objChoice = EggDialogueObject::createChoice("", "(He offered you something.)");
    EggDialogueObject* objReceived = EggDialogueObject::create("", "(You received an Egg.)");
    EggDialogueObject* objGone = EggDialogueObject::createPurelyFunctional(EggRoomLayer::showDefaultMessage);

    objReceived->setCustomFunc(EggRoomLayer::receiveEgg);

    objStart->setNextObjects(objChoice);
    objChoice->setNextObjects(objReceived, objGone);

    objStart->show();
    //this->m_objStart = objStart;
}

void EggRoomLayer::showAlert(std::string const& text) {
    FLAlertLayer::create("", text, "OK")->show();
}

void EggRoomLayer::showDefaultMessage() {
    EggRoomLayer::showAlert("(Well, there is not a man here.)");
}

void EggRoomLayer::receiveEgg() {
    FMODAudioEngine::sharedEngine()->playEffect("snd_egg.wav"_spr);
    Mod::get()->setSavedValue<bool>("received-egg", true);
}

void EggRoomLayer::eggSequence() {
    this->initDialogueObjects();

    //this->m_objStart->show();

    // FLAlertLayer* alert = geode::createQuickPopup("", textStart, "OK", nullptr,
    //     [this, textChoice, textReceived](FLAlertLayer* layer, bool) {
    //         geode::createQuickPopup("", textChoice, "Yes", "No", 
    //             [this, textReceived](FLAlertLayer* layer2, bool btn2) {
    //                 if (btn2)
    //                     this->showDefaultMessage();
    //                 else {
    //                     this->showAlert(textReceived);
    //                     this->receiveEgg();
    //                 }
    //             }
    //         );
    //     }
    // );
}

void EggRoomLayer::dialogButtonClicked(CCMenuItem* sender) {
    switch (this->m_buttonInteractCounter) {
    case 0:
        this->showAlert("(He is behind the tree.)");
        break;
    case 1:
        this->eggSequence();
        break;
    default:
        this->showDefaultMessage();
        break;
    }
    this->m_buttonInteractCounter++;
}

void EggRoomLayer::keyBackClicked() {
    CCDirector::get()->popSceneWithTransition(.5f, PopTransition::kPopTransitionFade);
}

void EggRoomLayer::onExit() {
    CCLayer::onExit();

    deltarune_textboxes::setBypassDisabled(false);
    deltarune_textboxes::unlockTextSound();

    GameManager::get()->playMenuMusic();
}