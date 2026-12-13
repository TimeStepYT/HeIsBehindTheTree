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

    class EggDialogueObject final : public cocos2d::CCObject {
    private:
        class Impl;

        Impl* m_impl;
        
        geode::Ref<cocos2d::CCObject> m_nextObject1;
        geode::Ref<cocos2d::CCObject> m_nextObject2;

        EggDialogueObject* m_startObject = nullptr;

    public:
        // Creates an EggDialogueObject for text
        GEODE_EVENT_EXPORT_MEMBER_STATIC(EggDialogueObject*, create, (std::string title, std::string text, std::string button = "OK", EggDialogueObject* nextObject = nullptr), (title, text, button, nextObject));

        // Creates an EggDialogueObject for choices
        GEODE_EVENT_EXPORT_MEMBER_STATIC(EggDialogueObject*, createChoice, (
            std::string title, std::string text, std::string button1 = "Yes", std::string button2 = "No", EggDialogueObject* nextObject1 = nullptr, EggDialogueObject* nextObject2 = nullptr
        ), (title, text, button1, button2, nextObject1, nextObject2));
        
        // Creates an EggDialogueObject for dialogue
        GEODE_EVENT_EXPORT_MEMBER_STATIC(EggDialogueObject*, createDialogue, (
            std::string characterName, std::string text, cocos2d::CCNode* characterPortrait, EggDialogueObject* nextObject = nullptr
        ), (characterName, text, characterPortrait, nextObject));
        
        // Creates an EggDialogueObject for dialogue
        GEODE_EVENT_EXPORT_MEMBER_STATIC(EggDialogueObject*, createDialogue, (
            std::string characterName, std::string text, int characterPortraitID, EggDialogueObject* nextObject = nullptr
        ), (characterName, text, characterPortraitID, nextObject));

        // Creates an purely functional EggDialogueObject
        GEODE_EVENT_EXPORT_MEMBER_STATIC(EggDialogueObject*, createPurelyFunctional, (geode::Function<void()> customFunc), (std::move(customFunc)));
        
        // Sets the custom function on an EggDialogueObject
        GEODE_EVENT_EXPORT_MEMBER(EggDialogueObject, void, setCustomFunc, (geode::Function<void()> customFunc), (this, std::move(customFunc)));

        // Sets the next two EggDialogueObjects that should be shown depending on which choice was pressed.
        // Obviously meant for choices but it works for normal objects as well I guess...
        GEODE_EVENT_EXPORT_MEMBER(EggDialogueObject, void, setNextObjects, (EggDialogueObject* nextObject1, EggDialogueObject* nextObject2 = nullptr), (this, nextObject1, nextObject2));
        
        // Gets the object that would show if the 1st choice is pressed (the only choice on normal text dialogues)
        GEODE_EVENT_EXPORT_MEMBER(EggDialogueObject, EggDialogueObject*, getNextObject1, (), (this));
        
        // Gets the object that would show if the 2nd choice is pressed (only makes sense to use on choice dialogues)
        GEODE_EVENT_EXPORT_MEMBER(EggDialogueObject, EggDialogueObject*, getNextObject2, (), (this));

        GEODE_EVENT_EXPORT_MEMBER(EggDialogueObject, std::string_view, getDescription, (), (this));

        // shows the EggDialogueObject. Use with the first EggDialogueObject that you want to show.
        GEODE_EVENT_EXPORT_MEMBER(EggDialogueObject, void, show, (), (this));

        ~EggDialogueObject();
    };
}
