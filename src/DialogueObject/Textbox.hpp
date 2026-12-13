#include "Impl.hpp"

class EggDialogueObject::Impl::Textbox : public EggDialogueObject::Impl {
protected:
    void handleShow() override;

public:
    std::string m_text = "";
    std::string m_title = "";
    std::string m_buttonText = "";

    static Textbox* create(
        EggDialogueObject* parent, std::string const& title, std::string const& text, 
        std::string const& button = "OK", EggDialogueObject* nextObject = nullptr
    );

    std::string_view getDescription() override;
    
    void logObjects() override;
};