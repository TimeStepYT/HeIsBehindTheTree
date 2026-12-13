#pragma once

#include <string>
#include <Geode/cocos/cocoa/CCObject.h>
#include "../api/API.hpp"

using EggDialogueObject = heisbehindthetree::EggDialogueObject;

class EggDialogueObject::Impl : public cocos2d::CCObject {
    friend class EggDialogueObject;
protected:
    EggDialogueObject* m_parentObject;

    bool m_debugLogged = false;
    void destroyChain();
    
public:
    std::string m_text = "";
    std::string m_title = "";
    std::string m_buttonText1 = "";
    std::string m_buttonText2 = "";

    bool m_purelyFunctional = false;
    bool m_hasTwoButtons = false;
    geode::Function<void()> m_customFunc = []{};

    static Impl* create(EggDialogueObject* parent, std::string const& title, std::string const& text, 
                                    std::string const& button = "OK", EggDialogueObject* nextObject = nullptr);
    static Impl* createChoice(EggDialogueObject* parent, std::string const& title, std::string const& text, 
                                        std::string const& button1 = "Yes", std::string const& button2 = "No",
                                        EggDialogueObject* nextObject1 = nullptr, EggDialogueObject* nextObject2 = nullptr);
    static Impl* createOnlyFunction(EggDialogueObject* parent, geode::Function<void()> customFunc);

    void setCustomFunc(geode::Function<void()> customFunc);
    void spreadStartObject(cocos2d::CCObject* startObject, bool doCheck = true);
    EggDialogueObject* getStartObject() const;
    EggDialogueObject* getNextObject1() const;
    EggDialogueObject* getNextObject2() const;
    void logObjects();

    std::string_view getText();

    void showTextbox();
    void showChoicebox();
    void show();

    virtual ~Impl();
};