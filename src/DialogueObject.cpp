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

void EggDialogueObject::Impl::show() {
    if (this->m_purelyFunctional) {
        this->m_customFunc();
        return;
    }

    if (this->m_parentObject->m_startObject == nullptr) {
        this->spreadStartObject(this->m_parentObject);
        this->m_parentObject->retain();
    }

    FLAlertLayer* popup = nullptr;
    if (this->m_hasTwoButtons) {
        popup = geode::createQuickPopup(this->m_title, this->m_text, this->m_buttonText1, this->m_buttonText2,
            [this](FLAlertLayer* self, bool btn2) {
                EggDialogueObject* par = this->m_parentObject;
                if (!par)
                    return;

                EggDialogueObject* nextObject1 = par->getNextObject1();
                EggDialogueObject* nextObject2 = par->getNextObject2();

                if (btn2 && nextObject2)
                    nextObject2->show();
                else if (!btn2 && nextObject1)
                    nextObject1->show();
                else {
                    auto startObject = typeinfo_cast<EggDialogueObject*>(this->m_parentObject->m_startObject);
                    if (startObject) {
                        typeinfo_cast<Impl*>(startObject->m_impl)->destroyChain();
                        startObject->release();
                    }
                }
            }
        );
    }
    else {
        popup = geode::createQuickPopup(this->m_title, this->m_text, this->m_buttonText1, nullptr, 
            [this](FLAlertLayer* self, bool btn2){
                EggDialogueObject* par = this->m_parentObject;
                if (!par)
                    return;

                EggDialogueObject* nextObject = par->getNextObject1();
                if (nextObject)
                    nextObject->show();
                else {
                    auto startObject = typeinfo_cast<EggDialogueObject*>(this->m_parentObject->m_startObject);
                    if (startObject) {
                        typeinfo_cast<Impl*>(startObject->m_impl)->destroyChain();
                        startObject->release();
                    }
                }
            }
        );
    }

    this->m_customFunc();
}

void EggDialogueObject::Impl::spreadStartObject(cocos2d::CCObject *startObject) {
    if (startObject == this->m_parentObject->m_startObject)
        return;

    EggDialogueObject* parent = this->m_parentObject;

    parent->m_startObject = startObject;

    EggDialogueObject* next1 = parent->getNextObject1();
    EggDialogueObject* next2 = parent->getNextObject2();

    if (next1) {
        Impl* next1i = typeinfo_cast<Impl*>(next1->m_impl);
        next1i->spreadStartObject(startObject);

        if (next2) {
            Impl* next2i = typeinfo_cast<Impl*>(next2->m_impl);
            next2i->spreadStartObject(startObject);
        }
    }
}

std::string_view EggDialogueObject::Impl::getText() {
    return this->m_text;
}

void EggDialogueObject::Impl::destroyChain() {
    EggDialogueObject* nextObject1 = typeinfo_cast<EggDialogueObject*>(this->m_parentObject->m_nextObject1.data());
    EggDialogueObject* nextObject2 = typeinfo_cast<EggDialogueObject*>(this->m_parentObject->m_nextObject2.data());

    //log::info("Destroy chain at \"{}\" {} {}", this->getText(), reinterpret_cast<unsigned long long>(nextObject1), reinterpret_cast<unsigned long long>(nextObject2));

    if (nextObject1) {
        Impl* nO1i = typeinfo_cast<Impl*>(nextObject1->m_impl);
        this->m_parentObject->m_nextObject1 = nullptr;
        if (nO1i)
            nO1i->destroyChain();
    }
    if (nextObject2) {
        Impl* nO2i = typeinfo_cast<Impl*>(nextObject2->m_impl);
        this->m_parentObject->m_nextObject2 = nullptr;
        if (nO2i)
            nO2i->destroyChain();
    }
}

EggDialogueObject::Impl::~Impl() {
    //log::debug("Destroying Impl with content \"{}\"", this->m_text);
}