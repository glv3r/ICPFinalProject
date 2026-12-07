#pragma once
#include "models/Course.h"
#include "models/Faculty.h"
#include "models/Programme.h"
#include "util/StringConvert.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for CourseDialog
	/// </summary>
	public ref class CourseDialog : public System::Windows::Forms::Form
	{
	public:
		CourseDialog(void)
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
		~CourseDialog()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::GroupBox^ groupBox1;
	private: System::Windows::Forms::NumericUpDown^ numCreditHours;

	private: System::Windows::Forms::TextBox^ txtTitle;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::TextBox^ txtCourseCode;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::CheckBox^ chkActive;
	private: System::Windows::Forms::ComboBox^ cboLecturer;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::ComboBox^ cboLevel;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::GroupBox^ groupBox2;
	private: System::Windows::Forms::CheckedListBox^ clbPrerequisites;
	private: System::Windows::Forms::GroupBox^ groupBox3;
	private: System::Windows::Forms::CheckedListBox^ clbProgrammes;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::Button^ btnCancel;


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
			this->groupBox1 = (gcnew System::Windows::Forms::GroupBox());
			this->chkActive = (gcnew System::Windows::Forms::CheckBox());
			this->cboLecturer = (gcnew System::Windows::Forms::ComboBox());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->cboLevel = (gcnew System::Windows::Forms::ComboBox());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->numCreditHours = (gcnew System::Windows::Forms::NumericUpDown());
			this->txtTitle = (gcnew System::Windows::Forms::TextBox());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->txtCourseCode = (gcnew System::Windows::Forms::TextBox());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->groupBox2 = (gcnew System::Windows::Forms::GroupBox());
			this->clbPrerequisites = (gcnew System::Windows::Forms::CheckedListBox());
			this->groupBox3 = (gcnew System::Windows::Forms::GroupBox());
			this->clbProgrammes = (gcnew System::Windows::Forms::CheckedListBox());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->groupBox1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numCreditHours))->BeginInit();
			this->groupBox2->SuspendLayout();
			this->groupBox3->SuspendLayout();
			this->SuspendLayout();
			// 
			// groupBox1
			// 
			this->groupBox1->Controls->Add(this->chkActive);
			this->groupBox1->Controls->Add(this->cboLecturer);
			this->groupBox1->Controls->Add(this->label5);
			this->groupBox1->Controls->Add(this->cboLevel);
			this->groupBox1->Controls->Add(this->label4);
			this->groupBox1->Controls->Add(this->label3);
			this->groupBox1->Controls->Add(this->numCreditHours);
			this->groupBox1->Controls->Add(this->txtTitle);
			this->groupBox1->Controls->Add(this->label2);
			this->groupBox1->Controls->Add(this->txtCourseCode);
			this->groupBox1->Controls->Add(this->label1);
			this->groupBox1->Location = System::Drawing::Point(12, 12);
			this->groupBox1->Name = L"groupBox1";
			this->groupBox1->Size = System::Drawing::Size(594, 157);
			this->groupBox1->TabIndex = 0;
			this->groupBox1->TabStop = false;
			this->groupBox1->Text = L"Course Details";
			// 
			// chkActive
			// 
			this->chkActive->AutoSize = true;
			this->chkActive->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->chkActive->Location = System::Drawing::Point(102, 123);
			this->chkActive->Name = L"chkActive";
			this->chkActive->Size = System::Drawing::Size(173, 17);
			this->chkActive->TabIndex = 10;
			this->chkActive->Text = L"Active (open for registration)";
			this->chkActive->UseVisualStyleBackColor = true;
			// 
			// cboLecturer
			// 
			this->cboLecturer->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->cboLecturer->FormattingEnabled = true;
			this->cboLecturer->Items->AddRange(gcnew cli::array< System::Object^  >(4) { L"100", L"200", L"300", L"400" });
			this->cboLecturer->Location = System::Drawing::Point(396, 94);
			this->cboLecturer->Name = L"cboLecturer";
			this->cboLecturer->Size = System::Drawing::Size(174, 21);
			this->cboLecturer->TabIndex = 9;
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label5->Location = System::Drawing::Point(344, 95);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(51, 13);
			this->label5->TabIndex = 8;
			this->label5->Text = L"Lecturer:";
			// 
			// cboLevel
			// 
			this->cboLevel->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->cboLevel->FormattingEnabled = true;
			this->cboLevel->Items->AddRange(gcnew cli::array< System::Object^  >(4) { L"100", L"200", L"300", L"400" });
			this->cboLevel->Location = System::Drawing::Point(396, 28);
			this->cboLevel->Name = L"cboLevel";
			this->cboLevel->Size = System::Drawing::Size(174, 21);
			this->cboLevel->TabIndex = 7;
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label4->Location = System::Drawing::Point(344, 29);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(35, 13);
			this->label4->TabIndex = 6;
			this->label4->Text = L"Level:";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label3->Location = System::Drawing::Point(10, 95);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(74, 13);
			this->label3->TabIndex = 5;
			this->label3->Text = L"Credit hours:";
			// 
			// numCreditHours
			// 
			this->numCreditHours->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->numCreditHours->Location = System::Drawing::Point(102, 93);
			this->numCreditHours->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 6, 0, 0, 0 });
			this->numCreditHours->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->numCreditHours->Name = L"numCreditHours";
			this->numCreditHours->Size = System::Drawing::Size(120, 22);
			this->numCreditHours->TabIndex = 4;
			this->numCreditHours->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			// 
			// txtTitle
			// 
			this->txtTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->txtTitle->Location = System::Drawing::Point(102, 61);
			this->txtTitle->Name = L"txtTitle";
			this->txtTitle->Size = System::Drawing::Size(468, 22);
			this->txtTitle->TabIndex = 3;
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label2->Location = System::Drawing::Point(10, 61);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(31, 13);
			this->label2->TabIndex = 2;
			this->label2->Text = L"Title:";
			// 
			// txtCourseCode
			// 
			this->txtCourseCode->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->txtCourseCode->Location = System::Drawing::Point(102, 29);
			this->txtCourseCode->Name = L"txtCourseCode";
			this->txtCourseCode->Size = System::Drawing::Size(216, 22);
			this->txtCourseCode->TabIndex = 1;
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label1->Location = System::Drawing::Point(10, 29);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(74, 13);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Course code:";
			// 
			// groupBox2
			// 
			this->groupBox2->Controls->Add(this->clbPrerequisites);
			this->groupBox2->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->groupBox2->Location = System::Drawing::Point(12, 175);
			this->groupBox2->Name = L"groupBox2";
			this->groupBox2->Size = System::Drawing::Size(290, 161);
			this->groupBox2->TabIndex = 1;
			this->groupBox2->TabStop = false;
			this->groupBox2->Text = L"Prerequisites";
			// 
			// clbPrerequisites
			// 
			this->clbPrerequisites->CheckOnClick = true;
			this->clbPrerequisites->Dock = System::Windows::Forms::DockStyle::Fill;
			this->clbPrerequisites->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->clbPrerequisites->FormattingEnabled = true;
			this->clbPrerequisites->Location = System::Drawing::Point(3, 18);
			this->clbPrerequisites->Name = L"clbPrerequisites";
			this->clbPrerequisites->Size = System::Drawing::Size(284, 140);
			this->clbPrerequisites->TabIndex = 0;
			// 
			// groupBox3
			// 
			this->groupBox3->Controls->Add(this->clbProgrammes);
			this->groupBox3->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->groupBox3->Location = System::Drawing::Point(316, 175);
			this->groupBox3->Name = L"groupBox3";
			this->groupBox3->Size = System::Drawing::Size(290, 161);
			this->groupBox3->TabIndex = 2;
			this->groupBox3->TabStop = false;
			this->groupBox3->Text = L"Offered in Programmes";
			// 
			// clbProgrammes
			// 
			this->clbProgrammes->CheckOnClick = true;
			this->clbProgrammes->Dock = System::Windows::Forms::DockStyle::Fill;
			this->clbProgrammes->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->clbProgrammes->FormattingEnabled = true;
			this->clbProgrammes->Location = System::Drawing::Point(3, 18);
			this->clbProgrammes->Name = L"clbProgrammes";
			this->clbProgrammes->Size = System::Drawing::Size(284, 140);
			this->clbProgrammes->TabIndex = 0;
			// 
			// btnSave
			// 
			this->btnSave->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnSave->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			this->btnSave->Location = System::Drawing::Point(417, 347);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(92, 37);
			this->btnSave->TabIndex = 3;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &CourseDialog::btnSave_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			this->btnCancel->Location = System::Drawing::Point(511, 347);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(92, 37);
			this->btnCancel->TabIndex = 4;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			// 
			// CourseDialog
			// 
			this->AcceptButton = this->btnSave;
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->btnCancel;
			this->ClientSize = System::Drawing::Size(618, 406);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->groupBox3);
			this->Controls->Add(this->groupBox2);
			this->Controls->Add(this->groupBox1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"CourseDialog";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"CourseDialog";
			this->Load += gcnew System::EventHandler(this, &CourseDialog::CourseDialog_Load);
			this->groupBox1->ResumeLayout(false);
			this->groupBox1->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numCreditHours))->EndInit();
			this->groupBox2->ResumeLayout(false);
			this->groupBox3->ResumeLayout(false);
			this->ResumeLayout(false);

		}
#pragma endregion

	public:
		System::String^ editCourseCode;   // empty = adding; set = editing that course
    private:
	// Each list matches its control's items, in the same order
	System::Collections::Generic::List<System::String^>^ lecturerIds;
	System::Collections::Generic::List<System::String^>^ prereqCodes;
	System::Collections::Generic::List<int>^ programmeIds;



	private: System::Void CourseDialog_Load(System::Object^ sender, System::EventArgs^ e) {
		try {
			bool editing = !System::String::IsNullOrEmpty(editCourseCode);

			lecturerIds = gcnew System::Collections::Generic::List<System::String^>();
			cboLecturer->Items->Clear();
			for (const Faculty& f : Faculty::findAll()) {
				cboLecturer->Items->Add(toManaged(f.getFullName() + " (" + f.getStaffId() + ")"));
				lecturerIds->Add(toManaged(f.getStaffId()));
			}

			prereqCodes = gcnew System::Collections::Generic::List<System::String^>();
			clbPrerequisites->Items->Clear();
			for (const Course& c : Course::findAll()) {
				if (editing && c.getCourseCode() == toStd(editCourseCode)) continue;   // not its own prerequisite
				clbPrerequisites->Items->Add(toManaged(c.getCourseCode() + " - " + c.getTitle()));
				prereqCodes->Add(toManaged(c.getCourseCode()));
			}

			programmeIds = gcnew System::Collections::Generic::List<int>();
			clbProgrammes->Items->Clear();
			for (const Programme& p : Programme::findAll()) {
				clbProgrammes->Items->Add(toManaged(p.getName()));
				programmeIds->Add(p.getProgrammeId());
			}

			if (!editing) {
				this->Text = "Add Course";
				numCreditHours->Value = 3;
				cboLevel->SelectedIndex = 0;
				chkActive->Checked = true;
				if (cboLecturer->Items->Count > 0) cboLecturer->SelectedIndex = 0;
				return;
			}

			Course c;
			if (!Course::findById(toStd(editCourseCode), c)) { MessageBox::Show("Course not found."); this->Close(); return; }
			this->Text = "Edit Course";
			txtCourseCode->Text = toManaged(c.getCourseCode());
			txtCourseCode->ReadOnly = true;                       // the code is the course's ID: can't change it
			txtTitle->Text = toManaged(c.getTitle());
			numCreditHours->Value = c.getCreditHours();
			cboLevel->SelectedItem = toManaged(std::to_string(c.getLevel()));
			cboLecturer->SelectedIndex = lecturerIds->IndexOf(toManaged(c.getLecturerId()));
			chkActive->Checked = c.getIsActive();
			for (const std::string& code : c.getPrerequisites()) {
				int i = prereqCodes->IndexOf(toManaged(code));
				if (i >= 0) clbPrerequisites->SetItemChecked(i, true);
			}
			for (int id : c.getProgrammeIds()) {
				int i = programmeIds->IndexOf(id);
				if (i >= 0) clbProgrammes->SetItemChecked(i, true);
			}
		}
		catch (const std::exception& ex) {
			MessageBox::Show(toManaged(ex.what()), "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
		catch (System::Exception^ ex) {
			MessageBox::Show(ex->Message, "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}
private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
	try {
		bool editing = !System::String::IsNullOrEmpty(editCourseCode);
		Course c;
		// "cs313", "CS313" and "CS 313" all become "CS 313"
		System::String^ code = txtCourseCode->Text->ToUpper()->Replace(" ", "");
		code = System::Text::RegularExpressions::Regex::Replace(code, "^([A-Z]+)([0-9]+)$", "$1 $2");
		c.setCourseCode(toStd(code));
		c.setTitle(toStd(txtTitle->Text->Trim()));
		c.setCreditHours(System::Decimal::ToInt32(numCreditHours->Value));
		c.setLevel(cboLevel->SelectedIndex >= 0 ? System::Int32::Parse(cboLevel->Text) : 100);
		int li = cboLecturer->SelectedIndex;
		c.setLecturerId(li >= 0 && li < lecturerIds->Count ? toStd(lecturerIds[li]) : "");
		c.setIsActive(chkActive->Checked);

		std::vector<std::string> prerequisites;
		for (int i = 0; i < clbPrerequisites->Items->Count; ++i)
			if (clbPrerequisites->GetItemChecked(i)) prerequisites.push_back(toStd(prereqCodes[i]));
		c.setPrerequisites(prerequisites);

		std::vector<int> programmes;
		for (int i = 0; i < clbProgrammes->Items->Count; ++i)
			if (clbProgrammes->GetItemChecked(i)) programmes.push_back(programmeIds[i]);

		if (editing) {
			c.update();
		}
		else {
			Course existing;
			if (Course::findById(c.getCourseCode(), existing)) {
				MessageBox::Show(toManaged("A course with code " + c.getCourseCode() + " already exists."),
					"Cannot save", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			c.insert();
		}
		c.setProgrammes(programmes);

		this->DialogResult = System::Windows::Forms::DialogResult::OK;
		this->Close();
	}
	catch (const std::exception& ex) {
		MessageBox::Show(toManaged(ex.what()), "Cannot save", MessageBoxButtons::OK, MessageBoxIcon::Warning);
	}
	catch (System::Exception^ ex) {
		MessageBox::Show(ex->Message, "Cannot save", MessageBoxButtons::OK, MessageBoxIcon::Warning);
	}
}
};
}
