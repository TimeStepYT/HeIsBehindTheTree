#include "Impl.hpp"

class EggDialogueObject::Impl::PurelyFunctional : public EggDialogueObject::Impl {
public:
    static PurelyFunctional* create(EggDialogueObject* parent, geode::Function<void()> customFunc);

    std::string_view getDescription() override;
    
    void logObjects() override;
    void show() override;
};