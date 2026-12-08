#include "DialogueObject.hpp"

using namespace geode::prelude;

DialogueObject* DialogueObject::create(std::string const& title, std::string const& text, std::string const& button, DialogueObject* nextObject) {
    DialogueObject* object = new DialogueObject();

    if (!object) {
        delete object;
        return nullptr;
    }

    object->autorelease();

    object->m_title = title;
    object->m_text = text;
    object->m_buttonText1 = button;
    object->m_nextObject1 = nextObject;

    return object;
}

DialogueObject* DialogueObject::createChoice(
    std::string const& title, std::string const& text, std::string const& button1, std::string const& button2,
    DialogueObject* nextObject1, DialogueObject* nextObject2
) {
    DialogueObject* object = new DialogueObject();

    if (!object) {
        delete object;
        return nullptr;
    }

    object->autorelease();

    object->m_title = title;
    object->m_text = text;
    object->m_buttonText1 = button1;
    object->m_buttonText2 = button2;
    object->m_nextObject1 = nextObject1;
    object->m_nextObject2 = nextObject2;
    object->m_hasTwoButtons = true;

    return object;
}

DialogueObject* DialogueObject::createOnlyFunction(geode::Function<void()> customFunc) {
    DialogueObject* object = new DialogueObject();

    if (!object) {
        delete object;
        return nullptr;
    }

    object->autorelease();
    object->setCustomFunc(std::move(customFunc));
    object->m_purelyFunctional = true;

    return object;
}

void DialogueObject::setCustomFunc(geode::Function<void()> customFunc) {
    this->m_customFunc = std::move(customFunc);
}

FLAlertLayer* DialogueObject::show() {
    if (this->m_purelyFunctional) {
        this->m_customFunc();
        return nullptr;
    }

    FLAlertLayer* popup = nullptr;
    if (this->m_hasTwoButtons) {
        popup = geode::createQuickPopup(this->m_title, this->m_text, this->m_buttonText1, this->m_buttonText2,
            [this](FLAlertLayer* self, bool btn2){
                if (btn2 && this->m_nextObject2)
                    this->m_nextObject2->show();
                else if (this->m_nextObject1)
                    this->m_nextObject1->show();
            }
        );
    }
    else {
        popup = geode::createQuickPopup(this->m_title, this->m_text, this->m_buttonText1, nullptr, 
            [this](FLAlertLayer* self, bool btn2){
                if (this->m_nextObject1)
                    this->m_nextObject1->show();
            }
        );
    }

    this->m_customFunc();

    return popup;
}

void DialogueObject::setNextObjects(DialogueObject* nextObject1, DialogueObject* nextObject2) {
    if (nextObject1)
        this->m_nextObject1 = nextObject1;
    if (nextObject2)
        this->m_nextObject2 = nextObject2;
}

DialogueObject::~DialogueObject() {
    log::debug("Destroying EggDialogueObject with content \"{}\"", this->m_text);
}