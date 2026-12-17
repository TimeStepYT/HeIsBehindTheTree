#include "Impl.hpp"

class EggDialogueObject::Impl::Textbox : public EggDialogueObject::Impl {
protected:
    void handleShow() override;

public:
    std::string m_text = "";
    std::string m_title = "";
    std::string m_buttonText = "";

    [[nodiscard]] static Textbox* create(
        EggDialogueObject* parent, std::string const& title, std::string const& text, 
        std::string const& button = "OK", EggDialogueObject* nextObject = nullptr
    );

    [[nodiscard]] std::string_view getDescription() const override;
    
    void logObjects() override;
};