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
    
    if (nextObject)
        nextObject->retain();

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

    if (nextObject1)
        nextObject1->retain();
    if (nextObject2)
        nextObject2->retain();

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

void DialogueObject::setNextObjects(DialogueObject* nextObject1, DialogueObject* nextObject2) {
    if (nextObject1) {
        if (this->m_nextObject1)
            this->m_nextObject1->release();
        this->m_nextObject1 = nextObject1;
        nextObject1->retain();
    }
    if (nextObject2) {
        if (this->m_nextObject2)
            this->m_nextObject2->release();
        this->m_nextObject2 = nextObject2;
        nextObject2->retain();
    }
}

FLAlertLayer* DialogueObject::show() {
    if (!this->m_startObject) { // This should only be the case if this is the first object
        // Clear out the remaining start objects if there is some weird looping dialogue that stops midway through
        this->spreadStartObject(this);
    }
    else {
        this->m_startObject->retain();
    }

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
                if (this->m_startObject)
                    this->m_startObject->release();
            }
        );
    }
    else {
        popup = geode::createQuickPopup(this->m_title, this->m_text, this->m_buttonText1, nullptr, 
            [this](FLAlertLayer* self, bool btn2){
                if (this->m_nextObject1)
                    this->m_nextObject1->show();
                if (this->m_startObject)
                    this->m_startObject->release();
            }
        );
    }

    this->m_customFunc();

    return popup;
}

void DialogueObject::spreadStartObject(DialogueObject* startObject) {
    if (startObject == this->m_startObject)
        return;
    
    log::debug("{} spreaded to \"{}\"", startObject->m_text, this->m_text);
    this->m_startObject = startObject;

    if (this->m_nextObject1)
        this->m_nextObject1->spreadStartObject(startObject);
    if (this->m_nextObject2)
        this->m_nextObject2->spreadStartObject(startObject);
}

DialogueObject::~DialogueObject() {
    if (this->m_nextObject1)
        this->m_nextObject1->release();
    if (this->m_nextObject2)
        this->m_nextObject2->release();
    log::debug("Destroying EggDialogueObject with content \"{}\"", this->m_text);
}