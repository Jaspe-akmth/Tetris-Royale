#pragma once
#include <atomic>

/**
 * @brief Global atomic flag indicating whether the chat is blocked.
 * 
 * This variable is used to control the state of the chat functionality across the application.
 * When set to `true`, the chat is blocked and cannot be used.
 */
extern std::atomic<bool> isChatBlocked;
