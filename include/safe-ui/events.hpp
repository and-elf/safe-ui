#pragma once

namespace safe_ui
{
    
namespace event
{
    enum class EventType {
        None,
        Increase,
        Decrease,
        Accept,
        Back,
        Quit,
        SaveRequest,
    };
    
} // namespace event

} // namespace safe_ui