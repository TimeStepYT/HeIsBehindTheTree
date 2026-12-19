#include "Impl.hpp"

class EggDialogueObject::Impl::Dialoguebox : public EggDialogueObject::Impl {
protected:
    void handleShow() override;
    void dialogClosed(DialogLayer* layer);
    void fillWithObjects(cocos2d::CCArray* array, Dialoguebox* start);
    
    EggDialogueObject* m_nextAfterMerge = nullptr;
    
    class DLDelegate : public DialogDelegate {
    protected:
        void dialogClosed(DialogLayer* layer) override;
    public:
        Dialoguebox* m_origin = nullptr;
    };

public:
    std::string m_text = "";
    std::string m_characterName = "";
    cocos2d::CCNode* m_characterPortrait = nullptr;
    int m_characterPortraitID = 15;
    cocos2d::ccColor3B m_nameColor{255, 255, 255};
    float m_textScale = 1.f;
    bool m_unkskippable = false;

    [[nodiscard]] static Dialoguebox* create(
        EggDialogueObject* parent, std::string const& characterName, std::string const& text, 
        cocos2d::CCNode* characterPortrait, EggDialogueObject* nextObject = nullptr
    );

    [[nodiscard]] static Dialoguebox* create(
        EggDialogueObject* parent, std::string const& characterName, std::string const& text, 
        int characterPortraitID, EggDialogueObject* nextObject = nullptr
    );

    [[nodiscard]] std::string_view getDescription() const override;
    
    void logObjects() override;
};