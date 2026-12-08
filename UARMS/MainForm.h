#pragma once
#include "models/Session.h"
#include "util/StringConvert.h"
#include "models/ReportGenerator.h"
#include "util/TextUtil.h"
#include "StudentsPage.h"
#include "CoursesPage.h"
#include "RegistrationPage1.h"
#include "ClassListPage.h"
#include "EnterGradesPage.h"
#include "TranscriptPage.h"
#include "GraduatingListPage.h"
#include "FeePaymentsPage.h"
#include "MyGradesPage.h"
#include "FeeBalancePage.h"
#include "ChangePasswordPage.h"
#include "FacultyPage.h"
#include "DepartmentsPage.h"
#include "AdminStaffPage.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for MainForm
	/// </summary>
	public ref class MainForm : public System::Windows::Forms::Form
	{
	public:
		MainForm(void)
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
		~MainForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::MenuStrip^ menuMain;
	protected:
	private: System::Windows::Forms::ToolStripMenuItem^ fileToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ changePasswordToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ signOutToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ exitToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ helpToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ aboutToolStripMenuItem;
	private: System::Windows::Forms::StatusStrip^ statusStrip1;
	private: System::Windows::Forms::ToolStripStatusLabel^ lblStatus;
	private: System::Windows::Forms::ToolStripStatusLabel^ lblUser;
	private: System::Windows::Forms::ToolStripStatusLabel^ lblConnection;
	private: System::Windows::Forms::SplitContainer^ splitContainer1;
	private: System::Windows::Forms::TreeView^ tvNav;
	private: System::Windows::Forms::Panel^ pnlContent;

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
			this->menuMain = (gcnew System::Windows::Forms::MenuStrip());
			this->fileToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->changePasswordToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->signOutToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->exitToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->helpToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->aboutToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->statusStrip1 = (gcnew System::Windows::Forms::StatusStrip());
			this->lblStatus = (gcnew System::Windows::Forms::ToolStripStatusLabel());
			this->lblUser = (gcnew System::Windows::Forms::ToolStripStatusLabel());
			this->lblConnection = (gcnew System::Windows::Forms::ToolStripStatusLabel());
			this->splitContainer1 = (gcnew System::Windows::Forms::SplitContainer());
			this->tvNav = (gcnew System::Windows::Forms::TreeView());
			this->pnlContent = (gcnew System::Windows::Forms::Panel());
			this->menuMain->SuspendLayout();
			this->statusStrip1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->splitContainer1))->BeginInit();
			this->splitContainer1->Panel1->SuspendLayout();
			this->splitContainer1->Panel2->SuspendLayout();
			this->splitContainer1->SuspendLayout();
			this->SuspendLayout();
			// 
			// menuMain
			// 
			this->menuMain->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
				this->fileToolStripMenuItem,
					this->helpToolStripMenuItem
			});
			this->menuMain->Location = System::Drawing::Point(0, 0);
			this->menuMain->Name = L"menuMain";
			this->menuMain->Size = System::Drawing::Size(1084, 27);
			this->menuMain->TabIndex = 0;
			this->menuMain->Text = L"menuStrip1";
			// 
			// fileToolStripMenuItem
			// 
			this->fileToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
				this->changePasswordToolStripMenuItem,
					this->signOutToolStripMenuItem, this->exitToolStripMenuItem
			});
			this->fileToolStripMenuItem->Name = L"fileToolStripMenuItem";
			this->fileToolStripMenuItem->Size = System::Drawing::Size(41, 23);
			this->fileToolStripMenuItem->Text = L"File";
			// 
			// changePasswordToolStripMenuItem
			// 
			this->changePasswordToolStripMenuItem->Name = L"changePasswordToolStripMenuItem";
			this->changePasswordToolStripMenuItem->Size = System::Drawing::Size(187, 24);
			this->changePasswordToolStripMenuItem->Text = L"Change Password";
			this->changePasswordToolStripMenuItem->Click += gcnew System::EventHandler(this, &MainForm::changePasswordToolStripMenuItem_Click);
			// 
			// signOutToolStripMenuItem
			// 
			this->signOutToolStripMenuItem->Name = L"signOutToolStripMenuItem";
			this->signOutToolStripMenuItem->Size = System::Drawing::Size(187, 24);
			this->signOutToolStripMenuItem->Text = L"Sign Out";
			this->signOutToolStripMenuItem->Click += gcnew System::EventHandler(this, &MainForm::signOutToolStripMenuItem_Click);
			// 
			// exitToolStripMenuItem
			// 
			this->exitToolStripMenuItem->Name = L"exitToolStripMenuItem";
			this->exitToolStripMenuItem->Size = System::Drawing::Size(187, 24);
			this->exitToolStripMenuItem->Text = L"Exit";
			this->exitToolStripMenuItem->Click += gcnew System::EventHandler(this, &MainForm::exitToolStripMenuItem_Click);
			// 
			// helpToolStripMenuItem
			// 
			this->helpToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->aboutToolStripMenuItem });
			this->helpToolStripMenuItem->Name = L"helpToolStripMenuItem";
			this->helpToolStripMenuItem->Size = System::Drawing::Size(49, 23);
			this->helpToolStripMenuItem->Text = L"Help";
			// 
			// aboutToolStripMenuItem
			// 
			this->aboutToolStripMenuItem->Name = L"aboutToolStripMenuItem";
			this->aboutToolStripMenuItem->Size = System::Drawing::Size(180, 24);
			this->aboutToolStripMenuItem->Text = L"About";
			this->aboutToolStripMenuItem->Click += gcnew System::EventHandler(this, &MainForm::aboutToolStripMenuItem_Click);
			// 
			// statusStrip1
			// 
			this->statusStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
				this->lblStatus, this->lblUser,
					this->lblConnection
			});
			this->statusStrip1->Location = System::Drawing::Point(0, 637);
			this->statusStrip1->Name = L"statusStrip1";
			this->statusStrip1->Size = System::Drawing::Size(1084, 24);
			this->statusStrip1->TabIndex = 1;
			this->statusStrip1->Text = L"statusStrip1";
			// 
			// lblStatus
			// 
			this->lblStatus->Name = L"lblStatus";
			this->lblStatus->Size = System::Drawing::Size(46, 19);
			this->lblStatus->Text = L"Ready";
			// 
			// lblUser
			// 
			this->lblUser->Name = L"lblUser";
			this->lblUser->Size = System::Drawing::Size(139, 19);
			this->lblUser->Text = L"toolStripStatusLabel1";
			// 
			// lblConnection
			// 
			this->lblConnection->Name = L"lblConnection";
			this->lblConnection->Size = System::Drawing::Size(139, 19);
			this->lblConnection->Text = L"toolStripStatusLabel1";
			// 
			// splitContainer1
			// 
			this->splitContainer1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->splitContainer1->FixedPanel = System::Windows::Forms::FixedPanel::Panel1;
			this->splitContainer1->Location = System::Drawing::Point(0, 27);
			this->splitContainer1->Name = L"splitContainer1";
			// 
			// splitContainer1.Panel1
			// 
			this->splitContainer1->Panel1->Controls->Add(this->tvNav);
			// 
			// splitContainer1.Panel2
			// 
			this->splitContainer1->Panel2->Controls->Add(this->pnlContent);
			this->splitContainer1->Size = System::Drawing::Size(1084, 610);
			this->splitContainer1->SplitterDistance = 200;
			this->splitContainer1->TabIndex = 2;
			// 
			// tvNav
			// 
			this->tvNav->Dock = System::Windows::Forms::DockStyle::Fill;
			this->tvNav->HideSelection = false;
			this->tvNav->Location = System::Drawing::Point(0, 0);
			this->tvNav->Name = L"tvNav";
			this->tvNav->Size = System::Drawing::Size(200, 610);
			this->tvNav->TabIndex = 0;
			this->tvNav->AfterSelect += gcnew System::Windows::Forms::TreeViewEventHandler(this, &MainForm::tvNav_AfterSelect);
			// 
			// pnlContent
			// 
			this->pnlContent->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pnlContent->Location = System::Drawing::Point(0, 0);
			this->pnlContent->Name = L"pnlContent";
			this->pnlContent->Size = System::Drawing::Size(880, 610);
			this->pnlContent->TabIndex = 0;
			// 
			// MainForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1084, 661);
			this->Controls->Add(this->splitContainer1);
			this->Controls->Add(this->statusStrip1);
			this->Controls->Add(this->menuMain);
			this->MainMenuStrip = this->menuMain;
			this->Name = L"MainForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"UARMS";
			this->Load += gcnew System::EventHandler(this, &MainForm::MainForm_Load);
			this->menuMain->ResumeLayout(false);
			this->menuMain->PerformLayout();
			this->statusStrip1->ResumeLayout(false);
			this->statusStrip1->PerformLayout();
			this->splitContainer1->Panel1->ResumeLayout(false);
			this->splitContainer1->Panel2->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->splitContainer1))->EndInit();
			this->splitContainer1->ResumeLayout(false);
			this->ResumeLayout(false);
			this->PerformLayout();

		}

	private:
		// Builds the left-hand tree. The role decides what each user can see.
		void buildMenu() {
			tvNav->Nodes->Clear();
			std::string role = Session::current().getRole();

			if (role == "ADMIN") {
				TreeNode^ records = tvNav->Nodes->Add("Records");
				records->Nodes->Add("students", "Students");
				records->Nodes->Add("faculty", "Faculty");
				records->Nodes->Add("adminstaff", "Admin Staff");
				records->Nodes->Add("departments", "Departments and Programmes");
				records->Nodes->Add("courses", "Courses");
				TreeNode^ finance = tvNav->Nodes->Add("Finance");
				finance->Nodes->Add("fees", "Fee Payments");
				TreeNode^ reports = tvNav->Nodes->Add("Reports");
				reports->Nodes->Add("transcript", "Transcripts");
				reports->Nodes->Add("graduating", "Graduating List");
			}
			else if (role == "FACULTY") {
				TreeNode^ teaching = tvNav->Nodes->Add("Teaching");
				teaching->Nodes->Add("classlist", "Class Lists");
				teaching->Nodes->Add("grades", "Enter Grades");
			}
			else if (role == "STUDENT") {
				TreeNode^ studies = tvNav->Nodes->Add("My Studies");
				studies->Nodes->Add("register", "Course Registration");
				studies->Nodes->Add("mygrades", "Grades");
				studies->Nodes->Add("mytranscript", "Transcript");
				studies->Nodes->Add("myfees", "Fee Balance");
			}

			TreeNode^ account = tvNav->Nodes->Add("Account");
			account->Nodes->Add("profile", "My Profile");
			tvNav->ExpandAll();
		}

		// Shows one screen in the right-hand panel.
		void showPage(System::String^ key, System::String^ title) {

			pnlContent->Controls->Clear();
			this->Text = "UARMS - " + title;

			if (key->Equals("profile")) {
				showProfile();
				return;
			}


			// Finished screens get plugged in here, one line each, e.g.:
			if (key->Equals("students")) { 
				addPage(gcnew StudentsPage()); 
				return; 
			}
			if (key->Equals("courses")) { addPage(gcnew CoursesPage()); return; }
			if (key->Equals("register")) { addPage(gcnew RegistrationPage1()); return; }
			if (key->Equals("classlist")) { addPage(gcnew ClassListPage()); return; }
			if (key->Equals("grades")) { addPage(gcnew EnterGradesPage()); return; }
			if (key->Equals("transcript")) { addPage(gcnew TranscriptPage()); return; }
			if (key->Equals("mytranscript")) { addPage(gcnew TranscriptPage()); return; }   // same page: it checks the role
			if (key->Equals("graduating")) { addPage(gcnew GraduatingListPage()); return; }
			if (key->Equals("fees")) { addPage(gcnew FeePaymentsPage()); return; }
			if (key->Equals("mygrades")) { addPage(gcnew MyGradesPage()); return; }
			if (key->Equals("myfees")) { addPage(gcnew FeeBalancePage()); return; }
			if (key->Equals("changepassword")) { addPage(gcnew ChangePasswordPage()); return; }
			if (key->Equals("faculty")) { addPage(gcnew FacultyPage()); return; }
			if (key->Equals("departments")) { addPage(gcnew DepartmentsPage()); return; }
			if (key->Equals("adminstaff")) { addPage(gcnew AdminStaffPage()); return; }

			Label^ soon = gcnew Label();
			soon->Text = title + ": coming soon";
			soon->AutoSize = true;
			soon->Location = System::Drawing::Point(16, 16);
			pnlContent->Controls->Add(soon);
		}

		// Toolbar under the menu bar. Same for every role: the shortcuts each role uses most.
		void buildToolbar() {
			ToolStrip^ tools = gcnew ToolStrip();
			tools->GripStyle = ToolStripGripStyle::Hidden;
			std::string role = Session::current().getRole();
			if (role == "ADMIN") {
				addTool(tools, "students", "Students");
				addTool(tools, "courses", "Courses");
				addTool(tools, "fees", "Fee Payments");
				addTool(tools, "transcript", "Transcripts");
			}
			else if (role == "FACULTY") {
				addTool(tools, "classlist", "Class Lists");
				addTool(tools, "grades", "Enter Grades");
			}
			else {
				addTool(tools, "register", "Register Courses");
				addTool(tools, "mytranscript", "Transcript");
			}
			tools->Items->Add(gcnew ToolStripSeparator());
			addTool(tools, "profile", "My Profile");
			addTool(tools, "changepassword", "Change Password");
			tools->Items->Add(gcnew ToolStripSeparator());
			ToolStripButton^ signOut = gcnew ToolStripButton("Sign Out");
			signOut->Click += gcnew System::EventHandler(this, &MainForm::signOutToolStripMenuItem_Click);
			tools->Items->Add(signOut);

			this->Controls->Add(tools);
			// Docking order: menu on top, then this toolbar, then the rest
			this->Controls->SetChildIndex(tools, this->Controls->GetChildIndex(menuMain));
		}

		void addTool(ToolStrip^ tools, System::String^ key, System::String^ text) {
			ToolStripButton^ button = gcnew ToolStripButton(text);
			button->Tag = key;
			button->Click += gcnew System::EventHandler(this, &MainForm::toolClicked);
			tools->Items->Add(button);
		}

		void toolClicked(System::Object^ sender, System::EventArgs^ e) {
			ToolStripButton^ button = safe_cast<ToolStripButton^>(sender);
			try { showPage(safe_cast<System::String^>(button->Tag), button->Text); }
			catch (const std::exception& ex) {
				MessageBox::Show(toManaged(ex.what()), "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		void addPage(Control^ page) {
			page->Dock = DockStyle::Fill;
			pnlContent->Controls->Add(page);
		}

		// Same code for every role: displayProfile() runs Student's, Faculty's
		// or AdminStaff's version depending on who signed in (polymorphism).
		void showProfile() {
			std::unique_ptr<Person> person = Session::loadPerson();
			TextBox^ box = gcnew TextBox();
			box->Multiline = true;
			box->ReadOnly = true;
			box->Font = gcnew System::Drawing::Font("Segoe UI", 11);
			box->Text = toManaged(person->displayProfile())->Replace("\n", "\r\n");
			addPage(box);
		}
#pragma endregion
	private: System::Void MainForm_Load(System::Object^ sender, System::EventArgs^ e) {
		try {
			std::unique_ptr<Person> person = Session::loadPerson();
			lblUser->Text = toManaged("Signed in as " + person->getFullName() + " (" + person->getRole() + ")");
			lblConnection->Text = "Connected to localhost/uarms";
			buildMenu();
			buildToolbar();
		}
		catch (const std::exception& ex) {
			MessageBox::Show(toManaged(ex.what()), "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}
private: System::Void tvNav_AfterSelect(System::Object^ sender, System::Windows::Forms::TreeViewEventArgs^ e) {
	if (!System::String::IsNullOrEmpty(e->Node->Name)) {
		try { showPage(e->Node->Name, e->Node->Text); }
		catch (const std::exception& ex) {
			MessageBox::Show(toManaged(ex.what()), "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}
}
private: System::Void signOutToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	// Sign out of the current user back to the login form
	Session::signOut(); 
	this->Close();
}
private: System::Void exitToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	this->Close();
}
private: System::Void changePasswordToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	showPage("changepassword", "Change Password");
}
private: System::Void aboutToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	MessageBox::Show("University Academic Record Management System\nCS313 Final Project", "About UARMS");
}
};


}
