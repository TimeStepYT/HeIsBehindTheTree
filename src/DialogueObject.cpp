#include "DialogueObject.hpp"

using namespace geode::prelude;

EggDialogueObject::Impl* EggDialogueObject::Impl::create(EggDialogueObject* parent, std::string const& title, std::string const& text, std::string const& button, EggDialogueObject* nextObject) {
    Impl* object = new Impl();

    if (!object) {
        delete object;
        return nullptr;
    }

    object->autorelease();

    object->m_title = title;
    object->m_text = text;
    object->m_buttonText1 = button;
    object->m_parentObject = parent;
    parent->setNextObjects(nextObject);
    
    return object;
}

EggDialogueObject::Impl* EggDialogueObject::Impl::createChoice( EggDialogueObject* parent,
    std::string const& title, std::string const& text, std::string const& button1, std::string const& button2,
    EggDialogueObject* nextObject1, EggDialogueObject* nextObject2
) {
    Impl* object = new Impl();

    if (!object) {
        delete object;
        return nullptr;
    }

    object->autorelease();

    object->m_title = title;
    object->m_text = text;
    object->m_buttonText1 = button1;
    object->m_buttonText2 = button2;
    object->m_hasTwoButtons = true;
    object->m_parentObject = parent;
    parent->setNextObjects(nextObject1, nextObject2);

    return object;
}

EggDialogueObject::Impl* EggDialogueObject::Impl::createOnlyFunction(EggDialogueObject* parent, geode::Function<void()> customFunc) {
    Impl* object = new Impl();

    if (!object) {
        delete object;
        return nullptr;
    }

    object->autorelease();
    object->setCustomFunc(std::move(customFunc));
    object->m_purelyFunctional = true;
    object->m_parentObject = parent;

    return object;
}

void EggDialogueObject::Impl::setCustomFunc(geode::Function<void()> customFunc) {
    this->m_customFunc = std::move(customFunc);
}

void EggDialogueObject::Impl::showTextbox() {
    geode::createQuickPopup(this->m_title, this->m_text, this->m_buttonText1, nullptr, 
        [this](FLAlertLayer* self, bool btn2){
            EggDialogueObject* nextObject = this->getNextObject1();
            if (nextObject)
                nextObject->show();
            else {
                auto startObject = this->getStartObject();
                if (startObject) {
                    //startObject->getImpl()->logObjects();
                    startObject->release();
                }
            }
        }
    );
}

void EggDialogueObject::Impl::showChoicebox() {
    geode::createQuickPopup(this->m_title, this->m_text, this->m_buttonText1, this->m_buttonText2,
        [this](FLAlertLayer* self, bool btn2) {
            EggDialogueObject* nextObject1 = this->getNextObject1();
            EggDialogueObject* nextObject2 = this->getNextObject2();

            if (btn2 && nextObject2)
                nextObject2->show();
            else if (!btn2 && nextObject1)
                nextObject1->show();
            else {
                auto startObject = this->getStartObject();
                if (startObject) {
                    //startObject->getImpl()->logObjects();
                    startObject->release();
                }
            }
        }
    );
}

void EggDialogueObject::Impl::show() {
    if (this->m_purelyFunctional) {
        this->m_customFunc();
        this->getStartObject()->release();
        return;
    }

    if (this->m_parentObject->m_startObject == nullptr) {
        this->spreadStartObject(this->m_parentObject);
        this->m_parentObject->retain();
    }

    if (this->m_hasTwoButtons)
        this->showChoicebox();
    else
        this->showTextbox();

    this->m_customFunc();
}

void EggDialogueObject::Impl::spreadStartObject(cocos2d::CCObject *startObject, bool doCheck) {
    if (doCheck && startObject == this->m_parentObject->m_startObject)
        return;

    this->m_parentObject->m_startObject = startObject;

    EggDialogueObject* next1 = this->getNextObject1();

    if (next1) {
        next1->getImpl()->spreadStartObject(startObject);

        EggDialogueObject* next2 = this->getNextObject2();

        if (next2) {
            next2->getImpl()->spreadStartObject(startObject);
        }
    }
}

std::string_view EggDialogueObject::Impl::getText() {
    return this->m_text;
}

void EggDialogueObject::Impl::destroyChain() {
    EggDialogueObject* nextObject1 = this->m_parentObject->getNextObject1();
    EggDialogueObject* nextObject2 = this->m_parentObject->getNextObject2();

    //log::info("Destroy chain at \"{}\" {} {}", this->getText(), reinterpret_cast<unsigned long long>(nextObject1), reinterpret_cast<unsigned long long>(nextObject2));

    if (nextObject1) {
        Impl* nO1i = nextObject1->getImpl();
        this->m_parentObject->m_nextObject1 = nullptr;
        if (nO1i)
            nO1i->destroyChain();
    }
    if (nextObject2) {
        Impl* nO2i = nextObject2->getImpl();
        this->m_parentObject->m_nextObject2 = nullptr;
        if (nO2i)
            nO2i->destroyChain();
    }
}

EggDialogueObject* EggDialogueObject::Impl::getStartObject() const {
    return typeinfo_cast<EggDialogueObject*>(this->m_parentObject->m_startObject);
}

EggDialogueObject* EggDialogueObject::Impl::getNextObject1() const {
    return typeinfo_cast<EggDialogueObject*>(this->m_parentObject)->getNextObject1();
}

EggDialogueObject* EggDialogueObject::Impl::getNextObject2() const {
    return typeinfo_cast<EggDialogueObject*>(this->m_parentObject)->getNextObject2();
}

void EggDialogueObject::Impl::logObjects() {
    if (this->m_debugLogged)
        return;

    EggDialogueObject* startObject = this->getStartObject();
    EggDialogueObject* nextObject1 = this->getNextObject1();
    EggDialogueObject* nextObject2 = this->getNextObject2();

    log::debug("\n\"{}\"\n\tstartObject: {}\n\tnextObject1: {}\n\tnextObject2: {}",
        this->getText(),
        startObject ? startObject->getText() : "---",
        nextObject1 ? nextObject1->getText() : "---",
        nextObject2 ? nextObject2->getText() : "---"
    );
    
    this->m_debugLogged = true;

    if (nextObject1) nextObject1->getImpl()->logObjects();
    if (nextObject2) nextObject1->getImpl()->logObjects();
}

EggDialogueObject::Impl::~Impl() {
    //log::debug("Destroying Impl with content \"{}\"", this->m_text);
}