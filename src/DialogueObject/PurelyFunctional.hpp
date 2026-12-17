#include "Impl.hpp"

class EggDialogueObject::Impl::PurelyFunctional : public EggDialogueObject::Impl {
protected:
    void handleShow() override;

public:
    [[nodiscard]] static PurelyFunctional* create(EggDialogueObject* parent, geode::Function<void()> customFunc);

    [[nodiscard]] std::string_view getDescription() const override;
    
    void logObjects() override;
};