#define GEODE_DEFINE_EVENT_EXPORTS
#include "../api/API.hpp"
#include "EggTree.hpp"
#include "EggFloor.hpp"
#include "DialogueObject/Impl.hpp"
#include "DialogueObject/Textbox.hpp"
#include "DialogueObject/Choicebox.hpp"
#include "DialogueObject/Dialoguebox.hpp"
#include "DialogueObject/PurelyFunctional.hpp"

#include <algorithm>

using namespace geode::prelude;

template<typename T>
bool contains(std::span<std::string> list, T item) {
    return std::find(list.begin(), list.end(), item) != list.end();
}

namespace heisbehindthetree {
    std::string const receivedKey = "external-eggs-received";
    std::string const storedKey = "external-eggs-stored";
    std::string const customStoredKey = "external-eggs-stored-custom";

    Result<bool> receiveEgg(Mod* originMod) {
        auto const id = originMod->getID();

        auto receivedEggs = Mod::get()->getSavedValue<std::vector<std::string>>(receivedKey);

        if (originMod == Mod::get())
            return Err("You are not allowed to receive this egg externally");

        if (contains(receivedEggs, id)) {
            return Err("Egg was already received");
        }
        receivedEggs.push_back(id);

        Mod::get()->setSavedValue(receivedKey, receivedEggs);

        return Ok(true);
    }

    Result<bool> wasEggReceived(Mod* originMod) {
        auto receivedEggs = Mod::get()->getSavedValue<std::vector<std::string>>(receivedKey);
        auto const id = originMod->getID();

        if (originMod == Mod::get()) { // If for some reason you want to know if my egg was received
            return Ok(Mod::get()->getSavedValue<bool>("received-egg"));
        }

        bool const res = contains(receivedEggs, id);

        return Ok(res);
    }
    Result<bool> storeEgg(bool storeInCustomLocation, Mod* originMod) {
        auto const id = originMod->getID();

        auto storedEggs = Mod::get()->getSavedValue<std::vector<std::string>>(storedKey);
        
        if (originMod == Mod::get())
            return Err("You are not allowed to store this egg externally");

        if (contains(storedEggs, id)) {
            return Err("Egg was already stored");
        }
        storedEggs.push_back(id);
        
        if (storeInCustomLocation) {
            auto storedCustomEggs = Mod::get()->getSavedValue<std::vector<std::string>>(customStoredKey);
            storedCustomEggs.push_back(id);
            Mod::get()->setSavedValue(customStoredKey, storedCustomEggs);
        }

        Mod::get()->setSavedValue(storedKey, storedEggs);

        return Ok(true);
    }

    Result<bool> wasEggStored(Mod* originMod) {
        auto storedEggs = Mod::get()->getSavedValue<std::vector<std::string>>(storedKey);
        auto const id = originMod->getID();

        if (originMod == Mod::get()) { // If for some reason you want to know if my egg was stored
            return Ok(Mod::get()->getSavedValue<bool>("stored-egg"));
        }

        bool res = contains(storedEggs, id);

        return Ok(res);
    }

    Result<CCNode*> createTree() {
        EggTree* tree = EggTree::create();
        tree->setID("tree");

        return Ok(tree);
    }

    Result<CCNode*> createFloor() {
        EggFloor* floor = EggFloor::create();
        floor->setID("floor");

        return Ok(floor);
    }

    Result<CCNode*> createFloorWithSize(CCSize size) {
        EggFloor* floor = EggFloor::createWithSize(size);
        floor->setID("floor");

        return Ok(floor);
    }

    EggDialogueObject* EggDialogueObject::createChoice(std::string title, std::string text, std::string button1, std::string button2, EggDialogueObject* nextObject1, EggDialogueObject* nextObject2) {
        EggDialogueObject* object = new EggDialogueObject();

        if (!object) {
            delete object;
            return nullptr;
        }

        object->autorelease();

        object->m_impl = Impl::Choicebox::create(object, title, text, button1, button2, nextObject1, nextObject2);
        return object;
    }

    EggDialogueObject* EggDialogueObject::create(std::string title, std::string text, std::string button, EggDialogueObject* nextObject) {
        EggDialogueObject* object = new EggDialogueObject();

        if (!object) {
            delete object;
            return nullptr;
        }

        object->autorelease();

        object->m_impl = Impl::Textbox::create(object, title, text, button, nextObject);

        return object;
    }

    EggDialogueObject* EggDialogueObject::createDialogue(std::string characterName, std::string text, CCNode* characterPortrait, EggDialogueObject* nextObject) {
        EggDialogueObject* object = new EggDialogueObject();

        if (!object) {
            delete object;
            return nullptr;
        }

        object->autorelease();

        object->m_impl = Impl::Dialoguebox::create(object, characterName, text, characterPortrait, nextObject);

        return object;
    }

    EggDialogueObject* EggDialogueObject::createDialogue(std::string characterName, std::string text, int characterPortraitID, EggDialogueObject* nextObject) {
        EggDialogueObject* object = new EggDialogueObject();

        if (!object) {
            delete object;
            return nullptr;
        }

        object->autorelease();

        object->m_impl = Impl::Dialoguebox::create(object, characterName, text, characterPortraitID, nextObject);

        return object;
    }

    EggDialogueObject* EggDialogueObject::createPurelyFunctional(geode::Function<void()> customFunc) {
        EggDialogueObject* object = new EggDialogueObject();

        if (!object) {
            delete object;
            return nullptr;
        }

        object->autorelease();
        object->m_impl = Impl::PurelyFunctional::create(object, std::move(customFunc));

        return object;

    }

    void EggDialogueObject::show() {
        this->m_impl->show();
    }

    void EggDialogueObject::setNextObjects(EggDialogueObject* nextObject1, EggDialogueObject* nextObject2) {
        this->m_nextObject1 = nextObject1;
        this->m_nextObject2 = nextObject2;

        if (this->m_startObject) {
            this->m_impl->spreadStartObject(this->m_startObject, false);
        }
    }

    void EggDialogueObject::setCustomFunc(geode::Function<void ()> customFunc) {
        this->m_impl->setCustomFunc(std::move(customFunc));
    }

    EggDialogueObject* EggDialogueObject::getNextObject1() {
        if (!this->m_nextObject1)
            return nullptr;
        return typeinfo_cast<EggDialogueObject*>(this->m_nextObject1.data());
    }

    EggDialogueObject* EggDialogueObject::getNextObject2() {
        if (!this->m_nextObject2)
            return nullptr;
        return typeinfo_cast<EggDialogueObject*>(this->m_nextObject2.data());
    }

    std::string_view EggDialogueObject::getDescription() {
        return this->m_impl->getDescription();
    }

    EggDialogueObject::~EggDialogueObject() {
        log::debug("EggDialogueObject with the content \"{}\" was destroyed", this->getDescription());
        EggDialogueObject* startObject = this->m_startObject;
        if (startObject == this) {
            Impl* impl = startObject->m_impl;
            if (impl)
                impl->destroyChain();
        }
        
        delete this->m_impl;
    }
}