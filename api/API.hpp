#pragma once

#include <Geode/Geode.hpp>
#include <Geode/loader/EventExport.hpp>

#undef MY_MOD_ID
#define MY_MOD_ID "timestepyt.heisbehindthetree"


class DialogueObject;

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

    namespace dialogue_object {
        // Creates a DialogueObject for text
        // Please retain and release manually.
        GEODE_EVENT_EXPORT(DialogueObject*, create, (std::string title, std::string text, std::string button = "OK", DialogueObject* nextObject = nullptr), (title, text, button, nextObject));
        
        // Creates a DialogueObject for choices
        // Please retain and release manually.
        GEODE_EVENT_EXPORT(DialogueObject*, createChoice, (
            std::string title, std::string text, std::string button1 = "Yes", std::string button2 = "No", DialogueObject* nextObject1 = nullptr, DialogueObject* nextObject2 = nullptr
        ), (title, text, button1, button2, nextObject1, nextObject2));

        // Creates a purely functional DialogueObject
        // Please retain and release manually.
        GEODE_EVENT_EXPORT(DialogueObject*, createPurelyFunctional, (geode::Function<void()> customFunc), (std::move(customFunc)));

        // shows the DialogueObject. Use with the first DialogueObject that you want to show.
        GEODE_EVENT_EXPORT(void, show, (DialogueObject* object), (object));
    }
}
