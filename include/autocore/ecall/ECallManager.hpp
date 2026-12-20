#pragma once

#include "autocore/common/CrashReport.hpp"
#include "autocore/ecall/ECallState.hpp"

namespace autocore
{

class ECallManager
{
public:

    ECallManager();

    void triggerECall(const CrashReport& report);

private:

    void transitionTo(ECallState state);

private:

    ECallState m_state;
};

} // namespace autocore