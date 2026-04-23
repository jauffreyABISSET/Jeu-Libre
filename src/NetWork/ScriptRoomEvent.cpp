#include "pch.h"
#include "ScriptRoomEvent.h"

void ScriptRoomEvent::Init()
{
    
}

void ScriptRoomEvent::Update(float dt)
{
   
}


std::unique_ptr<Script> ScriptRoomEvent::Clone() const
{
    return std::make_unique<ScriptRoomEvent>(*this);
}

void ScriptRoomEvent::SetDistanceToTrigger(float range)
{
    m_triggerEventRange = range;
}
