#ifndef __TOUHOUDANMAKUFU_DNHSCRIPT__
#define __TOUHOUDANMAKUFU_DNHSCRIPT__

#include"DnhCommon.hpp"


/**********************************************************
//DnhScript
**********************************************************/
class DnhScript : public ManagedScript
{

	protected:
		explicit DnhScript(const ObjectManagerRef& manager);

	public:
		DnhScript();
};

#endif
