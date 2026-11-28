#pragma once

#include "../common/Events.hpp"
#include "ECallState.hpp"

class ECallManager
{
public:

    ECallManager();

    void triggerECall(const CrashEvent& event);

private:

    void transitionTo(ECallState state);

private:

    ECallState m_state;
};