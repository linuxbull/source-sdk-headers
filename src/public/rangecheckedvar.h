#pragma once

template< class T, int minValue, int maxValue, int startValue >
class CRangeCheckedVar
{
public:
	CRangeCheckedVar() { m_Val = startValue; }
	operator const T&() const { return m_Val; }

private:
	T m_Val;
};
