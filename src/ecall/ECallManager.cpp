#include "autocore/ecall/ECallManager.hpp"
#include "autocore/logger/Logger.hpp"

#include <thread>
#include <chrono>

namespace autocore
{

ECallManager::ECallManager() : m_state(ECallState::IDLE)
{
}

void ECallManager::triggerECall(const CrashReport& report)
{
    (void)report;      // We'll use it later

    transitionTo(ECallState::TRIGGERED);

    std::this_thread::sleep_for(std::chrono::seconds(1));

    transitionTo(ECallState::DIALING);

    std::this_thread::sleep_for(std::chrono::seconds(1));

    transitionTo(ECallState::CONNECTED);

    std::this_thread::sleep_for(std::chrono::seconds(1));

    transitionTo(ECallState::MSD_TRANSMISSION);

    std::this_thread::sleep_for(std::chrono::seconds(2));

    transitionTo(ECallState::VOICE_CALL);

    std::this_thread::sleep_for(std::chrono::seconds(3));

    transitionTo(ECallState::CALL_ENDED);

    transitionTo(ECallState::IDLE);
}

void ECallManager::transitionTo(ECallState state)
{
    m_state = state;

    switch(state)
    {
        case ECallState::IDLE:
            Logger::log("[Ecall] Transitioned to IDLE state");
            break;
        case ECallState::TRIGGERED:
            Logger::log("[Ecall] Transitioned to TRIGGERED state");
            break;
        case ECallState::DIALING:
            Logger::log("[Ecall] Transitioned to DIALING state");
            break;
        case ECallState::CONNECTED:
            Logger::log("[Ecall] Transitioned to CONNECTED state");
            break;
        case ECallState::MSD_TRANSMISSION:
            Logger::log("[Ecall] Transitioned to MSD_TRANSMISSION state");
            break;
        case ECallState::VOICE_CALL:
            Logger::log("[Ecall] Transitioned to VOICE_CALL state");
            break;
        case ECallState::CALL_ENDED:
            Logger::log("[Ecall] Transitioned to CALL_ENDED state");
            break;
        default:
            Logger::log("[Ecall] Transitioned to unknown state");
            break;
    }
}

} // namespace autocore