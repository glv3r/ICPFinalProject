#pragma once
#include "models/Course.h"
#include "models/Faculty.h"
#include "util/StringConvert.h"
#include "CourseDialog.h"
#include <map>

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;


namespace UARMS {

	/// <summary>
	/// Summary for CoursesPage
	/// </summary>
	public ref class CoursesPage : public System::Windows::Forms::UserControl
	{
	public:
		CoursesPage(void)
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
		~CoursesPage()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::ToolStrip^ toolStrip1;
	protected:
	private: System::Windows::Forms::ToolStripButton^ btnNew;
	private: System::Windows::Forms::ToolStripSeparator^ toolStripSeparator1;
	private: System::Windows::Forms::ToolStripButton^ btnEdit;
	private: System::Windows::Forms::ToolStripSeparator^ toolStripSeparator2;
	private: System::Windows::Forms::ToolStripButton^ btnToggleActive;

	private: System::Windows::Forms::ToolStripSeparator^ toolStripSeparator3;
	private: System::Windows::Forms::ToolStripButton^ btnRefresh;
	private: System::Windows::Forms::ToolStripSeparator^ toolStripSeparator4;
	private: System::Windows::Forms::ToolStripLabel^ toolStripLabel1;
	private: System::Windows::Forms::ToolStripTextBox^ txtSearch;
	private: System::Windows::Forms::ToolStripSeparator^ toolStripSeparator5;
	private: System::Windows::Forms::Label^ lblNote;
	private: System::Windows::Forms::DataGridView^ gridCourses;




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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(CoursesPage::typeid));
			this->toolStrip1 = (gcnew System::Windows::Forms::ToolStrip());
			this->btnNew = (gcnew System::Windows::Forms::ToolStripButton());
			this->toolStripSeparator1 = (gcnew System::Windows::Forms::ToolStripSeparator());
			this->btnEdit = (gcnew System::Windows::Forms::ToolStripButton());
			this->toolStripSeparator2 = (gcnew System::Windows::Forms::ToolStripSeparator());
			this->btnToggleActive = (gcnew System::Windows::Forms::ToolStripButton());
			this->toolStripSeparator3 = (gcnew System::Windows::Forms::ToolStripSeparator());
			this->btnRefresh = (gcnew System::Windows::Forms::ToolStripButton());
			this->toolStripSeparator4 = (gcnew System::Windows::Forms::ToolStripSeparator());
			this->toolStripLabel1 = (gcnew System::Windows::Forms::ToolStripLabel());
			this->txtSearch = (gcnew System::Windows::Forms::ToolStripTextBox());
			this->toolStripSeparator5 = (gcnew System::Windows::Forms::ToolStripSeparator());
			this->lblNote = (gcnew System::Windows::Forms::Label());
			this->gridCourses = (gcnew System::Windows::Forms::DataGridView());
			this->toolStrip1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridCourses))->BeginInit();
			this->SuspendLayout();
			// 
			// toolStrip1
			// 
			this->toolStrip1->ImageScalingSize = System::Drawing::Size(32, 32);
			this->toolStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(11) {
				this->btnNew, this->toolStripSeparator1,
					this->btnEdit, this->toolStripSeparator2, this->btnToggleActive, this->toolStripSeparator3, this->btnRefresh, this->toolStripSeparator4,
					this->toolStripLabel1, this->txtSearch, this->toolStripSeparator5
			});
			this->toolStrip1->Location = System::Drawing::Point(0, 0);
			this->toolStrip1->Name = L"toolStrip1";
			this->toolStrip1->Padding = System::Windows::Forms::Padding(0, 0, 4, 0);
			this->toolStrip1->Size = System::Drawing::Size(1228, 50);
			this->toolStrip1->TabIndex = 0;
			this->toolStrip1->Text = L"toolStrip1";
			// 
			// btnNew
			// 
			this->btnNew->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->btnNew->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnNew.Image")));
			this->btnNew->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->btnNew->Name = L"btnNew";
			this->btnNew->Size = System::Drawing::Size(147, 44);
			this->btnNew->Text = L"New Course";
			this->btnNew->Click += gcnew System::EventHandler(this, &CoursesPage::btnNew_Click);
			// 
			// toolStripSeparator1
			// 
			this->toolStripSeparator1->Name = L"toolStripSeparator1";
			this->toolStripSeparator1->Size = System::Drawing::Size(6, 50);
			// 
			// btnEdit
			// 
			this->btnEdit->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->btnEdit->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnEdit.Image")));
			this->btnEdit->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->btnEdit->Name = L"btnEdit";
			this->btnEdit->Size = System::Drawing::Size(58, 44);
			this->btnEdit->Text = L"Edit";
			this->btnEdit->Click += gcnew System::EventHandler(this, &CoursesPage::btnEdit_Click);
			// 
			// toolStripSeparator2
			// 
			this->toolStripSeparator2->Name = L"toolStripSeparator2";
			this->toolStripSeparator2->Size = System::Drawing::Size(6, 50);
			// 
			// btnToggleActive
			// 
			this->btnToggleActive->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->btnToggleActive->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnToggleActive.Image")));
			this->btnToggleActive->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->btnToggleActive->Name = L"btnToggleActive";
			this->btnToggleActive->Size = System::Drawing::Size(161, 44);
			this->btnToggleActive->Text = L"Mark Inactive";
			this->btnToggleActive->Click += gcnew System::EventHandler(this, &CoursesPage::btnToggleActive_Click);
			// 
			// toolStripSeparator3
			// 
			this->toolStripSeparator3->Name = L"toolStripSeparator3";
			this->toolStripSeparator3->Size = System::Drawing::Size(6, 50);
			// 
			// btnRefresh
			// 
			this->btnRefresh->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->btnRefresh->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnRefresh.Image")));
			this->btnRefresh->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->btnRefresh->Name = L"btnRefresh";
			this->btnRefresh->Size = System::Drawing::Size(97, 44);
			this->btnRefresh->Text = L"Refresh";
			this->btnRefresh->TextChanged += gcnew System::EventHandler(this, &CoursesPage::btnRefresh_TextChanged);
			// 
			// toolStripSeparator4
			// 
			this->toolStripSeparator4->Name = L"toolStripSeparator4";
			this->toolStripSeparator4->Size = System::Drawing::Size(6, 50);
			// 
			// toolStripLabel1
			// 
			this->toolStripLabel1->Name = L"toolStripLabel1";
			this->toolStripLabel1->Size = System::Drawing::Size(85, 44);
			this->toolStripLabel1->Text = L"Search";
			// 
			// txtSearch
			// 
			this->txtSearch->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			this->txtSearch->Name = L"txtSearch";
			this->txtSearch->Size = System::Drawing::Size(150, 50);
			this->txtSearch->TextChanged += gcnew System::EventHandler(this, &CoursesPage::txtSearch_TextChanged);
			// 
			// toolStripSeparator5
			// 
			this->toolStripSeparator5->Name = L"toolStripSeparator5";
			this->toolStripSeparator5->Size = System::Drawing::Size(6, 50);
			// 
			// lblNote
			// 
			this->lblNote->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->lblNote->Location = System::Drawing::Point(0, 854);
			this->lblNote->Margin = System::Windows::Forms::Padding(6, 0, 6, 0);
			this->lblNote->Name = L"lblNote";
			this->lblNote->Size = System::Drawing::Size(1228, 54);
			this->lblNote->TabIndex = 1;
			this->lblNote->Text = L"Courses that students have enrolled in cannot be deleted. Mark them inactive inst"
				L"ead so old transcripts stay correct.";
			// 
			// gridCourses
			// 
			this->gridCourses->AllowUserToAddRows = false;
			this->gridCourses->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->gridCourses->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->gridCourses->Dock = System::Windows::Forms::DockStyle::Fill;
			this->gridCourses->Location = System::Drawing::Point(0, 50);
			this->gridCourses->Margin = System::Windows::Forms::Padding(6, 6, 6, 6);
			this->gridCourses->MultiSelect = false;
			this->gridCourses->Name = L"gridCourses";
			this->gridCourses->ReadOnly = true;
			this->gridCourses->RowHeadersWidth = 82;
			this->gridCourses->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->gridCourses->Size = System::Drawing::Size(1228, 804);
			this->gridCourses->TabIndex = 2;
			this->gridCourses->SelectionChanged += gcnew System::EventHandler(this, &CoursesPage::gridCourses_SelectionChanged);
			// 
			// CoursesPage
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->gridCourses);
			this->Controls->Add(this->lblNote);
			this->Controls->Add(this->toolStrip1);
			this->Margin = System::Windows::Forms::Padding(6, 6, 6, 6);
			this->Name = L"CoursesPage";
			this->Size = System::Drawing::Size(1228, 908);
			this->Load += gcnew System::EventHandler(this, &CoursesPage::CoursesPage_Load);
			this->toolStrip1->ResumeLayout(false);
			this->toolStrip1->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridCourses))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
	private:
		void loadCourses() {
			try {
				gridCourses->Rows->Clear();
				System::String^ search = txtSearch->Text->Trim()->ToLower();

				std::map<std::string, std::string> lecturerNames;
				for (const Faculty& f : Faculty::findAll()) lecturerNames[f.getStaffId()] = f.getFullName();

				for (const Course& c : Course::findAll(true)) {
					System::String^ code = toManaged(c.getCourseCode());
					System::String^ title = toManaged(c.getTitle());
					if (search->Length > 0 && !code->ToLower()->Contains(search) && !title->ToLower()->Contains(search))
						continue;

					std::string prerequisites;
					for (const std::string& p : c.getPrerequisites())
						prerequisites += (prerequisites.empty() ? "" : ", ") + p;
					if (prerequisites.empty()) prerequisites = "(none)";

					int row = gridCourses->Rows->Add(code, title,
						toManaged(std::to_string(c.getCreditHours())), toManaged(std::to_string(c.getLevel())),
						toManaged(lecturerNames[c.getLecturerId()]), toManaged(prerequisites),
						toManaged(c.getIsActive() ? "Yes" : "No"));
					if (!c.getIsActive())
						gridCourses->Rows[row]->DefaultCellStyle->ForeColor = System::Drawing::Color::Gray;
				}
			}
			catch (const std::exception& ex) {
				MessageBox::Show(toManaged(ex.what()), "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		System::String^ selectedCode() {
			if (gridCourses->SelectedRows->Count == 0) return "";
			return gridCourses->SelectedRows[0]->Cells[0]->Value->ToString();
		}

		void openDialog(System::String^ code) {
			CourseDialog^ dialog = gcnew CourseDialog();
			dialog->editCourseCode = code;
			if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) loadCourses();
		}
#pragma endregion
		// Added in code so the designer file stays untouched
		void addDeleteButton() {
			ToolStripButton^ btnDelete = gcnew ToolStripButton("Delete");
			btnDelete->DisplayStyle = ToolStripItemDisplayStyle::Text;
			btnDelete->Click += gcnew System::EventHandler(this, &CoursesPage::btnDelete_Click);
			toolStrip1->Items->Insert(toolStrip1->Items->IndexOf(btnEdit) + 1, btnDelete);
		}
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		System::String^ code = selectedCode();
		if (code->Length == 0) return;
		if (MessageBox::Show("Delete course " + code + "?", "Delete Course", MessageBoxButtons::YesNo,
			MessageBoxIcon::Warning, MessageBoxDefaultButton::Button2) != System::Windows::Forms::DialogResult::Yes) return;
		try {
			Course c;
			if (Course::findById(toStd(code), c)) c.remove();   // refused if students have enrolled
			loadCourses();
		}
		catch (const std::exception& ex) {
			MessageBox::Show(toManaged(ex.what()), "Cannot delete course", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}
	private: System::Void CoursesPage_Load(System::Object^ sender, System::EventArgs^ e) {
		addDeleteButton();
		gridCourses->Columns->Add("code", "Code");
		gridCourses->Columns->Add("title", "Title");
		gridCourses->Columns->Add("credits", "Credits");
		gridCourses->Columns->Add("level", "Level");
		gridCourses->Columns->Add("lecturer", "Lecturer");
		gridCourses->Columns->Add("prereqs", "Prerequisites");
		gridCourses->Columns->Add("active", "Active");
		loadCourses();
	}
private: System::Void btnNew_Click(System::Object^ sender, System::EventArgs^ e) {
	openDialog("");
}
private: System::Void btnEdit_Click(System::Object^ sender, System::EventArgs^ e) {
	if (selectedCode()->Length > 0) openDialog(selectedCode());
}
private: System::Void btnRefresh_TextChanged(System::Object^ sender, System::EventArgs^ e) {
	loadCourses();
}
private: System::Void txtSearch_TextChanged(System::Object^ sender, System::EventArgs^ e) {
	loadCourses();
}
private: System::Void gridCourses_SelectionChanged(System::Object^ sender, System::EventArgs^ e) {
	if (gridCourses->SelectedRows->Count > 0)
		btnToggleActive->Text = gridCourses->SelectedRows[0]->Cells[6]->Value->ToString() == "Yes"
		? "Mark Inactive" : "Mark Active";
}
private: System::Void btnToggleActive_Click(System::Object^ sender, System::EventArgs^ e) {
	try {
		Course c;
		if (selectedCode()->Length == 0 || !Course::findById(toStd(selectedCode()), c)) return;
		c.setIsActive(!c.getIsActive());
		c.update();
		loadCourses();
	}
	catch (const std::exception& ex) {
		MessageBox::Show(toManaged(ex.what()), "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
	}
}
};
}
