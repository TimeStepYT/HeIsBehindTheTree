#include "Impl.hpp"

class EggDialogueObject::Impl::Choicebox : public EggDialogueObject::Impl {
protected:
    void handleShow() override;
public:
    std::string m_text = "";
    std::string m_title = "";
    std::string m_buttonText1 = "";
    std::string m_buttonText2 = "";

    static Choicebox* create(
        EggDialogueObject* parent, std::string const& title, std::string const& text, 
        std::string const& button1 = "Yes", std::string const& button2 = "No",
        EggDialogueObject* nextObject1 = nullptr, EggDialogueObject* nextObject2 = nullptr
    );

    std::string_view getDescription() override;
    
    void logObjects() override;
};