#pragma once

#include "models/Student.h"
#include "models/Programme.h"
#include "models/Fee.h"
#include "models/AdminStaff.h"
#include "models/Session.h"
#include "util/StringConvert.h"
#include "util/TextUtil.h"
#include "StudentDialog.h"
#include <map>

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;


namespace UARMS {

	/// <summary>
	/// Summary for StudentsPage
	/// </summary>
	public ref class StudentsPage : public System::Windows::Forms::UserControl
	{
	public:
		StudentsPage(void)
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
		~StudentsPage()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::ToolStrip^ tsStudents;
	private: System::Windows::Forms::ToolStripButton^ btnNew;

	private: System::Windows::Forms::ToolStripButton^ btnEdit;
	private: System::Windows::Forms::ToolStripButton^ btnDelete;
	private: System::Windows::Forms::ToolStripButton^ btnRefresh;
	private: System::Windows::Forms::ToolStripSeparator^ toolStripSeparator1;
	private: System::Windows::Forms::ToolStripSeparator^ toolStripSeparator2;
	private: System::Windows::Forms::ToolStripSeparator^ toolStripSeparator3;
	private: System::Windows::Forms::ToolStripSeparator^ toolStripSeparator4;
	private: System::Windows::Forms::ToolStripLabel^ lblSearch;
	private: System::Windows::Forms::ToolStripTextBox^ txtSearch;
	private: System::Windows::Forms::ToolStripSeparator^ toolStripSeparator5;
	private: System::Windows::Forms::GroupBox^ grpDetails;
	private: System::Windows::Forms::TextBox^ txtDetails;

	private: System::Windows::Forms::DataGridView^ gridStudents;


	protected:

	protected:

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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(StudentsPage::typeid));
			this->tsStudents = (gcnew System::Windows::Forms::ToolStrip());
			this->btnNew = (gcnew System::Windows::Forms::ToolStripButton());
			this->toolStripSeparator1 = (gcnew System::Windows::Forms::ToolStripSeparator());
			this->btnEdit = (gcnew System::Windows::Forms::ToolStripButton());
			this->toolStripSeparator2 = (gcnew System::Windows::Forms::ToolStripSeparator());
			this->btnDelete = (gcnew System::Windows::Forms::ToolStripButton());
			this->toolStripSeparator3 = (gcnew System::Windows::Forms::ToolStripSeparator());
			this->btnRefresh = (gcnew System::Windows::Forms::ToolStripButton());
			this->toolStripSeparator4 = (gcnew System::Windows::Forms::ToolStripSeparator());
			this->lblSearch = (gcnew System::Windows::Forms::ToolStripLabel());
			this->txtSearch = (gcnew System::Windows::Forms::ToolStripTextBox());
			this->toolStripSeparator5 = (gcnew System::Windows::Forms::ToolStripSeparator());
			this->grpDetails = (gcnew System::Windows::Forms::GroupBox());
			this->txtDetails = (gcnew System::Windows::Forms::TextBox());
			this->gridStudents = (gcnew System::Windows::Forms::DataGridView());
			this->tsStudents->SuspendLayout();
			this->grpDetails->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridStudents))->BeginInit();
			this->SuspendLayout();
			// 
			// tsStudents
			// 
			this->tsStudents->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(11) {
				this->btnNew, this->toolStripSeparator1,
					this->btnEdit, this->toolStripSeparator2, this->btnDelete, this->toolStripSeparator3, this->btnRefresh, this->toolStripSeparator4,
					this->lblSearch, this->txtSearch, this->toolStripSeparator5
			});
			this->tsStudents->Location = System::Drawing::Point(0, 0);
			this->tsStudents->Name = L"tsStudents";
			this->tsStudents->Size = System::Drawing::Size(550, 26);
			this->tsStudents->TabIndex = 0;
			this->tsStudents->Text = L"toolStrip1";
			this->tsStudents->ItemClicked += gcnew System::Windows::Forms::ToolStripItemClickedEventHandler(this, &StudentsPage::tsStudents_ItemClicked);
			// 
			// btnNew
			// 
			this->btnNew->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->btnNew->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnNew.Image")));
			this->btnNew->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->btnNew->Name = L"btnNew";
			this->btnNew->Size = System::Drawing::Size(92, 23);
			this->btnNew->Text = L"New Student";
			this->btnNew->Click += gcnew System::EventHandler(this, &StudentsPage::btnNew_Click);
			// 
			// toolStripSeparator1
			// 
			this->toolStripSeparator1->Name = L"toolStripSeparator1";
			this->toolStripSeparator1->Size = System::Drawing::Size(6, 26);
			// 
			// btnEdit
			// 
			this->btnEdit->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->btnEdit->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnEdit.Image")));
			this->btnEdit->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->btnEdit->Name = L"btnEdit";
			this->btnEdit->Size = System::Drawing::Size(36, 23);
			this->btnEdit->Text = L"Edit";
			this->btnEdit->Click += gcnew System::EventHandler(this, &StudentsPage::btnEdit_Click);
			// 
			// toolStripSeparator2
			// 
			this->toolStripSeparator2->Name = L"toolStripSeparator2";
			this->toolStripSeparator2->Size = System::Drawing::Size(6, 26);
			// 
			// btnDelete
			// 
			this->btnDelete->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->btnDelete->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnDelete.Image")));
			this->btnDelete->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(52, 23);
			this->btnDelete->Text = L"Delete";
			this->btnDelete->Click += gcnew System::EventHandler(this, &StudentsPage::btnDelete_Click);
			// 
			// toolStripSeparator3
			// 
			this->toolStripSeparator3->Name = L"toolStripSeparator3";
			this->toolStripSeparator3->Size = System::Drawing::Size(6, 26);
			// 
			// btnRefresh
			// 
			this->btnRefresh->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->btnRefresh->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnRefresh.Image")));
			this->btnRefresh->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->btnRefresh->Name = L"btnRefresh";
			this->btnRefresh->Size = System::Drawing::Size(58, 23);
			this->btnRefresh->Text = L"Refresh";
			this->btnRefresh->TextChanged += gcnew System::EventHandler(this, &StudentsPage::btnRefresh_TextChanged);
			// 
			// toolStripSeparator4
			// 
			this->toolStripSeparator4->Name = L"toolStripSeparator4";
			this->toolStripSeparator4->Size = System::Drawing::Size(6, 26);
			// 
			// lblSearch
			// 
			this->lblSearch->Name = L"lblSearch";
			this->lblSearch->Size = System::Drawing::Size(49, 23);
			this->lblSearch->Text = L"Search";
			// 
			// txtSearch
			// 
			this->txtSearch->Name = L"txtSearch";
			this->txtSearch->Size = System::Drawing::Size(100, 26);
			this->txtSearch->TextChanged += gcnew System::EventHandler(this, &StudentsPage::txtSearch_TextChanged);
			// 
			// toolStripSeparator5
			// 
			this->toolStripSeparator5->Name = L"toolStripSeparator5";
			this->toolStripSeparator5->Size = System::Drawing::Size(6, 26);
			// 
			// grpDetails
			// 
			this->grpDetails->Controls->Add(this->txtDetails);
			this->grpDetails->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->grpDetails->Location = System::Drawing::Point(0, 156);
			this->grpDetails->Name = L"grpDetails";
			this->grpDetails->Size = System::Drawing::Size(550, 176);
			this->grpDetails->TabIndex = 1;
			this->grpDetails->TabStop = false;
			this->grpDetails->Text = L"Student Details";
			this->grpDetails->Enter += gcnew System::EventHandler(this, &StudentsPage::grpDetails_Enter);
			// 
			// txtDetails
			// 
			this->txtDetails->Dock = System::Windows::Forms::DockStyle::Fill;
			this->txtDetails->Location = System::Drawing::Point(3, 16);
			this->txtDetails->Multiline = true;
			this->txtDetails->Name = L"txtDetails";
			this->txtDetails->ReadOnly = true;
			this->txtDetails->Size = System::Drawing::Size(544, 157);
			this->txtDetails->TabIndex = 0;
			// 
			// gridStudents
			// 
			this->gridStudents->AllowUserToAddRows = false;
			this->gridStudents->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->gridStudents->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->gridStudents->Dock = System::Windows::Forms::DockStyle::Fill;
			this->gridStudents->Location = System::Drawing::Point(0, 26);
			this->gridStudents->MultiSelect = false;
			this->gridStudents->Name = L"gridStudents";
			this->gridStudents->ReadOnly = true;
			this->gridStudents->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->gridStudents->Size = System::Drawing::Size(550, 130);
			this->gridStudents->TabIndex = 2;
			this->gridStudents->CellDoubleClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &StudentsPage::gridStudents_CellDoubleClick);
			this->gridStudents->SelectionChanged += gcnew System::EventHandler(this, &StudentsPage::gridStudents_SelectionChanged);
			// 
			// StudentsPage
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->gridStudents);
			this->Controls->Add(this->grpDetails);
			this->Controls->Add(this->tsStudents);
			this->Name = L"StudentsPage";
			this->Size = System::Drawing::Size(550, 332);
			this->Load += gcnew System::EventHandler(this, &StudentsPage::StudentsPage_Load);
			this->tsStudents->ResumeLayout(false);
			this->tsStudents->PerformLayout();
			this->grpDetails->ResumeLayout(false);
			this->grpDetails->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridStudents))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}

	private:
		void loadStudents() {
			try {
				gridStudents->Rows->Clear();
				System::String^ search = txtSearch->Text->Trim()->ToLower();

				std::map<int, std::string> programmeNames;
				for (const Programme& p : Programme::findAll()) programmeNames[p.getProgrammeId()] = p.getName();

				for (const Student& s : Student::findAll()) {
					System::String^ id = toManaged(s.getStudentId());
					System::String^ name = toManaged(s.getFullName());
					if (search->Length > 0 && !id->ToLower()->Contains(search) && !name->ToLower()->Contains(search))
						continue;
					double balance = Fee::totalBalanceForStudent(s.getStudentId());
					gridStudents->Rows->Add(id, toManaged(s.getFirstName()), toManaged(s.getLastName()),
						toManaged(programmeNames[s.getProgrammeId()]), toManaged(std::to_string(s.getYearGroup())),
						toManaged(s.getStatus()), toManaged(formatNumber(balance, 2)));
				}
			}
			catch (const std::exception& ex) {
				MessageBox::Show(toManaged(ex.what()), "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		System::String^ selectedId() {
			if (gridStudents->SelectedRows->Count == 0) return "";
			return gridStudents->SelectedRows[0]->Cells[0]->Value->ToString();
		}

		void openDialog(System::String^ studentId) {
			StudentDialog^ dialog = gcnew StudentDialog();
			dialog->editStudentId = studentId;
			if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) loadStudents();
		}

#pragma endregion
	private: System::Void grpDetails_Enter(System::Object^ sender, System::EventArgs^ e) {
	}
private: System::Void gridStudents_SelectionChanged(System::Object^ sender, System::EventArgs^ e) {
	Student s;
	if (selectedId()->Length > 0 && Student::findById(toStd(selectedId()), s))
		txtDetails->Text = toManaged(s.displayProfile())->Replace("\n", "\r\n");
}
private: System::Void gridStudents_CellDoubleClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
	if (selectedId()->Length > 0) openDialog(selectedId());
}
private: System::Void btnNew_Click(System::Object^ sender, System::EventArgs^ e) {
	openDialog("");
}
private: System::Void btnEdit_Click(System::Object^ sender, System::EventArgs^ e) {
	if (selectedId()->Length > 0) openDialog(selectedId());
}
private: System::Void btnRefresh_TextChanged(System::Object^ sender, System::EventArgs^ e) {
	loadStudents();
}
private: System::Void txtSearch_TextChanged(System::Object^ sender, System::EventArgs^ e) {
	loadStudents();
}
private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
	System::String^ id = selectedId();
	if (id->Length == 0) return;
	if (MessageBox::Show("Delete student " + id + "?\n\nTheir login account will also be deleted. This cannot be undone.",
		"Delete Student", MessageBoxButtons::YesNo, MessageBoxIcon::Warning,
		MessageBoxDefaultButton::Button2) != System::Windows::Forms::DialogResult::Yes) return;
	try {
		AdminStaff admin;
		AdminStaff::findByPersonId(Session::current().getPersonId(), admin);
		admin.deleteStudent(toStd(id));
		loadStudents();
	}
	catch (const std::exception& ex) {
		MessageBox::Show(toManaged(ex.what()), "Delete Student", MessageBoxButtons::OK, MessageBoxIcon::Error);
	}
}
private: System::Void tsStudents_ItemClicked(System::Object^ sender, System::Windows::Forms::ToolStripItemClickedEventArgs^ e) {
}
private: System::Void StudentsPage_Load(System::Object^ sender, System::EventArgs^ e) {
	gridStudents->Columns->Add("id", "Student ID");
	gridStudents->Columns->Add("first", "First Name");
	gridStudents->Columns->Add("last", "Last Name");
	gridStudents->Columns->Add("programme", "Programme");
	gridStudents->Columns->Add("year", "Year Group");
	gridStudents->Columns->Add("status", "Status");
	gridStudents->Columns->Add("balance", "Fee Balance");
	loadStudents();
}
};
}
