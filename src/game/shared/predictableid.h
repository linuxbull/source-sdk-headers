#pragma once

#if !defined( NO_ENTITY_PREDICTION )

class CPredictableId
{
public:
	CPredictableId( void );

private:
	struct bitfields
	{
		 unsigned int ack		: 1;
		 unsigned int player	: 5;
		 unsigned int command	: 10;
		 unsigned int hash		: 12;
		 unsigned int instance	: 4;
	} m_PredictableID;
};

#endif
