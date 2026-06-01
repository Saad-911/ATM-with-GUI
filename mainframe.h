#include<wx/wx.h>
#include<string>
using namespace std;
#pragma once

class mainframe : public wxFrame
{
public:
	mainframe(const wxString &title);

private:
	void ShowLoginScreen(); //Function for Login Screen

	void ShowDashboardScreen(); //Function for Dashboard Screen

	void ShowMainScreen(); //Function for main screen

	void ShowCreateAccount(); //Function for create account screen

	void ShowDepositScreen(); //Function for Deposit Screen

	void ShowWithdrawScreen(); //Function of WIthdraw screen

	void login_in_han(wxString digit); //Function to handle length issues on login screen

	void deposit_in_han(wxString depo); //FUnction tpo handle deposit issues

	void withdraw_in_han(wxString with); // Function to handle withdraw issues

	void create_in_han(wxString createscreen); //Function to handle lenght issues on create screen

	void LogActivity(string acc, string action);

	void focus(wxFocusEvent& evt); //Event to manage field focus
	wxTextCtrl* Active_Num;



	string global_acc, global_pin, global_name;
	double global_balance;



	//Main Screen buttons Declarations

	wxButton* btn_main_login;
	wxButton* btn_main_create_acc;
	wxButton* btn_main_exit;



	//Mainscreen Event declaration

	void main_login(wxCommandEvent& evt);
	void main_create_acc(wxCommandEvent& evt);
	void main_exit(wxCommandEvent& evt);



	//Buttons Events on Login Screen

	void bt1(wxCommandEvent& evt);
	void bt2(wxCommandEvent& evt);
	void bt3(wxCommandEvent& evt);
	void bt4(wxCommandEvent& evt);
	void bt5(wxCommandEvent& evt);
	void bt6(wxCommandEvent& evt);
	void bt7(wxCommandEvent& evt);
	void bt8(wxCommandEvent& evt);
	void bt9(wxCommandEvent& evt);
	void bt0(wxCommandEvent& evt);
	void bt_del(wxCommandEvent& evt);
	void bt_cl(wxCommandEvent& evt);
	void bt_login(wxCommandEvent& evt);
	void bt_back(wxCommandEvent& evt);
	//void bt_create_acc(wxCommandEvent& evt);



	//Input on Login Screen

	wxTextCtrl* Acc_Num;
	wxTextCtrl* Pass_Num;



	//Buttons Declaration on Login Page

	bool authenticateUser(string inputAccount, string inputPIN);

	wxButton* btn1;
	wxButton* btn2;
	wxButton* btn3;
	wxButton* btn4;
	wxButton* btn5;
	wxButton* btn6;
	wxButton* btn7;
	wxButton* btn8;
	wxButton* btn9;
	wxButton* btn0;
	wxButton* btn_del;
	wxButton* btn_cl;
	wxButton* btn_login;
	wxButton* btn_back;
	//wxButton* btn_create_acc;



	//Button Declaration on DasHboard

	wxButton* btn_dash_out;
	wxButton* btn_dash_deposit;
	wxButton* btn_dash_withdraw;
	


	//Events On Dashboard
	void dash_out(wxCommandEvent& evt);
	void dash_deposit(wxCommandEvent& evt);
	void dash_withdraw(wxCommandEvent& evt);





	//Create account screen Miscellaneous
	bool iscapslock = false;

	//Create account screen input fields
	wxTextCtrl* create_name;
	wxTextCtrl* create_pin;


	//Create account screen events

	//numbers
	void create_bt0(wxCommandEvent& evt);
	void create_bt1(wxCommandEvent& evt);
	void create_bt2(wxCommandEvent& evt);
	void create_bt3(wxCommandEvent& evt);
	void create_bt4(wxCommandEvent& evt);
	void create_bt5(wxCommandEvent& evt);
	void create_bt6(wxCommandEvent& evt);
	void create_bt7(wxCommandEvent& evt);
	void create_bt8(wxCommandEvent& evt);
	void create_bt9(wxCommandEvent& evt);

	//alphabets
	void create_bt_a(wxCommandEvent& evt);
	void create_bt_b(wxCommandEvent& evt);
	void create_bt_c(wxCommandEvent& evt);
	void create_bt_d(wxCommandEvent& evt);
	void create_bt_e(wxCommandEvent& evt);
	void create_bt_f(wxCommandEvent& evt);
	void create_bt_g(wxCommandEvent& evt);
	void create_bt_h(wxCommandEvent& evt);
	void create_bt_i(wxCommandEvent& evt);
	void create_bt_j(wxCommandEvent& evt);
	void create_bt_k(wxCommandEvent& evt);
	void create_bt_l(wxCommandEvent& evt);
	void create_bt_m(wxCommandEvent& evt);
	void create_bt_n(wxCommandEvent& evt);
	void create_bt_o(wxCommandEvent& evt);
	void create_bt_p(wxCommandEvent& evt);
	void create_bt_q(wxCommandEvent& evt);
	void create_bt_r(wxCommandEvent& evt);
	void create_bt_s(wxCommandEvent& evt);
	void create_bt_t(wxCommandEvent& evt);
	void create_bt_u(wxCommandEvent& evt);
	void create_bt_v(wxCommandEvent& evt);
	void create_bt_w(wxCommandEvent& evt);
	void create_bt_x(wxCommandEvent& evt);
	void create_bt_y(wxCommandEvent& evt);
	void create_bt_z(wxCommandEvent& evt);
	void create_bt_space(wxCommandEvent& evt);
	
	void create_bt_back(wxCommandEvent& evt);
	void create_bt_clear(wxCommandEvent& evt);
	void create_bt_del(wxCommandEvent& evt);

	void create_bt_caps(wxCommandEvent& evt);

	void create_bt_cr_acc(wxCommandEvent& evt);


	//Create account screen buttons
	
	//numbers
	wxButton* create_btn0;
	wxButton* create_btn1;
	wxButton* create_btn2;
	wxButton* create_btn3;
	wxButton* create_btn4;
	wxButton* create_btn5;
	wxButton* create_btn6;
	wxButton* create_btn7;
	wxButton* create_btn8;
	wxButton* create_btn9;

	//alphabets
	wxButton* create_btn_a;
	wxButton* create_btn_b;
	wxButton* create_btn_c;
	wxButton* create_btn_d;
	wxButton* create_btn_e;
	wxButton* create_btn_f;
	wxButton* create_btn_g;
	wxButton* create_btn_h;
	wxButton* create_btn_i;
	wxButton* create_btn_j;
	wxButton* create_btn_k;
	wxButton* create_btn_l;
	wxButton* create_btn_m;
	wxButton* create_btn_n;
	wxButton* create_btn_o;
	wxButton* create_btn_p;
	wxButton* create_btn_q;
	wxButton* create_btn_r;
	wxButton* create_btn_s;
	wxButton* create_btn_t;
	wxButton* create_btn_u;
	wxButton* create_btn_v;
	wxButton* create_btn_w;
	wxButton* create_btn_x;
	wxButton* create_btn_y;
	wxButton* create_btn_z;
	wxButton* create_btn_space;
	wxButton* create_btn_cr_acc;
	wxButton* create_btn_back;
	wxButton* create_btn_clear;
	wxButton* create_btn_del;
	wxButton* create_btn_caps;

	/*long account_number_norm;
	int pin_norm;*/


	//Deposit Screen Buttons and extra
	wxTextCtrl* deposit_text_in;
	wxButton* deposit_btn_depo;
	wxButton* deposit_btn_back;
	wxButton* deposit_btn_1;
	wxButton* deposit_btn_2;
	wxButton* deposit_btn_3;
	wxButton* deposit_btn_4;
	wxButton* deposit_btn_5;
	wxButton* deposit_btn_6;
	wxButton* deposit_btn_7;
	wxButton* deposit_btn_8;
	wxButton* deposit_btn_9;
	wxButton* deposit_btn_0;
	wxButton* deposit_btn_decimal;
	wxButton* deposit_btn_clear;
	wxButton* deposit_btn_del;

	//Deposit Screen EVents
	void deposit_bt_depo(wxCommandEvent& evt);
	void deposit_bt_back(wxCommandEvent& evt);
	void deposit_bt_1(wxCommandEvent& evt);
	void deposit_bt_2(wxCommandEvent& evt);
	void deposit_bt_3(wxCommandEvent& evt);
	void deposit_bt_4(wxCommandEvent& evt);
	void deposit_bt_5(wxCommandEvent& evt);
	void deposit_bt_6(wxCommandEvent& evt);
	void deposit_bt_7(wxCommandEvent& evt);
	void deposit_bt_8(wxCommandEvent& evt);
	void deposit_bt_9(wxCommandEvent& evt);
	void deposit_bt_0(wxCommandEvent& evt);
	void deposit_bt_decimal(wxCommandEvent& evt);
	void deposit_bt_del(wxCommandEvent& evt);
	void deposit_bt_clear(wxCommandEvent& evt);



	//Withdraw screen Buttons and extra
	wxTextCtrl* withdraw_text_in;
	wxButton* withdraw_btn_with;
	wxButton* withdraw_btn_back;
	wxButton* withdraw_btn_1;
	wxButton* withdraw_btn_2;
	wxButton* withdraw_btn_3;
	wxButton* withdraw_btn_4;
	wxButton* withdraw_btn_5;
	wxButton* withdraw_btn_6;
	wxButton* withdraw_btn_7;
	wxButton* withdraw_btn_8;
	wxButton* withdraw_btn_9;
	wxButton* withdraw_btn_0;
	wxButton* withdraw_btn_clear;
	wxButton* withdraw_btn_del;
	wxButton* withdraw_btn_decimal;


	//Withdraw Events
	void withdraw_bt_with(wxCommandEvent& evt);
	void withdraw_bt_back(wxCommandEvent& evt);
	void withdraw_bt_1(wxCommandEvent& evt);
	void withdraw_bt_2(wxCommandEvent& evt);
	void withdraw_bt_3(wxCommandEvent& evt);
	void withdraw_bt_4(wxCommandEvent& evt);
	void withdraw_bt_5(wxCommandEvent& evt);
	void withdraw_bt_6(wxCommandEvent& evt);
	void withdraw_bt_7(wxCommandEvent& evt);
	void withdraw_bt_8(wxCommandEvent& evt);
	void withdraw_bt_9(wxCommandEvent& evt);
	void withdraw_bt_0(wxCommandEvent& evt);
	void withdraw_bt_del(wxCommandEvent& evt);
	void withdraw_bt_clear(wxCommandEvent& evt);
	void withdraw_bt_decimal(wxCommandEvent& evt);



	//Important

	wxPanel* cur_panel; // Pointer to the current active panel

};

