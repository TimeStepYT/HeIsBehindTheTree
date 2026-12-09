#define GEODE_DEFINE_EVENT_EXPORTS
#include "../api/API.hpp"
#include "EggTree.hpp"
#include "EggFloor.hpp"
#include "DialogueObject.hpp"

#include <algorithm>
#include <optional>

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

    EggDialogueObject EggDialogueObject::createChoice(std::string title, std::string text, std::string button1, std::string button2, EggDialogueObject* nextObject1, EggDialogueObject* nextObject2) {
        EggDialogueObject object;
        DialogueObject* nextDO1 = nullptr;
        DialogueObject* nextDO2 = nullptr;

        if (nextObject1)
            nextDO1 = typeinfo_cast<DialogueObject*>(nextObject1->m_dialogueObject.data());
        if (nextObject2)
            nextDO2 = typeinfo_cast<DialogueObject*>(nextObject2->m_dialogueObject.data());

        object.m_dialogueObject = DialogueObject::createChoice(title, text, button1, button2, nextDO1, nextDO2);
        return object;
    }

    EggDialogueObject EggDialogueObject::create(std::string title, std::string text, std::string button, EggDialogueObject* nextObject) {
        EggDialogueObject object;
        DialogueObject* nextDO = nullptr;

        if (nextObject)
            nextDO = typeinfo_cast<DialogueObject*>(nextObject->m_dialogueObject.data());

        object.m_dialogueObject = DialogueObject::create(title, text, button, nextDO);
        return object;
    }

    EggDialogueObject EggDialogueObject::createPurelyFunctional(geode::Function<void()> customFunc) {
        EggDialogueObject object;
        object.m_dialogueObject = DialogueObject::createOnlyFunction(std::move(customFunc));
        return object;

    }

    void EggDialogueObject::show() {
        if (auto dObj = typeinfo_cast<DialogueObject*>(this->m_dialogueObject.data()))
            dObj->show();
    }

    void EggDialogueObject::setNextObject(EggDialogueObject nextObject1) {
        DialogueObject* dOnObject = typeinfo_cast<DialogueObject*>(this->m_dialogueObject.data());
        DialogueObject* dNextObject1 = typeinfo_cast<DialogueObject*>(nextObject1.m_dialogueObject.data());

        if (!dOnObject)
            return;

        if (dOnObject->m_hasTwoButtons) {
            log::debug("Please use setNextObjects() instead! (For \"{}\")", dOnObject->m_text);
        }

        dOnObject->setNextObjects(dNextObject1);
    }

    void EggDialogueObject::setNextObjects(EggDialogueObject nextObject1, EggDialogueObject nextObject2) {
        DialogueObject* dOnObject = typeinfo_cast<DialogueObject*>(this->m_dialogueObject.data());
        DialogueObject* dNextObject1 = typeinfo_cast<DialogueObject*>(nextObject1.m_dialogueObject.data());
        DialogueObject* dNextObject2 = typeinfo_cast<DialogueObject*>(nextObject2.m_dialogueObject.data());
        
        if (!dOnObject)
            return;

        if (!dOnObject->m_hasTwoButtons) {
            log::debug("Please use setNextObject() for EggDialogueObject with the contents \"{}\" instead. The 2nd parameter will be unused.", dOnObject->m_text);
        }

        dOnObject->setNextObjects(dNextObject1, dNextObject2);
    }

    void EggDialogueObject::setCustomFunc(geode::Function<void ()> customFunc) {
        DialogueObject* dObj = typeinfo_cast<DialogueObject*>(this->m_dialogueObject.data());
        if (!dObj)
            return;

        dObj->setCustomFunc(std::move(customFunc));
    }
}