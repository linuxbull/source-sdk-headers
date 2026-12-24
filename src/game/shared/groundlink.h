#pragma once
#include "ehandle.h"

class C_BaseEntity;
typedef CHandle<C_BaseEntity> EHANDLE;

struct groundlink_t
{
	EHANDLE					entity;
	groundlink_t			*nextLink;
	groundlink_t			*prevLink;
};
