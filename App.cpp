#include"App.h"
#include"mainframe.h"
#include<wx/wx.h>

wxIMPLEMENT_APP(App);

bool App::OnInit()
{
	mainframe *Login = new mainframe("ATM MACHINE");
	//Login->SetClientSize(800, 600);
	Login->Center();
	Login->Show();
	return true;
}
