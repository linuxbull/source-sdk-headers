#pragma once
#include "datamap.h"

#ifndef NO_ENTITY_PREDICTION
#define DECLARE_PREDICTABLE()	virtual datamap_t *GetPredDescMap( void );
#define DECLARE_SIMPLE_DATADESC()
#else
#define DECLARE_PREDICTABLE()
#endif
