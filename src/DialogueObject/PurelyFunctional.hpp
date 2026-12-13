#include "Impl.hpp"

class EggDialogueObject::Impl::PurelyFunctional : public EggDialogueObject::Impl {
protected:
    void handleShow() override;

public:
    static PurelyFunctional* create(EggDialogueObject* parent, geode::Function<void()> customFunc);

    std::string_view getDescription() override;
    
    void logObjects() override;
};