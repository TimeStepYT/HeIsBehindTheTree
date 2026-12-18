#include "Impl.hpp"

using namespace geode::prelude;

void EggDialogueObject::Impl::setCustomFunc(geode::Function<void()> customFunc) {
    this->m_customFunc = std::move(customFunc);
}

void EggDialogueObject::Impl::handleShow() {
    this->tryCallCustomFunc();
    this->arrivedAtEnd();
}

void EggDialogueObject::Impl::show() {
    if (this->m_parentObject->m_startObject == nullptr) {
        EggDialogueObject* startObject = this->m_parentObject;
        this->spreadStartObject(startObject);
        startObject->retain();
    }
    this->handleShow();
}

void EggDialogueObject::Impl::spreadStartObject(EggDialogueObject* startObject, bool doCheck) {
    if (doCheck && startObject == this->m_parentObject->m_startObject)
        return;

    this->m_parentObject->m_startObject = startObject;

    EggDialogueObject* next1 = this->getNextObject1();

    if (next1) {
        next1->m_impl->spreadStartObject(startObject);

        EggDialogueObject* next2 = this->getNextObject2();

        if (next2) {
            next2->m_impl->spreadStartObject(startObject);
        }
    }
}

std::string_view EggDialogueObject::Impl::getDescription() const {
    return "";
}

void EggDialogueObject::Impl::destroyChain() {
    EggDialogueObject* nextObject1 = this->m_parentObject->getNextObject1();
    EggDialogueObject* nextObject2 = this->m_parentObject->getNextObject2();

    if (nextObject1) {
        Impl* nO1i = nextObject1->m_impl;
        this->m_parentObject->m_nextObject1 = nullptr;
        if (nO1i)
            nO1i->destroyChain();
    }
    if (nextObject2) {
        Impl* nO2i = nextObject2->m_impl;
        this->m_parentObject->m_nextObject2 = nullptr;
        if (nO2i)
            nO2i->destroyChain();
    }
}

void EggDialogueObject::Impl::tryCallCustomFunc() {
    if (this->m_customFunc)
        this->m_customFunc();
}

void EggDialogueObject::Impl::arrivedAtEnd() noexcept {
    auto startObject = this->getStartObject();
    if (startObject) {
        //startObject->getImpl()->logObjects();
        startObject->release();
    }
}

EggDialogueObject* EggDialogueObject::Impl::getStartObject() const noexcept {
    return this->m_parentObject->m_startObject;
}

EggDialogueObject* EggDialogueObject::Impl::getNextObject1() const noexcept {
    return this->m_parentObject->getNextObject1();
}

EggDialogueObject* EggDialogueObject::Impl::getNextObject2() const noexcept {
    return this->m_parentObject->getNextObject2();
}

void EggDialogueObject::Impl::logObjects() {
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

EggDialogueObject::Impl::~Impl() {
    //log::debug("Destroying Impl with content \"{}\"", this->m_text);
}