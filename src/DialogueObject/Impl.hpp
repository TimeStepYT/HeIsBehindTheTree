#pragma once

#include <Geode/cocos/cocoa/CCObject.h>
#include "../../../api/API.hpp"

using EggDialogueObject = heisbehindthetree::EggDialogueObject;

class heisbehindthetree::EggDialogueObject::Impl {
private:
    friend class EggDialogueObject;
    class Textbox;
    class Choicebox;
    class Dialoguebox;
    class PurelyFunctional;

    Impl() = default;
    Impl(Impl const&) = delete;
    Impl(Impl&&) = delete;
    Impl& operator=(Impl const&) = delete;
    Impl& operator=(Impl&&) = delete;
protected:
    EggDialogueObject* m_parentObject;
    bool m_debugLogged = false;
    geode::Function<void()> m_customFunc;
    
    void destroyChain();
    void tryCallCustomFunc();
    // Don't forget to add a call to arrivedAtEnd() in there
    virtual void handleShow();

public:
    void setCustomFunc(geode::Function<void()> customFunc);
    void spreadStartObject(EggDialogueObject* startObject, bool doCheck = true);
    void arrivedAtEnd() noexcept;
    void show();

    [[nodiscard]] EggDialogueObject* getStartObject() const noexcept;
    [[nodiscard]] EggDialogueObject* getNextObject1() const noexcept;
    [[nodiscard]] EggDialogueObject* getNextObject2() const noexcept;
    
    [[nodiscard]] virtual std::string_view getDescription() const;
    virtual void logObjects();

    virtual ~Impl();
};