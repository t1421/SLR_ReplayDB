#ifndef WEB_Draft_Leave_H
#define WEB_Draft_Leave_H

#include "..\WEB\WEB_Utility.h"

class WEB_Container_Draft;

class WEB_Draft_Leave : public WebRefresh
{
public:

	WEB_Draft_Leave(WEB_Container_Draft*Con_);

	static broker* Bro;
	static void learnBro(broker *_Bro) { Bro = _Bro; }

	void WRefresh();
	

private:
	WEB_Container_Draft*Con;
};


#endif // WEB_Draft_Leave_H
