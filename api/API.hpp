#pragma once

#include <optional>
#include <Geode/Geode.hpp>
#include <Geode/loader/EventExport.hpp>

#undef MY_MOD_ID
#define MY_MOD_ID "timestepyt.heisbehindthetree"

namespace heisbehindthetree {

    // Adds the egg from your mod to the list.
    //
    // The return value can be ignored, it just tells you if it was successful.
    GEODE_EVENT_EXPORT(geode::Result<bool>, receiveEgg, (geode::Mod* originMod = geode::Mod::get()), (originMod));

    GEODE_EVENT_EXPORT(geode::Result<bool>, wasEggReceived, (geode::Mod* originMod = geode::Mod::get()), (originMod));
    
    // Adds the egg from your mod to the list.
    //
    // The return value can be ignored, it just tells you if it was successful.
    GEODE_EVENT_EXPORT(geode::Result<bool>, storeEgg, (bool storeInCustomLocation = false, geode::Mod* originMod = geode::Mod::get()), (storeInCustomLocation, originMod));
    
    GEODE_EVENT_EXPORT(geode::Result<bool>, wasEggStored, (geode::Mod* originMod = geode::Mod::get()), (originMod));

    // Creates the tree node and returns it
    GEODE_EVENT_EXPORT(geode::Result<cocos2d::CCNode*>, createTree, (), ());

    // Creates the floor node for fullscreen and returns it
    GEODE_EVENT_EXPORT(geode::Result<cocos2d::CCNode*>, createFloor, (), ());

    // Creates the floor node for your given size
    GEODE_EVENT_EXPORT(geode::Result<cocos2d::CCNode*>, createFloorWithSize, (cocos2d::CCSize size), (size));

    struct EggDialogueObject {
        geode::Ref<cocos2d::CCObject> m_dialogueObject;

        // Creates an EggDialogueObject for text
        GEODE_EVENT_EXPORT_MEMBER_STATIC(EggDialogueObject, create, (std::string title, std::string text, std::string button = "OK", EggDialogueObject* nextObject = nullptr), (title, text, button, nextObject));

        // Creates an EggDialogueObject for choices
        GEODE_EVENT_EXPORT_MEMBER_STATIC(EggDialogueObject, createChoice, (
            std::string title, std::string text, std::string button1 = "Yes", std::string button2 = "No", EggDialogueObject* nextObject1 = nullptr, EggDialogueObject* nextObject2 = nullptr
        ), (title, text, button1, button2, nextObject1, nextObject2));

        // Creates an purely functional EggDialogueObject
        GEODE_EVENT_EXPORT_MEMBER_STATIC(EggDialogueObject, createPurelyFunctional, (geode::Function<void()> customFunc), (std::move(customFunc)));
        
        // Sets the custom function on an EggDialogueObject
        GEODE_EVENT_EXPORT_MEMBER(EggDialogueObject, void, setCustomFunc, (geode::Function<void()> customFunc), (this, std::move(customFunc)));

        // Sets the next EggDialogueObject that should be shown.
        GEODE_EVENT_EXPORT_MEMBER(EggDialogueObject, void, setNextObject, (EggDialogueObject nextObject1), (this, nextObject1));

        // Sets the next two EggDialogueObjects that should be shown depending on which choice was pressed.
        // Obviously meant for choices but it works for normal objects as well I guess...
        GEODE_EVENT_EXPORT_MEMBER(EggDialogueObject, void, setNextObjects, (EggDialogueObject nextObject1, EggDialogueObject nextObject2), (this, nextObject1, nextObject2));

        // shows the EggDialogueObject. Use with the first EggDialogueObject that you want to show.
        GEODE_EVENT_EXPORT_MEMBER(EggDialogueObject, void, show, (), (this));
    };
}
