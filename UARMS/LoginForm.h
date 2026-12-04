#pragma once

#include "models/UserAccount.h"
#include "models/Session.h"
#include "util/StringConvert.h"
#include "MainForm.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for LoginForm
	/// </summary>
	public ref class LoginForm : public System::Windows::Forms::Form
	{
	public:
		LoginForm(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~LoginForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	protected:
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::TextBox^ txtUsername;
	private: System::Windows::Forms::TextBox^ txtPassword;


	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::CheckBox^ checkBox1;
	private: System::Windows::Forms::Button^ btnSignIn;
	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::Label^ lblError;

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->txtUsername = (gcnew System::Windows::Forms::TextBox());
			this->txtPassword = (gcnew System::Windows::Forms::TextBox());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->checkBox1 = (gcnew System::Windows::Forms::CheckBox());
			this->btnSignIn = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->lblError = (gcnew System::Windows::Forms::Label());
			this->panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
			this->label1->Location = System::Drawing::Point(31, 199);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(84, 21);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Username:";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
			this->label2->Location = System::Drawing::Point(31, 256);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(79, 21);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Password:";
			// 
			// txtUsername
			// 
			this->txtUsername->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
			this->txtUsername->Location = System::Drawing::Point(139, 199);
			this->txtUsername->Name = L"txtUsername";
			this->txtUsername->Size = System::Drawing::Size(318, 29);
			this->txtUsername->TabIndex = 2;
			// 
			// txtPassword
			// 
			this->txtPassword->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
			this->txtPassword->Location = System::Drawing::Point(139, 256);
			this->txtPassword->Name = L"txtPassword";
			this->txtPassword->Size = System::Drawing::Size(318, 29);
			this->txtPassword->TabIndex = 3;
			this->txtPassword->TextChanged += gcnew System::EventHandler(this, &LoginForm::txtPassword_TextChanged);
			// 
			// panel1
			// 
			this->panel1->BackColor = System::Drawing::Color::White;
			this->panel1->Controls->Add(this->label4);
			this->panel1->Controls->Add(this->label3);
			this->panel1->Location = System::Drawing::Point(1, 2);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(523, 158);
			this->panel1->TabIndex = 4;
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Font = (gcnew System::Drawing::Font(L"Segoe UI", 14));
			this->label4->Location = System::Drawing::Point(88, 105);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(154, 25);
			this->label4->TabIndex = 1;
			this->label4->Text = L"Ashesi University";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold));
			this->label3->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
			this->label3->Location = System::Drawing::Point(86, 30);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(341, 64);
			this->label3->TabIndex = 0;
			this->label3->Text = L"University Academic Record \r\nManagement System";
			this->label3->Click += gcnew System::EventHandler(this, &LoginForm::label3_Click);
			// 
			// checkBox1
			// 
			this->checkBox1->AutoSize = true;
			this->checkBox1->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
			this->checkBox1->Location = System::Drawing::Point(139, 307);
			this->checkBox1->Name = L"checkBox1";
			this->checkBox1->Size = System::Drawing::Size(139, 25);
			this->checkBox1->TabIndex = 5;
			this->checkBox1->Text = L"Show password";
			this->checkBox1->UseVisualStyleBackColor = true;
			// 
			// btnSignIn
			// 
			this->btnSignIn->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
			this->btnSignIn->Location = System::Drawing::Point(228, 364);
			this->btnSignIn->Name = L"btnSignIn";
			this->btnSignIn->Size = System::Drawing::Size(110, 45);
			this->btnSignIn->TabIndex = 6;
			this->btnSignIn->Text = L"Sign In";
			this->btnSignIn->UseVisualStyleBackColor = true;
			this->btnSignIn->Click += gcnew System::EventHandler(this, &LoginForm::btnSignIn_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
			this->btnCancel->Location = System::Drawing::Point(358, 363);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(99, 47);
			this->btnCancel->TabIndex = 7;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &LoginForm::btnCancel_Click);
			// 
			// lblError
			// 
			this->lblError->AutoSize = true;
			this->lblError->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8));
			this->lblError->ForeColor = System::Drawing::Color::Red;
			this->lblError->Location = System::Drawing::Point(297, 475);
			this->lblError->Name = L"lblError";
			this->lblError->Size = System::Drawing::Size(0, 13);
			this->lblError->TabIndex = 8;
			// 
			// LoginForm
			// 
			this->AcceptButton = this->btnSignIn;
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->btnCancel;
			this->ClientSize = System::Drawing::Size(524, 453);
			this->Controls->Add(this->lblError);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnSignIn);
			this->Controls->Add(this->checkBox1);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->txtPassword);
			this->Controls->Add(this->txtUsername);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->Name = L"LoginForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Sign In - UARMS";
			this->panel1->ResumeLayout(false);
			this->panel1->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void label3_Click(System::Object^ sender, System::EventArgs^ e) {
	}
private: System::Void btnSignIn_Click(System::Object^ sender, System::EventArgs^ e) {
	lblError->Text = "";
	try {
		UserAccount account;
		if (!account.login(toStd(txtUsername->Text), toStd(txtPassword->Text))) {
			lblError->Text = "Username or password is incorrect.";
			txtPassword->Clear();
			return;
		}
		Session::current() = account;
		// For now just confirm it worked. Next step: open the main window for this role.
		this->Hide();
		MainForm^ main = gcnew MainForm();
		main->ShowDialog();                 // waits here until the main window closes
		if (Session::isSignedIn()) {
			this->Close();                  // they chose Exit: quit the app
		}
		else {
			txtPassword->Clear();           // they chose Sign Out: back to sign-in
			this->Show();
		}
	}
	catch (const std::exception& ex) {
		MessageBox::Show(toManaged(ex.what()), "Database error",
			MessageBoxButtons::OK, MessageBoxIcon::Error);
	}
}
private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
	this->Close();
}
private: System::Void txtPassword_TextChanged(System::Object^ sender, System::EventArgs^ e) {
}
};
}
