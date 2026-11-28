#pragma once

enum class ECallState
{
    IDLE,
    TRIGGERED,
    DIALING,
    CONNECTED,
    MSD_TRANSMISSION,
    VOICE_CALL,
    CALL_ENDED
};