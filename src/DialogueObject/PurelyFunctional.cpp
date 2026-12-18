#include "PurelyFunctional.hpp"

using namespace heisbehindthetree;
using namespace geode::prelude;

EggDialogueObject::Impl::PurelyFunctional* EggDialogueObject::Impl::PurelyFunctional::create(EggDialogueObject* parent, geode::Function<void()> customFunc) {
    PurelyFunctional* object = new PurelyFunctional();

    if (!object) {
        delete object;
        return nullptr;
    }

    object->setCustomFunc(std::move(customFunc));
    object->m_parentObject = parent;

    return object;
}

void EggDialogueObject::Impl::PurelyFunctional::handleShow() {
    this->tryCallCustomFunc();
    this->arrivedAtEnd();
}

std::string_view EggDialogueObject::Impl::PurelyFunctional::getDescription() const {
    return "(Purely functional object)";
}

void EggDialogueObject::Impl::PurelyFunctional::logObjects() {
    if (this->m_debugLogged)
        return;

    EggDialogueObject* startObject = this->getStartObject();

    log::debug("\n\"{}\"\n\tstartObject: {}",
        this->getDescription(),
        startObject ? startObject->getDescription() : "---"
    );
    
    this->m_debugLogged = true;
}