#pragma once

#include <string>
#include <Geode/cocos/cocoa/CCObject.h>

class DialogueObject : public cocos2d::CCObject {
protected:
    DialogueObject* m_startObject = nullptr;
    DialogueObject* m_nextObject1 = nullptr;
    DialogueObject* m_nextObject2 = nullptr;

    void spreadStartObject(DialogueObject* startObject);

public:
    std::string m_text = "";
    std::string m_title = "";
    std::string m_buttonText1 = "";
    std::string m_buttonText2 = "";

    bool m_purelyFunctional = false;
    bool m_hasTwoButtons = false;
    geode::Function<void()> m_customFunc = []{};

    static DialogueObject* create(   std::string const& title, std::string const& text, 
                                    std::string const& button = "OK", DialogueObject* nextObject = nullptr);
    static DialogueObject* createChoice( std::string const& title, std::string const& text, 
                                        std::string const& button1 = "Yes", std::string const& button2 = "No",
                                        DialogueObject* nextObject1 = nullptr, DialogueObject* nextObject2 = nullptr);
    static DialogueObject* createOnlyFunction(geode::Function<void()> customFunc);

    void setCustomFunc(geode::Function<void()> customFunc);
    void setNextObjects(DialogueObject* nextObject1, DialogueObject* nextObject2 = nullptr);

    FLAlertLayer* show();

    virtual ~DialogueObject();
};