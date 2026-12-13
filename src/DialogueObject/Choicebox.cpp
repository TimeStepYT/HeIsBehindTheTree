#include "Choicebox.hpp"

using namespace heisbehindthetree;
using namespace geode::prelude;

EggDialogueObject::Impl::Choicebox* EggDialogueObject::Impl::Choicebox::create(EggDialogueObject* parent,
    std::string const& title, std::string const& text, std::string const& button1, std::string const& button2,
    EggDialogueObject* nextObject1, EggDialogueObject* nextObject2
) {
    Choicebox* object = new Choicebox();

    if (!object) {
        delete object;
        return nullptr;
    }

    object->m_title = title;
    object->m_text = text;
    object->m_buttonText1 = button1;
    object->m_buttonText2 = button2;
    object->m_parentObject = parent;
    parent->setNextObjects(nextObject1, nextObject2);

    return object;
}

void EggDialogueObject::Impl::Choicebox::show() {
    if (this->m_parentObject->m_startObject == nullptr) {
        this->spreadStartObject(this->m_parentObject);
        this->m_parentObject->retain();
    }

    geode::createQuickPopup(this->m_title, this->m_text, this->m_buttonText1, this->m_buttonText2,
        [this](FLAlertLayer* self, bool btn2) {
            EggDialogueObject* nextObject1 = this->getNextObject1();
            EggDialogueObject* nextObject2 = this->getNextObject2();

            if (btn2 && nextObject2)
                nextObject2->show();
            else if (!btn2 && nextObject1)
                nextObject1->show();
            else {
                this->arrivedAtEnd();
            }
        }
    );

    this->m_customFunc();
}

std::string_view EggDialogueObject::Impl::Choicebox::getDescription() {
    return this->m_text;
}

void EggDialogueObject::Impl::Choicebox::logObjects() {
    if (this->m_debugLogged)
        return;

    EggDialogueObject* startObject = this->getStartObject();
    EggDialogueObject* nextObject1 = this->getNextObject1();
    EggDialogueObject* nextObject2 = this->getNextObject2();

    log::debug("\n\"{}\"\n\tstartObject: {}\n\tnextObject1: {}\n\tnextObject2: {}",
        this->getDescription(),
        startObject ? startObject->getDescription() : "---",
        nextObject1 ? nextObject1->getDescription() : "---",
        nextObject2 ? nextObject2->getDescription() : "---"
    );
    
    this->m_debugLogged = true;

    if (nextObject1) nextObject1->m_impl->logObjects();
    if (nextObject2) nextObject1->m_impl->logObjects();
}