#pragma once

class TimedEvent
{
public:
	TimedEvent();

private:
	float		m_TimeBetweenEvents;
	float		m_fNextEvent;
};
