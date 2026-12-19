#include "Dialoguebox.hpp"

using namespace heisbehindthetree;
using namespace geode::prelude;

EggDialogueObject::Impl::Dialoguebox* EggDialogueObject::Impl::Dialoguebox::create(EggDialogueObject* parent, std::string const& characterName, std::string const& text, CCNode* characterPortrait, EggDialogueObject* nextObject) {
    Dialoguebox* object = new Dialoguebox();

    if (!object) {
        delete object;
        return nullptr;
    }

    object->m_characterName = characterName;
    object->m_text = text;
    object->m_characterPortrait = characterPortrait;
    object->m_parentObject = parent;
    parent->setNextObjects(nextObject);
    
    return object;
}

EggDialogueObject::Impl::Dialoguebox* EggDialogueObject::Impl::Dialoguebox::create(EggDialogueObject* parent, std::string const& characterName, std::string const& text, int characterPortraitID, EggDialogueObject* nextObject) {
    Dialoguebox* object = new Dialoguebox();

    if (!object) {
        delete object;
        return nullptr;
    }

    object->m_characterName = characterName;
    object->m_text = text;
    object->m_characterPortraitID = characterPortraitID;
    object->m_parentObject = parent;
    parent->setNextObjects(nextObject);
    
    return object;
}



void EggDialogueObject::Impl::Dialoguebox::DLDelegate::dialogClosed(DialogLayer *layer) {
    EggDialogueObject* nextObject = this->m_origin->m_nextAfterMerge; 
    
    if (!nextObject) {
        this->m_origin->arrivedAtEnd();
        return;
    }

    nextObject->show();
}

void EggDialogueObject::Impl::Dialoguebox::fillWithObjects(cocos2d::CCArray *array, Dialoguebox* start) {
    if (!array)
        return;

    //TODO: Make loops not freeze the game 

    DialogObject* object = DialogObject::create(this->m_characterName, this->m_text, this->m_characterPortraitID, this->m_textScale, this->m_unkskippable, this->m_nameColor);
    array->addObject(object);

    EggDialogueObject* nextObj = this->getNextObject1();

    if (start)
        start->m_nextAfterMerge = nextObj;

    if (!nextObj)
        return;

    Dialoguebox* nextObjImpl = dynamic_cast<Dialoguebox*>(nextObj->m_impl);

    if (!nextObjImpl)
        return;
    
    // This is important because I'd miss potential custom functions along the way and there is no 
    // function in DialogDelegate that gets called after the next object gets shown
    // (Maybe I could hook DialogLayer::displayNextObject() but that's too much i think)
    if (nextObjImpl->m_customFunc) 
        return;

    nextObjImpl->fillWithObjects(array, start);
}

void EggDialogueObject::Impl::Dialoguebox::handleShow() {
    CCArray* objects = CCArray::create();
    
    this->fillWithObjects(objects, this);
    
    DialogLayer* layer = DialogLayer::createDialogLayer(nullptr, objects, 4);

    DLDelegate* delegate = new DLDelegate();
    delegate->m_origin = this;
    layer->m_delegate = delegate;
    
    layer->animateInRandomSide();
    layer->addToMainScene();

    this->tryCallCustomFunc();
}

std::string_view EggDialogueObject::Impl::Dialoguebox::getDescription() const {
    return this->m_text;
}

void EggDialogueObject::Impl::Dialoguebox::logObjects() {
    if (this->m_debugLogged)
        return;

    EggDialogueObject* startObject = this->getStartObject();
    EggDialogueObject* nextObject1 = this->m_nextAfterMerge;

    log::debug("\n\"{}\"\n\tstartObject: {}\n\tnextObject: {}",
        this->getDescription(),
        startObject ? startObject->getDescription() : "---",
        nextObject1 ? nextObject1->getDescription() : "---"
    );
    
    this->m_debugLogged = true;

    if (nextObject1) nextObject1->m_impl->logObjects();
}