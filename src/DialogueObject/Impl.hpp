#pragma once

#include <Geode/cocos/cocoa/CCObject.h>
#include "../../../api/API.hpp"

using EggDialogueObject = heisbehindthetree::EggDialogueObject;

/*
class EggDialogueObject::Impl {
    friend class EggDialogueObject;
    class Textbox;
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
    void spreadStartObject(EggDialogueObject* startObject, bool doCheck = true);
    EggDialogueObject* getStartObject() const;
    EggDialogueObject* getNextObject1() const;
    EggDialogueObject* getNextObject2() const;
    
    void showTextbox();
    void showChoicebox();
    
    virtual std::string_view getDescription();
    virtual void logObjects();
    virtual void show();

    virtual ~Impl();
};
*/

class EggDialogueObject::Impl {
private:
    friend class EggDialogueObject;
    class Textbox;
    class Choicebox;
    class Dialoguebox;
    class PurelyFunctional;
protected:
    EggDialogueObject* m_parentObject;
    bool m_debugLogged = false;
    geode::Function<void()> m_customFunc = []{};
    
    void destroyChain();
    // Don't forget to add a call to arrivedAtEnd() in there
    virtual void handleShow();

public:
    void setCustomFunc(geode::Function<void()> customFunc);
    void spreadStartObject(EggDialogueObject* startObject, bool doCheck = true);
    void arrivedAtEnd();
    void show();

    EggDialogueObject* getStartObject() const;
    EggDialogueObject* getNextObject1() const;
    EggDialogueObject* getNextObject2() const;
    
    virtual std::string_view getDescription();
    virtual void logObjects();

    virtual ~Impl();
};