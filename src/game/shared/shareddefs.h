#pragma once

typedef short HSOUNDSCRIPTHANDLE;

#if defined( TF_DLL ) || defined( TF_CLIENT_DLL )
enum
{
	VISION_MODE_NONE = 0,
	VISION_MODE_PYRO,
	VISION_MODE_HALLOWEEN,
	VISION_MODE_ROME,

	MAX_VISION_MODES
};
#endif
