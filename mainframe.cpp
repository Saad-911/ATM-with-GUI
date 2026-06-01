#include "mainframe.h"
#include<wx/wx.h>
#include<fstream>
#include<cstdlib>
#include<ctime>
#include<iomanip>
#include<sstream>




using namespace std;

mainframe::mainframe(const wxString& title) : wxFrame(nullptr, wxID_ANY, title,	wxDefaultPosition, wxDefaultSize, wxDEFAULT_FRAME_STYLE & ~(wxRESIZE_BORDER | wxMAXIMIZE_BOX))
{
	cur_panel = nullptr;
	ShowMainScreen();
}


void mainframe::LogActivity(string acc, string action) {
	ofstream logFile("transactions.log", ios::app);
	if (logFile.is_open()) {
		// Get current date and time
		time_t now = time(0);
		char* dt = ctime(&now);
		string timestamp(dt);
		timestamp.pop_back(); // Remove the extra newline at the end of ctime

		// Format: [Date Time] Account: 12345 | Action: Login
		logFile << "[" << timestamp << "] Account: " << acc << " | Action: " << action << endl;
		logFile.close();
	}
}



void mainframe::focus(wxFocusEvent& evt) //Focus Event of Login screen
{
	// Update the tracker to the box that just received focus
	Active_Num = (wxTextCtrl*)evt.GetEventObject();

	// Letting the event continue so the blinking cursor shows up
	evt.Skip();
}



//Defining Event Functionality of Login Screen

void mainframe::bt_login(wxCommandEvent& evt) //Login button on Login screen
{
	//Validation logic
	string account_num_2 = Acc_Num->GetValue().ToStdString();
	string account_pin_2 = Pass_Num->GetValue().ToStdString();

	if (authenticateUser(account_num_2, account_pin_2)) {

		LogActivity(account_num_2, "Login Successful");

		wxMessageBox("Login Successful!", "Success", wxOK | wxICON_INFORMATION);
		ShowDashboardScreen();
		this->Layout();
	}
	else {
		wxMessageBox("Login Failed!", "Error", wxOK | wxICON_ERROR);
	}
	
}

void mainframe::bt_back(wxCommandEvent& evt)
{
	ShowMainScreen();
	this->Layout();
}

//void mainframe::bt_create_acc(wxCommandEvent& evt)
//{
//	//ShowCreateAccoutn
//}

void mainframe::login_in_han(wxString digit) //Function for 0-9 buttons
{
	if (Active_Num)
	{
		int cur_len = Active_Num->GetValue().Length();
		int max_length = (Active_Num == Acc_Num) ? 6 : 4; // Conditional Operator

		if (cur_len < max_length)
		{
			Active_Num->AppendText(digit);
		}
	}
}

void mainframe::bt1(wxCommandEvent& evt)
{
	login_in_han("1");
}

void mainframe::bt2(wxCommandEvent& evt)
{
	login_in_han("2");
}

void mainframe::bt3(wxCommandEvent& evt)
{
	login_in_han("3");
}

void mainframe::bt4(wxCommandEvent& evt)
{
	login_in_han("4");
}

void mainframe::bt5(wxCommandEvent& evt)
{
	login_in_han("5");
}

void mainframe::bt6(wxCommandEvent& evt)
{
	login_in_han("6");
}

void mainframe::bt7(wxCommandEvent& evt)
{
	login_in_han("7");
}

void mainframe::bt8(wxCommandEvent& evt)
{
	login_in_han("8");
}

void mainframe::bt9(wxCommandEvent& evt)
{
	login_in_han("9");
}

void mainframe::bt0(wxCommandEvent& evt)
{
	login_in_han("0");
}

void mainframe::bt_del(wxCommandEvent& evt) //button del
{
	if (Active_Num)
	{
		wxString cur_acc = Active_Num->GetValue();
		cur_acc.RemoveLast();
		Active_Num->SetValue(cur_acc);
	}
}

void mainframe::bt_cl(wxCommandEvent& evt) //button cl
{
	if (Active_Num)
		Active_Num->SetValue("");
}

// Function to authenticate user
bool mainframe::authenticateUser(string inputAccount, string inputPIN) {
	ifstream file("accounts.txt");
	if (!file) {
		wxMessageBox("An error occured while accessing your data\nPlease try again", "Error", wxOK | wxICON_ERROR);
		return false;
	}

	string line;
	while (getline(file, line)) {
		// Use a stringstream to parse the comma-separated line
		stringstream ss(line);
		string acc, pin, name, balance;

		// Read up to the comma for each part
		if (getline(ss, acc, ',') && getline(ss, pin, ',') && getline(ss, name, ',') && getline(ss, balance, '\n')) {
			// Remove any leading/trailing spaces from the parsed strings
			acc.erase(0, acc.find_first_not_of(" "));
			acc.erase(acc.find_last_not_of(" ") + 1);

			pin.erase(0, pin.find_first_not_of(" "));
			pin.erase(pin.find_last_not_of(" ") + 1);

			balance.erase(0, balance.find_first_not_of(" "));
			balance.erase(balance.find_last_not_of(" ") + 1);

			if (inputAccount == acc && inputPIN == pin) {
				global_acc = acc;
				global_pin = pin;
				global_name = name;
				global_balance = stod(balance);
				file.close();
				return true;
			}
		}
	}

	file.close();
	return false;
}




//Login Screen Function

void mainframe::ShowLoginScreen()
{
	if (cur_panel)
		cur_panel->Destroy(); //Clear Old Screen

	this->SetClientSize(wxSize(550, 600));

	cur_panel = new wxPanel(this);

	this->Center();

	//Creating Static Text

	wxStaticText* login_text = new wxStaticText(cur_panel, wxID_ANY, "Login", wxPoint(230, 50));
	wxStaticText* Acc_Text = new wxStaticText(cur_panel, wxID_ANY, "Account Number : ", wxPoint(140, 130));
	wxStaticText* Pass_Text = new wxStaticText(cur_panel, wxID_ANY, "Account Password : ", wxPoint(140, 190));

	//Creating Buttons

	btn_back = new wxButton(cur_panel, wxID_ANY, "Go Back", wxPoint(200, 250), wxSize(70, 50));
	btn_login = new wxButton(cur_panel, wxID_ANY, "Login", wxPoint(300, 250), wxSize(70, 50));
	//btn_create_acc = new wxButton(cur_panel, wxID_ANY, "Create Account", wxPoint(350, 250), wxSize(100, 50));
	btn1 = new wxButton(cur_panel, wxID_ANY, "1", wxPoint(150, 310), wxSize(70, 50));
	btn2 = new wxButton(cur_panel, wxID_ANY, "2", wxPoint(250, 310), wxSize(70, 50));
	btn3 = new wxButton(cur_panel, wxID_ANY, "3", wxPoint(350, 310), wxSize(70, 50));
	btn4 = new wxButton(cur_panel, wxID_ANY, "4", wxPoint(150, 370), wxSize(70, 50));
	btn5 = new wxButton(cur_panel, wxID_ANY, "5", wxPoint(250, 370), wxSize(70, 50));
	btn6 = new wxButton(cur_panel, wxID_ANY, "6", wxPoint(350, 370), wxSize(70, 50));
	btn7 = new wxButton(cur_panel, wxID_ANY, "7", wxPoint(150, 430), wxSize(70, 50));
	btn8 = new wxButton(cur_panel, wxID_ANY, "8", wxPoint(250, 430), wxSize(70, 50));
	btn9 = new wxButton(cur_panel, wxID_ANY, "9", wxPoint(350, 430), wxSize(70, 50));
	btn0 = new wxButton(cur_panel, wxID_ANY, "0", wxPoint(250, 490), wxSize(70, 50));
	btn_del = new wxButton(cur_panel, wxID_ANY, "Delete", wxPoint(150, 490), wxSize(70, 50));
	btn_cl = new wxButton(cur_panel, wxID_ANY, "Clear", wxPoint(350, 490), wxSize(70, 50));

	//Creating Input Field

	Acc_Num = new wxTextCtrl(cur_panel, wxID_ANY, "", wxPoint(320, 130), wxSize(-1, -1), 0, wxTextValidator(wxFILTER_DIGITS));
	Pass_Num = new wxTextCtrl(cur_panel, wxID_ANY, "", wxPoint(320, 190), wxSize(-1, -1), wxTE_PASSWORD, wxTextValidator(wxFILTER_DIGITS));



	//Changing Font size of Static Text
	wxFont login_font = login_text->GetFont();
	login_font.SetPointSize(20);
	login_text->SetFont(login_font);

	Acc_Num->SetMaxLength(6);
	wxFont Acc_font = Acc_Text->GetFont();
	Acc_font.SetPointSize(14);
	Acc_Text->SetFont(Acc_font);

	Pass_Num->SetMaxLength(4);
	wxFont Pass_font = Pass_Text->GetFont();
	Pass_font.SetPointSize(14);
	Pass_Text->SetFont(Pass_font);



	//Binding Buttons and text fields

	Acc_Num->Bind(wxEVT_SET_FOCUS, &mainframe::focus, this);
	Pass_Num->Bind(wxEVT_SET_FOCUS, &mainframe::focus, this);

	btn_back->Bind(wxEVT_BUTTON, &mainframe::bt_back, this);
	btn_login->Bind(wxEVT_BUTTON, &mainframe::bt_login, this);
	//btn_create_acc->Bind(wxEVT_BUTTON, &mainframe::bt_create_acc, this);
	btn1->Bind(wxEVT_BUTTON, &mainframe::bt1, this);
	btn2->Bind(wxEVT_BUTTON, &mainframe::bt2, this);
	btn3->Bind(wxEVT_BUTTON, &mainframe::bt3, this);
	btn4->Bind(wxEVT_BUTTON, &mainframe::bt4, this);
	btn5->Bind(wxEVT_BUTTON, &mainframe::bt5, this);
	btn6->Bind(wxEVT_BUTTON, &mainframe::bt6, this);
	btn7->Bind(wxEVT_BUTTON, &mainframe::bt7, this);
	btn8->Bind(wxEVT_BUTTON, &mainframe::bt8, this);
	btn9->Bind(wxEVT_BUTTON, &mainframe::bt9, this);
	btn0->Bind(wxEVT_BUTTON, &mainframe::bt0, this);
	btn_del->Bind(wxEVT_BUTTON, &mainframe::bt_del, this);
	btn_cl->Bind(wxEVT_BUTTON, &mainframe::bt_cl, this);

	Active_Num = Acc_Num;

	this->Layout();
}



// Dashboard Screen Function

void mainframe::ShowDashboardScreen()
{
	if (cur_panel)
		cur_panel->Destroy(); //Clear Old Screen

	this->SetClientSize(wxSize(400, 400));

	cur_panel = new wxPanel(this);
	this->Center();

	wxStaticText* dashboard_text = new wxStaticText(cur_panel, wxID_ANY, "Dashboard", wxPoint(130, 50));
	wxStaticText* welcomeText = new wxStaticText(cur_panel, wxID_ANY, wxString::Format("Welcome,%s", global_name), wxPoint(25, 110));
	wxStaticText* balance_text = new wxStaticText(cur_panel, wxID_ANY, "Current Balance (PKR) : ", wxPoint(25,150));
	wxStaticText* proper_balance = new wxStaticText(cur_panel, wxID_ANY, wxString::Format("%.2f", global_balance), wxPoint(240, 150)); 



	//FOnt size

	wxFont dashboard_font = dashboard_text->GetFont();
	dashboard_font.SetPointSize(20);
	dashboard_text->SetFont(dashboard_font);

	wxFont proper_font = proper_balance->GetFont();
	proper_font.SetPointSize(14);
	proper_balance->SetFont(proper_font);

	wxFont balance_font = balance_text->GetFont();
	balance_font.SetPointSize(14);
	balance_text->SetFont(balance_font);

	wxFont welcomeFont = welcomeText->GetFont();
	welcomeFont.SetPointSize(14);
	welcomeText->SetFont(welcomeFont);

	//Buttons

	btn_dash_deposit = new wxButton(cur_panel, wxID_ANY, "Deposit", wxPoint(125, 210), wxSize(70, 50));
	btn_dash_withdraw = new wxButton(cur_panel, wxID_ANY, "Withdraw", wxPoint(205, 210), wxSize(70, 50));
	btn_dash_out = new wxButton(cur_panel, wxID_ANY, "Logout", wxPoint(165, 270), wxSize(70, 50));

	//Bindings

	btn_dash_out->Bind(wxEVT_BUTTON, &mainframe::dash_out, this);
	btn_dash_deposit->Bind(wxEVT_BUTTON, &mainframe::dash_deposit, this);
	btn_dash_withdraw->Bind(wxEVT_BUTTON, &mainframe::dash_withdraw, this);

	// Tell the window to refresh the layout
	this->Layout();
}



//Defining Events of Dashboard Screen

void mainframe::dash_out(wxCommandEvent& evt)
{

	LogActivity(global_acc, "Logout Successful");

	// 2. Security: Clear session data
	// This prevents the next person from seeing the previous balance
	global_acc = "";
	global_pin = "";
	global_name = "";
	global_balance = 0.0;

	wxMessageBox("Logout Successful!", "Success", wxOK | wxICON_INFORMATION);
	
	ShowMainScreen();

	// Refresh the layout to ensure everything appears in the right spot
	this->Layout();
}

void mainframe::dash_deposit(wxCommandEvent& evt)
{
	ShowDepositScreen();
	this->Layout();
}

void mainframe::dash_withdraw(wxCommandEvent& evt)
{
	ShowWithdrawScreen();
	this->Layout();
}


// Main Screen function

void mainframe::ShowMainScreen()
{
	if (cur_panel)
		cur_panel->Destroy(); //Clear Old Screen

	this->SetClientSize(wxSize(400, 400));

	cur_panel = new wxPanel(this, wxID_ANY, wxDefaultPosition, this->GetClientSize());

	this->Center();



	// Text
	wxStaticText* maintext_1 = new wxStaticText(cur_panel, wxID_ANY, "Welcome to ATM", wxPoint(90, 50));

	wxFont mainfont = maintext_1->GetFont();
	mainfont.SetPointSize(20);
	maintext_1->SetFont(mainfont);

	//buttons

	btn_main_create_acc = new wxButton(cur_panel, wxID_ANY, "Create Account", wxPoint(150, 170), wxSize(100, 50));
	btn_main_login = new wxButton(cur_panel, wxID_ANY, "Login", wxPoint(150, 230), wxSize(100, 50));
	btn_main_exit= new wxButton(cur_panel, wxID_ANY, "Exit", wxPoint(150, 290), wxSize(100, 50));



	//Binding buttons

	btn_main_login->Bind(wxEVT_BUTTON, &mainframe::main_login, this);
	btn_main_create_acc->Bind(wxEVT_BUTTON, &mainframe::main_create_acc, this);
	btn_main_exit->Bind(wxEVT_BUTTON, &mainframe::main_exit, this);

	

	// Tell the window to refresh the layout
	this->Layout();
}



//Main Screen Event Definitions

void mainframe::main_login(wxCommandEvent& evt) //login buttton
{
	ShowLoginScreen();
	this->Layout();
}

void mainframe::main_create_acc(wxCommandEvent& evt) //create account button
{
	ShowCreateAccount();
	this->Layout();
}

void mainframe::main_exit(wxCommandEvent& evt) //exit button
{

	this->Close(true);
}



// Create account Screen function

void mainframe::ShowCreateAccount()
{
	if (cur_panel)
		cur_panel->Destroy(); //Clear Old Screen

	this->SetClientSize(wxSize(800, 600));

	cur_panel = new wxPanel(this, wxID_ANY, wxDefaultPosition, this->GetClientSize());

	this->Center();



	// Text
	wxStaticText* create_text = new wxStaticText(cur_panel, wxID_ANY, "Create New Account", wxPoint(300, 50));

	wxFont create_font = create_text->GetFont();
	create_font.SetPointSize(20);
	create_text->SetFont(create_font);

	wxStaticText* create_name_text = new wxStaticText(cur_panel, wxID_ANY, "Enter your name : ", wxPoint(240, 150));
	wxStaticText* create_pin_text = new wxStaticText(cur_panel, wxID_ANY, "Enter your 4 digit pin : ", wxPoint(240, 210));

	wxFont create_name_font = create_name_text->GetFont();
	create_name_font.SetPointSize(14);
	create_name_text->SetFont(create_name_font);

	wxFont create_pin_font = create_pin_text->GetFont();
	create_pin_font.SetPointSize(14);
	create_pin_text->SetFont(create_pin_font);

	//Input name and pin


	wxArrayString allowedChars;
	for (char c = 'a'; c <= 'z'; ++c) allowedChars.Add(wxString(c));
	for (char c = 'A'; c <= 'Z'; ++c) allowedChars.Add(wxString(c));
	allowedChars.Add(" "); // Add the space bar

	//Create a validator specifically for digits
	wxTextValidator digitValidator(wxFILTER_DIGITS);


	create_name = new wxTextCtrl(cur_panel, wxID_ANY, "", wxPoint(400, 150), wxSize(190, -1), 0, wxTextValidator(wxFILTER_INCLUDE_CHAR_LIST));
	create_pin = new wxTextCtrl(cur_panel, wxID_ANY, "", wxPoint(440, 210), wxSize(150, -1), wxTE_PASSWORD, digitValidator);
	create_pin->SetMaxLength(4);

	//Tell the validator to only permit your list
	wxTextValidator* validator = (wxTextValidator*)create_name->GetValidator();
	validator->SetIncludes(allowedChars);

	//buttons
	create_btn1 = new wxButton(cur_panel, wxID_ANY, "1", wxPoint(20, 270), wxSize(70, 50));
	create_btn2 = new wxButton(cur_panel, wxID_ANY, "2", wxPoint(98, 270), wxSize(70, 50));
	create_btn3 = new wxButton(cur_panel, wxID_ANY, "3", wxPoint(176, 270), wxSize(70, 50));
	create_btn4 = new wxButton(cur_panel, wxID_ANY, "4", wxPoint(254, 270), wxSize(70, 50));
	create_btn5 = new wxButton(cur_panel, wxID_ANY, "5", wxPoint(332, 270), wxSize(70, 50));
	create_btn6 = new wxButton(cur_panel, wxID_ANY, "6", wxPoint(410, 270), wxSize(70, 50));
	create_btn7 = new wxButton(cur_panel, wxID_ANY, "7", wxPoint(488, 270), wxSize(70, 50));
	create_btn8 = new wxButton(cur_panel, wxID_ANY, "8", wxPoint(566, 270), wxSize(70, 50));
	create_btn9 = new wxButton(cur_panel, wxID_ANY, "9", wxPoint(644, 270), wxSize(70, 50));
	create_btn0 = new wxButton(cur_panel, wxID_ANY, "0", wxPoint(722, 270), wxSize(70, 50));

	create_btn_a = new wxButton(cur_panel, wxID_ANY, "a", wxPoint(20, 328), wxSize(70, 50));
	create_btn_b = new wxButton(cur_panel, wxID_ANY, "b", wxPoint(98, 328), wxSize(70, 50));
	create_btn_c = new wxButton(cur_panel, wxID_ANY, "c", wxPoint(176, 328), wxSize(70, 50));
	create_btn_d = new wxButton(cur_panel, wxID_ANY, "d", wxPoint(254, 328), wxSize(70, 50));
	create_btn_e = new wxButton(cur_panel, wxID_ANY, "e", wxPoint(332, 328), wxSize(70, 50));
	create_btn_f = new wxButton(cur_panel, wxID_ANY, "f", wxPoint(410, 328), wxSize(70, 50));
	create_btn_g = new wxButton(cur_panel, wxID_ANY, "g", wxPoint(488, 328), wxSize(70, 50));
	create_btn_h = new wxButton(cur_panel, wxID_ANY, "h", wxPoint(566, 328), wxSize(70, 50));
	create_btn_i = new wxButton(cur_panel, wxID_ANY, "i", wxPoint(644, 328), wxSize(70, 50));

	create_btn_j = new wxButton(cur_panel, wxID_ANY, "j", wxPoint(20, 386), wxSize(70, 50));
	create_btn_k = new wxButton(cur_panel, wxID_ANY, "k", wxPoint(98, 386), wxSize(70, 50));
	create_btn_l = new wxButton(cur_panel, wxID_ANY, "l", wxPoint(176, 386), wxSize(70, 50));
	create_btn_m = new wxButton(cur_panel, wxID_ANY, "m", wxPoint(254, 386), wxSize(70, 50));
	create_btn_n = new wxButton(cur_panel, wxID_ANY, "n", wxPoint(332, 386), wxSize(70, 50));
	create_btn_o = new wxButton(cur_panel, wxID_ANY, "o", wxPoint(410, 386), wxSize(70, 50));
	create_btn_p = new wxButton(cur_panel, wxID_ANY, "p", wxPoint(488, 386), wxSize(70, 50));
	create_btn_q = new wxButton(cur_panel, wxID_ANY, "q", wxPoint(566, 386), wxSize(70, 50));
	create_btn_r = new wxButton(cur_panel, wxID_ANY, "r", wxPoint(644, 386), wxSize(70, 50));

	create_btn_s = new wxButton(cur_panel, wxID_ANY, "s", wxPoint(20, 444), wxSize(70, 50));
	create_btn_t = new wxButton(cur_panel, wxID_ANY, "t", wxPoint(98, 444), wxSize(70, 50));
	create_btn_u = new wxButton(cur_panel, wxID_ANY, "u", wxPoint(176, 444), wxSize(70, 50));
	create_btn_v = new wxButton(cur_panel, wxID_ANY, "v", wxPoint(254, 444), wxSize(70, 50));
	create_btn_w = new wxButton(cur_panel, wxID_ANY, "w", wxPoint(332, 444), wxSize(70, 50));
	create_btn_x = new wxButton(cur_panel, wxID_ANY, "x", wxPoint(410, 444), wxSize(70, 50));
	create_btn_y = new wxButton(cur_panel, wxID_ANY, "y", wxPoint(488, 444), wxSize(70, 50));
	create_btn_z = new wxButton(cur_panel, wxID_ANY, "z", wxPoint(566, 444), wxSize(70, 50));


	create_btn_back = new wxButton(cur_panel, wxID_ANY, "GO BACK", wxPoint(644, 502), wxSize(148, 50));


	create_btn_del = new wxButton(cur_panel, wxID_ANY, "DEL", wxPoint(722, 386), wxSize(70, 50));

	// Space bar
	create_btn_space = new wxButton(cur_panel, wxID_ANY, "SPACE", wxPoint(722, 444), wxSize(70, 50));

	// Caps & Clear
	create_btn_caps = new wxButton(cur_panel, wxID_ANY, "CAPS", wxPoint(644, 444), wxSize(70, 50));
	create_btn_clear = new wxButton(cur_panel, wxID_ANY, "CLEAR", wxPoint(722, 328), wxSize(70, 50));

	create_btn_cr_acc = new wxButton(cur_panel, wxID_ANY, "CREATE ACCOUNT", wxPoint(20, 502), wxSize(616, 50));
	



	//Binding buttons
	create_btn1->Bind(wxEVT_BUTTON, &mainframe::create_bt1, this);
	create_btn2->Bind(wxEVT_BUTTON, &mainframe::create_bt2, this);
	create_btn3->Bind(wxEVT_BUTTON, &mainframe::create_bt3, this);
	create_btn4->Bind(wxEVT_BUTTON, &mainframe::create_bt4, this);
	create_btn5->Bind(wxEVT_BUTTON, &mainframe::create_bt5, this);
	create_btn6->Bind(wxEVT_BUTTON, &mainframe::create_bt6, this);
	create_btn7->Bind(wxEVT_BUTTON, &mainframe::create_bt7, this);
	create_btn8->Bind(wxEVT_BUTTON, &mainframe::create_bt8, this);
	create_btn9->Bind(wxEVT_BUTTON, &mainframe::create_bt9, this);
	create_btn0->Bind(wxEVT_BUTTON, &mainframe::create_bt0, this);
	
	create_btn_a->Bind(wxEVT_BUTTON, &mainframe::create_bt_a, this);
	create_btn_b->Bind(wxEVT_BUTTON, &mainframe::create_bt_b, this);
	create_btn_c->Bind(wxEVT_BUTTON, &mainframe::create_bt_c, this);
	create_btn_d->Bind(wxEVT_BUTTON, &mainframe::create_bt_d, this);
	create_btn_e->Bind(wxEVT_BUTTON, &mainframe::create_bt_e, this);
	create_btn_f->Bind(wxEVT_BUTTON, &mainframe::create_bt_f, this);
	create_btn_g->Bind(wxEVT_BUTTON, &mainframe::create_bt_g, this);
	create_btn_h->Bind(wxEVT_BUTTON, &mainframe::create_bt_h, this);
	create_btn_i->Bind(wxEVT_BUTTON, &mainframe::create_bt_i, this);
	create_btn_j->Bind(wxEVT_BUTTON, &mainframe::create_bt_j, this);
	create_btn_k->Bind(wxEVT_BUTTON, &mainframe::create_bt_k, this);
	create_btn_l->Bind(wxEVT_BUTTON, &mainframe::create_bt_l, this);
	create_btn_m->Bind(wxEVT_BUTTON, &mainframe::create_bt_m, this);
	create_btn_n->Bind(wxEVT_BUTTON, &mainframe::create_bt_n, this);
	create_btn_o->Bind(wxEVT_BUTTON, &mainframe::create_bt_o, this);
	create_btn_p->Bind(wxEVT_BUTTON, &mainframe::create_bt_p, this);
	create_btn_q->Bind(wxEVT_BUTTON, &mainframe::create_bt_q, this);
	create_btn_r->Bind(wxEVT_BUTTON, &mainframe::create_bt_r, this);
	create_btn_s->Bind(wxEVT_BUTTON, &mainframe::create_bt_s, this);
	create_btn_t->Bind(wxEVT_BUTTON, &mainframe::create_bt_t, this);
	create_btn_u->Bind(wxEVT_BUTTON, &mainframe::create_bt_u, this);
	create_btn_v->Bind(wxEVT_BUTTON, &mainframe::create_bt_v, this);
	create_btn_w->Bind(wxEVT_BUTTON, &mainframe::create_bt_w, this);
	create_btn_x->Bind(wxEVT_BUTTON, &mainframe::create_bt_x, this);
	create_btn_y->Bind(wxEVT_BUTTON, &mainframe::create_bt_y, this);
	create_btn_z->Bind(wxEVT_BUTTON, &mainframe::create_bt_z, this);

	create_btn_space->Bind(wxEVT_BUTTON, &mainframe::create_bt_space, this);
	create_btn_back->Bind(wxEVT_BUTTON, &mainframe::create_bt_back, this);
	create_btn_del->Bind(wxEVT_BUTTON, &mainframe::create_bt_del, this);
	create_btn_clear->Bind(wxEVT_BUTTON, &mainframe::create_bt_clear, this);
	create_btn_caps->Bind(wxEVT_BUTTON, &mainframe::create_bt_caps, this);

	//extra bindings

	create_btn_cr_acc->Bind(wxEVT_BUTTON, &mainframe::create_bt_cr_acc, this);

	create_name->Bind(wxEVT_SET_FOCUS, &mainframe::focus, this);
	create_pin->Bind(wxEVT_SET_FOCUS, &mainframe::focus, this);

	Active_Num = create_name;



	// Tell the window to refresh the layout
	this->Layout();
}



//Event functionality definitions of Create Account screen

void mainframe::create_in_han(wxString createscreen) 
{
	if (Active_Num)
	{

		iscapslock ? createscreen.MakeUpper() : createscreen.MakeLower(); //checking capslock condition
		
		bool isNameField = (Active_Num == create_name); 
		bool isPinField = (Active_Num == create_pin);    

		
		if (isNameField)
		{
			
			if (createscreen.IsNumber())
			{
				return; // Block numbers in the name field
			}
			Active_Num->AppendText(createscreen);
		}

		
		else if (isPinField)
		{
			
			if (!createscreen.IsNumber())
			{
				return; // Block alphabets in the pin field
			}

			
			if (Active_Num->GetValue().Length() < 4)
			{
				Active_Num->AppendText(createscreen);
			}
		}
	}
}


//numbers

void mainframe::create_bt0(wxCommandEvent& evt)
{
	create_in_han("0");
}

void mainframe::create_bt1(wxCommandEvent& evt)
{
	create_in_han("1");
}

void mainframe::create_bt2(wxCommandEvent& evt)
{
	create_in_han("2");
}

void mainframe::create_bt3(wxCommandEvent& evt)
{
	create_in_han("3");
}

void mainframe::create_bt4(wxCommandEvent& evt)
{
	create_in_han("4");
}

void mainframe::create_bt5(wxCommandEvent& evt)
{
	create_in_han("5");
}

void mainframe::create_bt6(wxCommandEvent& evt)
{
	create_in_han("6");
}

void mainframe::create_bt7(wxCommandEvent& evt)
{
	create_in_han("7");
}

void mainframe::create_bt8(wxCommandEvent& evt)
{
	create_in_han("8");
}

void mainframe::create_bt9(wxCommandEvent& evt)
{
	create_in_han("9");
}



//alphabets

void mainframe::create_bt_a(wxCommandEvent& evt)
{
	create_in_han("a");
}

void mainframe::create_bt_b(wxCommandEvent& evt)
{
	create_in_han("b");
}

void mainframe::create_bt_c(wxCommandEvent& evt)
{
	create_in_han("c");
}

void mainframe::create_bt_d(wxCommandEvent& evt)
{
	create_in_han("d");
}

void mainframe::create_bt_e(wxCommandEvent& evt)
{
	create_in_han("e");
}

void mainframe::create_bt_f(wxCommandEvent& evt)
{
	create_in_han("f");
}

void mainframe::create_bt_g(wxCommandEvent& evt)
{
	create_in_han("g");
}

void mainframe::create_bt_h(wxCommandEvent& evt)
{
	create_in_han("h");
}

void mainframe::create_bt_i(wxCommandEvent& evt)
{
	create_in_han("i");
}

void mainframe::create_bt_j(wxCommandEvent& evt)
{
	create_in_han("j");
}

void mainframe::create_bt_k(wxCommandEvent& evt)
{
	create_in_han("k");
}

void mainframe::create_bt_l(wxCommandEvent& evt)
{
	create_in_han("l");
}

void mainframe::create_bt_m(wxCommandEvent& evt)
{
	create_in_han("m");
}

void mainframe::create_bt_n(wxCommandEvent& evt)
{
	create_in_han("n");
}

void mainframe::create_bt_o(wxCommandEvent& evt)
{
	create_in_han("o");
}

void mainframe::create_bt_p(wxCommandEvent& evt)
{
	create_in_han("p");
}

void mainframe::create_bt_q(wxCommandEvent& evt)
{
	create_in_han("q");
}

void mainframe::create_bt_r(wxCommandEvent& evt)
{
	create_in_han("r");
}

void mainframe::create_bt_s(wxCommandEvent& evt)
{
	create_in_han("s");
}

void mainframe::create_bt_t(wxCommandEvent& evt)
{
	create_in_han("t");
}

void mainframe::create_bt_u(wxCommandEvent& evt)
{
	create_in_han("u");
}

void mainframe::create_bt_v(wxCommandEvent& evt)
{
	create_in_han("v");
}

void mainframe::create_bt_w(wxCommandEvent& evt)
{
	create_in_han("w");
}

void mainframe::create_bt_x(wxCommandEvent& evt)
{
	create_in_han("x");
}

void mainframe::create_bt_y(wxCommandEvent& evt)
{
	create_in_han("y");
}

void mainframe::create_bt_z(wxCommandEvent& evt)
{
	create_in_han("z");
}

void mainframe::create_bt_space(wxCommandEvent& evt)
{
	create_in_han(" ");
}

void mainframe::create_bt_del(wxCommandEvent& evt) //button del
{
	if (Active_Num)
	{
		wxString cur_acc = Active_Num->GetValue();
		cur_acc.RemoveLast();
		Active_Num->SetValue(cur_acc);
	}
}

void mainframe::create_bt_clear(wxCommandEvent& evt) //button cl
{
	if (Active_Num)
		Active_Num->SetValue("");
}

void mainframe::create_bt_back(wxCommandEvent& evt) //go back 
{
	ShowMainScreen();
	this->Layout();
}

// Function to generate random 6 - digit account number
long generateAccountNumber()
{
	return 100000 + rand() % 900000; // Account number between 100000–999999
}

void mainframe::create_bt_cr_acc(wxCommandEvent& evt) //create account event
{

	//Logic of checking goes here
	if (create_pin->GetValue().Length() < 4)
	{
		wxMessageBox("Enter a 4 digit pin", "Error", wxOK | wxICON_ERROR);
	}
	else if (create_name->GetValue().Length() < 1)
	{
		wxMessageBox("Enter your name", "Error", wxOK | wxICON_ERROR);
	}
	//else if()
	else
	{

		// Open file in append mode
		ofstream file("accounts.txt", ios::app);
		if (!file) {
			wxMessageBox("An error occured while saving your data.\nPlease try again.", "Error", wxOK | wxICON_ERROR);
			return;
		}

		srand(time(0)); // Seed random number generator
		long account_number_norm = generateAccountNumber();
		string pin_norm = create_pin->GetValue().ToStdString();
		string name_norm = create_name->GetValue().ToStdString();
		// Store account number and PIN in file
		file << account_number_norm << ", " << pin_norm << ", " << name_norm << ", 0.00"  << endl;
		file.close();

		// Store account number and PIN in file
		file.close();

		LogActivity(to_string(account_number_norm), "Account Created");

		wxString msg= wxString::Format("Your account has been created successfully.\nRemember Your Pin : %ld", account_number_norm);

		
		wxMessageBox(msg,"Success", wxOK | wxICON_INFORMATION, this);
		ShowLoginScreen();
		this->Layout();
	}
	
}

//Capslock event definition


void mainframe::create_bt_caps(wxCommandEvent& evt)
{
	// Toggle the boolean (if true becomes false, if false becomes true)
	iscapslock = !iscapslock;

	// Change button color to indicate status
	wxButton* btn = (wxButton*)evt.GetEventObject();
	if (iscapslock) {
		btn->SetBackgroundColour(*wxGREEN); // Visual cue for ON
	}
	else {
		btn->SetBackgroundColour(wxNullColour); // Reset to default for OFF
	}

	// Refresh UI to show color change
	btn->Refresh();

	// Collect your 26 buttons into a temporary array
	wxButton* buttons[] = {
		create_btn_a, create_btn_b, create_btn_c, create_btn_d, create_btn_e,
		create_btn_f, create_btn_g, create_btn_h, create_btn_i, create_btn_j,
		create_btn_k, create_btn_l, create_btn_m, create_btn_n, create_btn_o,
		create_btn_p, create_btn_q, create_btn_r, create_btn_s, create_btn_t,
		create_btn_u, create_btn_v, create_btn_w, create_btn_x, create_btn_y,
		create_btn_z
	};

	//  Use a loop to update every button label
	for (wxButton* b : buttons) {
		if (b) { // Safety check to make sure the button has been created
			wxString label = b->GetLabel();
			if (iscapslock) {
				b->SetLabel(label.Upper());
			}
			else {
				b->SetLabel(label.Lower());
			}
		}
	}
}



// Deposit Screen function

void mainframe::ShowDepositScreen()
{
	if (cur_panel)
		cur_panel->Destroy(); //Clear Old Screen

	this->SetClientSize(wxSize(550, 600));

	cur_panel = new wxPanel(this, wxID_ANY, wxDefaultPosition, this->GetClientSize());

	this->Center();


	// Text
	wxStaticText*  deposit_text_1= new wxStaticText(cur_panel, wxID_ANY, "Enter Amount (PKR): ", wxPoint(130, 150));
	wxStaticText* deposit_text_2 = new wxStaticText(cur_panel, wxID_ANY, "Deposit", wxPoint(220, 50));

	wxFont deposit_font_2 = deposit_text_2->GetFont();
	deposit_font_2.SetPointSize(20);
	deposit_text_2->SetFont(deposit_font_2);

	wxFont deposit_font_1 = deposit_text_1->GetFont();
	deposit_font_1.SetPointSize(14);
	deposit_text_1->SetFont(deposit_font_1);

	//buttons


	//Define the allowed characters (Digits + Dot)
	wxArrayString allowedChars;
	for (int i = 0; i <= 9; ++i) {
		allowedChars.Add(wxString::Format("%d", i));
	}
	allowedChars.Add(".");

	// Create the validator with the INCLUDE style
	wxTextValidator amountValidator(wxFILTER_INCLUDE_CHAR_LIST);
	amountValidator.SetIncludes(allowedChars);


	deposit_text_in = new wxTextCtrl(cur_panel, wxID_ANY, "", wxPoint(330, 150), wxDefaultSize, 0, amountValidator);

	deposit_btn_1 = new wxButton(cur_panel, wxID_ANY, "1", wxPoint(150, 310), wxSize(70, 50));
	deposit_btn_2 = new wxButton(cur_panel, wxID_ANY, "2", wxPoint(250, 310), wxSize(70, 50));
	deposit_btn_3 = new wxButton(cur_panel, wxID_ANY, "3", wxPoint(350, 310), wxSize(70, 50));
	deposit_btn_4 = new wxButton(cur_panel, wxID_ANY, "4", wxPoint(150, 370), wxSize(70, 50));
	deposit_btn_5 = new wxButton(cur_panel, wxID_ANY, "5", wxPoint(250, 370), wxSize(70, 50));
	deposit_btn_6 = new wxButton(cur_panel, wxID_ANY, "6", wxPoint(350, 370), wxSize(70, 50));
	deposit_btn_7 = new wxButton(cur_panel, wxID_ANY, "7", wxPoint(150, 430), wxSize(70, 50));
	deposit_btn_8 = new wxButton(cur_panel, wxID_ANY, "8", wxPoint(250, 430), wxSize(70, 50));
	deposit_btn_9 = new wxButton(cur_panel, wxID_ANY, "9", wxPoint(350, 430), wxSize(70, 50));
	deposit_btn_0 = new wxButton(cur_panel, wxID_ANY, "0", wxPoint(250, 490), wxSize(70, 50));
	deposit_btn_del = new wxButton(cur_panel, wxID_ANY, "Delete", wxPoint(250, 250), wxSize(70, 50));
	deposit_btn_clear = new wxButton(cur_panel, wxID_ANY, "Clear", wxPoint(350, 490), wxSize(70, 50));
	deposit_btn_decimal = new wxButton(cur_panel, wxID_ANY, ".", wxPoint(150, 490), wxSize(70, 50));
	deposit_btn_depo = new wxButton(cur_panel, wxID_ANY, "Deposit", wxPoint(350, 250), wxSize(70, 50));
	deposit_btn_back = new wxButton(cur_panel, wxID_ANY, "Go Back", wxPoint(150, 250), wxSize(70, 50));



	//Binding buttons

	deposit_text_in->Bind(wxEVT_SET_FOCUS, &mainframe::focus, this);

	deposit_btn_depo->Bind(wxEVT_BUTTON, &mainframe::deposit_bt_depo, this);
	deposit_btn_back->Bind(wxEVT_BUTTON, &mainframe::deposit_bt_back, this);
	deposit_btn_1->Bind(wxEVT_BUTTON, &mainframe::deposit_bt_1, this);
	deposit_btn_2->Bind(wxEVT_BUTTON, &mainframe::deposit_bt_2, this);
	deposit_btn_3->Bind(wxEVT_BUTTON, &mainframe::deposit_bt_3, this);
	deposit_btn_4->Bind(wxEVT_BUTTON, &mainframe::deposit_bt_4, this);
	deposit_btn_5->Bind(wxEVT_BUTTON, &mainframe::deposit_bt_5, this);
	deposit_btn_6->Bind(wxEVT_BUTTON, &mainframe::deposit_bt_6, this);
	deposit_btn_7->Bind(wxEVT_BUTTON, &mainframe::deposit_bt_7, this);
	deposit_btn_8->Bind(wxEVT_BUTTON, &mainframe::deposit_bt_8, this);
	deposit_btn_9->Bind(wxEVT_BUTTON, &mainframe::deposit_bt_9, this);
	deposit_btn_0->Bind(wxEVT_BUTTON, &mainframe::deposit_bt_0, this);
	deposit_btn_del->Bind(wxEVT_BUTTON, &mainframe::deposit_bt_del, this);
	deposit_btn_clear->Bind(wxEVT_BUTTON, &mainframe::deposit_bt_clear, this);
	deposit_btn_decimal->Bind(wxEVT_BUTTON, &mainframe::deposit_bt_decimal, this);

	Active_Num = deposit_text_in;


	// Tell the window to refresh the layout
	this->Layout();
}



//Deposit Screen Event Definitions

void mainframe::deposit_bt_depo(wxCommandEvent& evt) //Deposit button
{
	
	wxString amountStr = deposit_text_in->GetValue();
	if (amountStr.IsEmpty()) {
		wxMessageBox("Please enter an amount to deposit", "Error", wxOK | wxICON_ERROR);
		return;
	}

	double depositAmount = stod(amountStr.ToStdString());

	// Calculate the new balance
	double currentBal = global_balance;
	double newBal = currentBal + depositAmount;

	// Update the file
	ifstream inFile("accounts.txt");
	ofstream outFile("temp.txt"); // Create a temporary file


	string line;
	while (getline(inFile, line)) {
		stringstream ss(line);
		string acc, pin, name, bal;

		getline(ss, acc, ',');
		getline(ss, pin, ',');
		getline(ss, name, ',');
		getline(ss, bal);

		auto trim = [](string& s) {
			s.erase(0, s.find_first_not_of(" \t\r\n"));
			s.erase(s.find_last_not_of(" \t\r\n") + 1);
			};

		trim(acc);
		trim(pin);
		trim(name);

		// Trim spaces from account number to compare
		

		if (acc == global_acc) {
			// Write the UPDATED line to the temp file
			outFile << acc << ", " << pin << ", " << name << ", " << fixed << setprecision(2) << newBal << endl;
		}
		else {
			// Write the ORIGINAL line for everyone else
			outFile << acc << ", " << pin << ", " << name << ", " << bal << endl;
		}
	}

	inFile.close();
	outFile.close();

	// 4. Swap the files
	remove("accounts.txt");        // Delete old file
	rename("temp.txt", "accounts.txt"); // Rename temp to accounts

	// 5. Update the class variable so the screen shows the new money
	global_balance = newBal;

	LogActivity(global_acc, "Deposit: PKR " + amountStr.ToStdString());

	wxMessageBox(wxString::Format("Successfully deposited PKR %.2f", depositAmount), "Success", wxOK | wxICON_INFORMATION);

	ShowDashboardScreen();
	this->Layout();
}

void mainframe::deposit_bt_back(wxCommandEvent& evt) //Back button
{
	ShowDashboardScreen();
	this->Layout();
}


void mainframe::deposit_in_han(wxString depo)
{
	if (Active_Num)
	{
		bool isValid = (depo.IsNumber() || depo == ".");

		if (!isValid)
		{
			return;
		}

		// Prevent multiple decimal points
		else if (depo == "." && Active_Num->GetValue().Contains("."))
		{
			return;
		}

		else
		{
			Active_Num->AppendText(depo);
		}
	}
}


void mainframe::deposit_bt_1(wxCommandEvent& evt)
{
	deposit_in_han("1");
}

void mainframe::deposit_bt_2(wxCommandEvent& evt)
{
	deposit_in_han("2");
}

void mainframe::deposit_bt_3(wxCommandEvent& evt)
{
	deposit_in_han("3");
}

void mainframe::deposit_bt_4(wxCommandEvent& evt)
{
	deposit_in_han("4");
}

void mainframe::deposit_bt_5(wxCommandEvent& evt)
{
	deposit_in_han("5");
}

void mainframe::deposit_bt_6(wxCommandEvent& evt)
{
	deposit_in_han("6");
}

void mainframe::deposit_bt_7(wxCommandEvent& evt)
{
	deposit_in_han("7");
}

void mainframe::deposit_bt_8(wxCommandEvent& evt)
{
	deposit_in_han("8");
}

void mainframe::deposit_bt_9(wxCommandEvent& evt)
{
	deposit_in_han("9");
}

void mainframe::deposit_bt_0(wxCommandEvent& evt)
{
	deposit_in_han("0");
}

void mainframe::deposit_bt_decimal(wxCommandEvent& evt)
{
	deposit_in_han(".");
}

void mainframe::deposit_bt_del(wxCommandEvent& evt) //button del
{
	if (Active_Num)
	{
		wxString cur_acc = Active_Num->GetValue();
		cur_acc.RemoveLast();
		Active_Num->SetValue(cur_acc);
	}
}

void mainframe::deposit_bt_clear(wxCommandEvent& evt) //button cl
{
	if (Active_Num)
		Active_Num->SetValue("");
}



// Withdraw Screen function

void mainframe::ShowWithdrawScreen()
{
	if (cur_panel)
		cur_panel->Destroy(); //Clear Old Screen

	this->SetClientSize(wxSize(550, 600));

	cur_panel = new wxPanel(this, wxID_ANY, wxDefaultPosition, this->GetClientSize());

	this->Center();



	// Text
	wxStaticText* withdraw_text_1 = new wxStaticText(cur_panel, wxID_ANY, "Enter Amount (PKR) : ", wxPoint(130, 150));

	wxStaticText* withdraw_text_2 = new wxStaticText(cur_panel, wxID_ANY, "Withdraw", wxPoint(220, 50));

	wxFont withdraw_font_2 = withdraw_text_2->GetFont();
	withdraw_font_2.SetPointSize(20);
	withdraw_text_2->SetFont(withdraw_font_2);

	wxFont withdraw_font_1 = withdraw_text_1->GetFont();
	withdraw_font_1.SetPointSize(14);
	withdraw_text_1->SetFont(withdraw_font_1);

	//buttons


	//Define the allowed characters (Digits + Dot)
	wxArrayString allowedChars;
	for (int i = 0; i <= 9; ++i) {
		allowedChars.Add(wxString::Format("%d", i));
	}
	allowedChars.Add(".");

	// Create the validator with the INCLUDE style
	wxTextValidator amountValidator(wxFILTER_INCLUDE_CHAR_LIST);
	amountValidator.SetIncludes(allowedChars);

	// 3. Create the TextCtrl (Pass the validator as the LAST argument)

	withdraw_text_in = new wxTextCtrl(cur_panel, wxID_ANY, "", wxPoint(330, 150), wxDefaultSize, 0, amountValidator);
	
	withdraw_btn_1 = new wxButton(cur_panel, wxID_ANY, "1", wxPoint(150, 310), wxSize(70, 50));
	withdraw_btn_2 = new wxButton(cur_panel, wxID_ANY, "2", wxPoint(250, 310), wxSize(70, 50));
	withdraw_btn_3 = new wxButton(cur_panel, wxID_ANY, "3", wxPoint(350, 310), wxSize(70, 50));
	withdraw_btn_4 = new wxButton(cur_panel, wxID_ANY, "4", wxPoint(150, 370), wxSize(70, 50));
	withdraw_btn_5 = new wxButton(cur_panel, wxID_ANY, "5", wxPoint(250, 370), wxSize(70, 50));
	withdraw_btn_6 = new wxButton(cur_panel, wxID_ANY, "6", wxPoint(350, 370), wxSize(70, 50));
	withdraw_btn_7 = new wxButton(cur_panel, wxID_ANY, "7", wxPoint(150, 430), wxSize(70, 50));
	withdraw_btn_8 = new wxButton(cur_panel, wxID_ANY, "8", wxPoint(250, 430), wxSize(70, 50));
	withdraw_btn_9 = new wxButton(cur_panel, wxID_ANY, "9", wxPoint(350, 430), wxSize(70, 50));
	withdraw_btn_0 = new wxButton(cur_panel, wxID_ANY, "0", wxPoint(250, 490), wxSize(70, 50));
	withdraw_btn_del = new wxButton(cur_panel, wxID_ANY, "Delete", wxPoint(250, 250), wxSize(70, 50));
	withdraw_btn_clear = new wxButton(cur_panel, wxID_ANY, "Clear", wxPoint(350, 490), wxSize(70, 50));
	withdraw_btn_decimal = new wxButton(cur_panel, wxID_ANY, ".", wxPoint(150, 490), wxSize(70, 50));
	withdraw_btn_with = new wxButton(cur_panel, wxID_ANY, "Withdraw", wxPoint(350, 250), wxSize(70, 50));
	withdraw_btn_back = new wxButton(cur_panel, wxID_ANY, "Go Back", wxPoint(150, 250), wxSize(70, 50));




	//Binding buttons
	
	withdraw_text_in->Bind(wxEVT_SET_FOCUS, &mainframe::focus, this);

	withdraw_btn_with->Bind(wxEVT_BUTTON, &mainframe::withdraw_bt_with, this);
	withdraw_btn_back->Bind(wxEVT_BUTTON, &mainframe::withdraw_bt_back, this);
	withdraw_btn_1->Bind(wxEVT_BUTTON, &mainframe::withdraw_bt_1, this);
	withdraw_btn_2->Bind(wxEVT_BUTTON, &mainframe::withdraw_bt_2, this);
	withdraw_btn_3->Bind(wxEVT_BUTTON, &mainframe::withdraw_bt_3, this);
	withdraw_btn_4->Bind(wxEVT_BUTTON, &mainframe::withdraw_bt_4, this);
	withdraw_btn_5->Bind(wxEVT_BUTTON, &mainframe::withdraw_bt_5, this);
	withdraw_btn_6->Bind(wxEVT_BUTTON, &mainframe::withdraw_bt_6, this);
	withdraw_btn_7->Bind(wxEVT_BUTTON, &mainframe::withdraw_bt_7, this);
	withdraw_btn_8->Bind(wxEVT_BUTTON, &mainframe::withdraw_bt_8, this);
	withdraw_btn_9->Bind(wxEVT_BUTTON, &mainframe::withdraw_bt_9, this);
	withdraw_btn_0->Bind(wxEVT_BUTTON, &mainframe::withdraw_bt_0, this);
	withdraw_btn_del->Bind(wxEVT_BUTTON, &mainframe::withdraw_bt_del, this);
	withdraw_btn_clear->Bind(wxEVT_BUTTON, &mainframe::withdraw_bt_clear, this);
	withdraw_btn_decimal->Bind(wxEVT_BUTTON, &mainframe::withdraw_bt_decimal, this);

	Active_Num = withdraw_text_in;

	// Tell the window to refresh the layout
	this->Layout();
}



//Withdraw Screen Event Definitions

void mainframe::withdraw_in_han(wxString with)
{
	if (Active_Num)
	{
		bool isValid = (with.IsNumber() || with == ".");

		if (!isValid)
		{
			return;
		}

		// Prevent multiple decimal points
		else if (with == "." && Active_Num->GetValue().Contains("."))
		{
			return;
		}

		else
		{
			Active_Num->AppendText(with);
		}
	}
}

void mainframe::withdraw_bt_with(wxCommandEvent& evt) //WIthdraw button
{


	wxString amountStr = withdraw_text_in->GetValue();
	if (amountStr.IsEmpty()) {
		wxMessageBox("Please enter an amount to deposit", "Error", wxOK | wxICON_ERROR);
		return;
	}

	double withdrawAmount = stod(amountStr.ToStdString());
	double newBal;

	// Calculate the new balance
	double currentBal = global_balance;
	if (withdrawAmount > currentBal) {
		wxMessageBox(wxString::Format("Insufficient balance!\nYour current balance is %.2f", global_balance), "Error", wxOK | wxICON_ERROR);
	}
	else
	{
		newBal = currentBal - withdrawAmount;

		// Update the file
		ifstream inFile("accounts.txt");
		ofstream outFile("temp.txt"); // Create a temporary file

		string line;
		while (getline(inFile, line)) {
			if (line.empty()) continue; // Skip empty lines

			stringstream ss(line);
			string acc, pin, name, bal;

			// 1. Read the parts
			getline(ss, acc, ',');
			getline(ss, pin, ',');
			getline(ss, name, ',');
			getline(ss, bal);

			// 2. Helper to trim leading/trailing spaces from everything
			auto trim = [](string& s) {
				s.erase(0, s.find_first_not_of(" \t\r\n"));
				s.erase(s.find_last_not_of(" \t\r\n") + 1);
				};

			trim(acc);
			trim(pin);
			trim(name);

			if (acc == global_acc) {
				// 3. Write clean data with exactly one space after each comma
				// Use fixed and setprecision to keep balance at 2 decimal places
				outFile << acc << ", " << pin << ", " << name << ", " << fixed << setprecision(2) << newBal << endl;
			}
			else {
				// 4. For other users, also trim and re-format to keep the whole file beautiful
				trim(bal);
				outFile << acc << ", " << pin << ", " << name << ", " << bal << endl;
			}
		}

		inFile.close();
		outFile.close();

		// 4. Swap the files
		remove("accounts.txt");        // Delete old file
		rename("temp.txt", "accounts.txt"); // Rename temp to accounts

		// 5. Update the class variable so the screen shows the new money
		global_balance = newBal;

		LogActivity(global_acc, "Withdrawal: PKR " + amountStr.ToStdString());

		wxMessageBox(wxString::Format("Successfully withdrawed PKR %.2f", withdrawAmount), "Success", wxOK | wxICON_INFORMATION);

		ShowDashboardScreen();
		this->Layout();
	}
	
}

void mainframe::withdraw_bt_back(wxCommandEvent& evt) //Back button
{
	ShowDashboardScreen();
	this->Layout();
}

void mainframe::withdraw_bt_1(wxCommandEvent& evt)
{
	withdraw_in_han("1");
}

void mainframe::withdraw_bt_2(wxCommandEvent& evt)
{
	withdraw_in_han("2");
}

void mainframe::withdraw_bt_3(wxCommandEvent& evt)
{
	withdraw_in_han("3");
}

void mainframe::withdraw_bt_4(wxCommandEvent& evt)
{
	withdraw_in_han("4");
}

void mainframe::withdraw_bt_5(wxCommandEvent& evt)
{
	withdraw_in_han("5");
}

void mainframe::withdraw_bt_6(wxCommandEvent& evt)
{
	withdraw_in_han("6");
}

void mainframe::withdraw_bt_7(wxCommandEvent& evt)
{
	withdraw_in_han("7");
}

void mainframe::withdraw_bt_8(wxCommandEvent& evt)
{
	withdraw_in_han("8");
}

void mainframe::withdraw_bt_9(wxCommandEvent& evt)
{
	withdraw_in_han("9");
}

void mainframe::withdraw_bt_0(wxCommandEvent& evt)
{
	withdraw_in_han("0");
}

void mainframe::withdraw_bt_decimal(wxCommandEvent& evt)
{
	withdraw_in_han(".");
}

void mainframe::withdraw_bt_del(wxCommandEvent& evt) //button del
{
	if (Active_Num)
	{
		wxString cur_acc = Active_Num->GetValue();
		cur_acc.RemoveLast();
		Active_Num->SetValue(cur_acc);
	}
}

void mainframe::withdraw_bt_clear(wxCommandEvent& evt) //button cl
{
	if (Active_Num)
		Active_Num->SetValue("");
}
