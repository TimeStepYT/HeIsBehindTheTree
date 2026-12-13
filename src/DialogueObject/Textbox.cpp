#include "Textbox.hpp"

using namespace heisbehindthetree;
using namespace geode::prelude;

EggDialogueObject::Impl::Textbox* EggDialogueObject::Impl::Textbox::create(EggDialogueObject* parent, std::string const& title, std::string const& text, std::string const& button, EggDialogueObject* nextObject) {
    Textbox* object = new Textbox();

    if (!object) {
        delete object;
        return nullptr;
    }

    object->m_title = title;
    object->m_text = text;
    object->m_buttonText = button;
    object->m_parentObject = parent;
    parent->setNextObjects(nextObject);
    
    return object;
}

void EggDialogueObject::Impl::Textbox::show() {
    if (this->m_parentObject->m_startObject == nullptr) {
        this->spreadStartObject(this->m_parentObject);
        this->m_parentObject->retain();
    }

    geode::createQuickPopup(this->m_title, this->m_text, this->m_buttonText, nullptr, 
        [this](FLAlertLayer* self, bool btn2){
            EggDialogueObject* nextObject = this->getNextObject1();
            if (nextObject)
                nextObject->show();
            else {
                this->arrivedAtEnd();
            }
        }
    );

    this->m_customFunc();
}

std::string_view EggDialogueObject::Impl::Textbox::getDescription() {
    return this->m_text;
}

void EggDialogueObject::Impl::Textbox::logObjects() {
    if (this->m_debugLogged)
        return;

    EggDialogueObject* startObject = this->getStartObject();
    EggDialogueObject* nextObject1 = this->getNextObject1();

    log::debug("\n\"{}\"\n\tstartObject: {}\n\tnextObject: {}",
        this->getDescription(),
        startObject ? startObject->getDescription() : "---",
        nextObject1 ? nextObject1->getDescription() : "---"
    );
    
    this->m_debugLogged = true;

    if (nextObject1) nextObject1->m_impl->logObjects();
}