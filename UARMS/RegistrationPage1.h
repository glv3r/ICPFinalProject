#pragma once

#include <stdexcept>
#include "models/Course.h"
#include "models/Enrollment.h"
#include "models/Session.h"
#include "models/Student.h"
#include "util/AppConfig.h"
#include "util/StringConvert.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;


namespace UARMS {

	/// <summary>
	/// Summary for RegistrationPage1
	/// </summary>
	public ref class RegistrationPage1 : public System::Windows::Forms::UserControl
	{
	public:
		RegistrationPage1(void)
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
		~RegistrationPage1()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblAvailableCourses;
	protected:

	protected:
	private: System::Windows::Forms::DataGridView^ gridAvailableCourses;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colAvailableCode;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colAvailableTitle;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colAvailableCredits;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colAvailableEligibility;
	private: System::Windows::Forms::Button^ btnRegister;
	private: System::Windows::Forms::Label^ lblRegisteredCourses;
	private: System::Windows::Forms::DataGridView^ gridRegisteredCourses;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colRegisteredCode;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colRegisteredTitle;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colRegisteredCredits;
	private: System::Windows::Forms::Button^ btnDrop;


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
			this->lblAvailableCourses = (gcnew System::Windows::Forms::Label());
			this->gridAvailableCourses = (gcnew System::Windows::Forms::DataGridView());
			this->colAvailableCode = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colAvailableTitle = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colAvailableCredits = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colAvailableEligibility = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->btnRegister = (gcnew System::Windows::Forms::Button());
			this->lblRegisteredCourses = (gcnew System::Windows::Forms::Label());
			this->gridRegisteredCourses = (gcnew System::Windows::Forms::DataGridView());
			this->colRegisteredCode = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colRegisteredTitle = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colRegisteredCredits = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->btnDrop = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridAvailableCourses))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridRegisteredCourses))->BeginInit();
			this->SuspendLayout();
			// 
			// lblAvailableCourses
			// 
			this->lblAvailableCourses->AutoSize = true;
			this->lblAvailableCourses->Location = System::Drawing::Point(34, 35);
			this->lblAvailableCourses->Name = L"lblAvailableCourses";
			this->lblAvailableCourses->Size = System::Drawing::Size(171, 25);
			this->lblAvailableCourses->TabIndex = 0;
			this->lblAvailableCourses->Text = L"Available Courses";
			// 
			// gridAvailableCourses
			// 
			this->gridAvailableCourses->AllowUserToAddRows = false;
			this->gridAvailableCourses->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->gridAvailableCourses->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(4) {
				this->colAvailableCode, this->colAvailableTitle, this->colAvailableCredits, this->colAvailableEligibility
			});
			this->gridAvailableCourses->Location = System::Drawing::Point(39, 90);
			this->gridAvailableCourses->MultiSelect = false;
			this->gridAvailableCourses->Name = L"gridAvailableCourses";
			this->gridAvailableCourses->ReadOnly = true;
			this->gridAvailableCourses->RowHeadersWidth = 72;
			this->gridAvailableCourses->RowTemplate->Height = 31;
			this->gridAvailableCourses->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->gridAvailableCourses->Size = System::Drawing::Size(1133, 256);
			this->gridAvailableCourses->TabIndex = 1;
			// 
			// colAvailableCode
			// 
			this->colAvailableCode->HeaderText = L"Course Code";
			this->colAvailableCode->Name = L"colAvailableCode";
			// 
			// colAvailableTitle
			// 
			this->colAvailableTitle->HeaderText = L"Course Title";
			this->colAvailableTitle->Name = L"colAvailableTitle";
			// 
			// colAvailableCredits
			// 
			this->colAvailableCredits->HeaderText = L"Credits";
			this->colAvailableCredits->Name = L"colAvailableCredits";
			// 
			// colAvailableEligibility
			// 
			this->colAvailableEligibility->HeaderText = L"Eligibility";
			this->colAvailableEligibility->Name = L"colAvailableEligibility";
			// 
			// btnRegister
			// 
			this->btnRegister->Location = System::Drawing::Point(1046, 376);
			this->btnRegister->Name = L"btnRegister";
			this->btnRegister->Size = System::Drawing::Size(126, 48);
			this->btnRegister->TabIndex = 2;
			this->btnRegister->Text = L"Register";
			this->btnRegister->UseVisualStyleBackColor = true;
			// 
			// lblRegisteredCourses
			// 
			this->lblRegisteredCourses->AutoSize = true;
			this->lblRegisteredCourses->Location = System::Drawing::Point(34, 517);
			this->lblRegisteredCourses->Name = L"lblRegisteredCourses";
			this->lblRegisteredCourses->Size = System::Drawing::Size(184, 25);
			this->lblRegisteredCourses->TabIndex = 3;
			this->lblRegisteredCourses->Text = L"Registered Courses";
			// 
			// gridRegisteredCourses
			// 
			this->gridRegisteredCourses->AllowUserToAddRows = false;
			this->gridRegisteredCourses->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->gridRegisteredCourses->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(3) {
				this->colRegisteredCode, this->colRegisteredTitle, this->colRegisteredCredits
			});
			this->gridRegisteredCourses->Location = System::Drawing::Point(39, 563);
			this->gridRegisteredCourses->MultiSelect = false;
			this->gridRegisteredCourses->Name = L"gridRegisteredCourses";
			this->gridRegisteredCourses->ReadOnly = true;
			this->gridRegisteredCourses->RowHeadersWidth = 72;
			this->gridRegisteredCourses->RowTemplate->Height = 31;
			this->gridRegisteredCourses->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->gridRegisteredCourses->Size = System::Drawing::Size(1133, 256);
			this->gridRegisteredCourses->TabIndex = 4;
			// 
			// colRegisteredCode
			// 
			this->colRegisteredCode->HeaderText = L"Course Code";
			this->colRegisteredCode->Name = L"colRegisteredCode";
			// 
			// colRegisteredTitle
			// 
			this->colRegisteredTitle->HeaderText = L"Course Title";
			this->colRegisteredTitle->Name = L"colRegisteredTitle";
			// 
			// colRegisteredCredits
			// 
			this->colRegisteredCredits->HeaderText = L"Credits";
			this->colRegisteredCredits->Name = L"colRegisteredCredits";
			// 
			// btnDrop
			// 
			this->btnDrop->Location = System::Drawing::Point(1046, 849);
			this->btnDrop->Name = L"btnDrop";
			this->btnDrop->Size = System::Drawing::Size(126, 48);
			this->btnDrop->TabIndex = 5;
			this->btnDrop->Text = L"Drop";
			this->btnDrop->UseVisualStyleBackColor = true;
			// 
			// RegistrationPage1
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(11, 24);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->btnDrop);
			this->Controls->Add(this->gridRegisteredCourses);
			this->Controls->Add(this->lblRegisteredCourses);
			this->Controls->Add(this->btnRegister);
			this->Controls->Add(this->gridAvailableCourses);
			this->Controls->Add(this->lblAvailableCourses);
			this->Name = L"RegistrationPage1";
			this->btnRegister->Click += gcnew System::EventHandler(this, &RegistrationPage1::btnRegister_Click);
			this->btnDrop->Click += gcnew System::EventHandler(this, &RegistrationPage1::btnDrop_Click);
			this->Load += gcnew System::EventHandler(this, &RegistrationPage1::RegistrationPage1_Load);
			this->Size = System::Drawing::Size(1466, 941);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridAvailableCourses))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridRegisteredCourses))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	private:
		void LoadSignedInStudent(Student& student)
		{
			if (!Session::isSignedIn() ||
				!Student::findByPersonId(Session::current().getPersonId(), student)) {
				throw std::runtime_error("Sign in as a student to manage course registration.");
			}
		}

		void LoadRegistrationData(const Student& student)
		{
			// Fetch the rows before clearing either grid so a failed lookup keeps the current view.
			System::Collections::Generic::List<cli::array<System::Object^>^>^ availableRows =
				gcnew System::Collections::Generic::List<cli::array<System::Object^>^>();
			for (const Course& course : Course::findAll(false)) {
				const std::string code = course.getCourseCode();
				const std::string eligibility = student.checkCanRegister(code);
				availableRows->Add(gcnew cli::array<System::Object^>(4) {
					toManaged(code), toManaged(course.getTitle()), course.getCreditHours(),
					toManaged(eligibility.empty() ? "Eligible" : eligibility)
				});
			}

			System::Collections::Generic::List<cli::array<System::Object^>^>^ registeredRows =
				gcnew System::Collections::Generic::List<cli::array<System::Object^>^>();
			for (const Enrollment& enrollment : Enrollment::findByStudentInSemester(
				student.getStudentId(), AppConfig::CURRENT_SEMESTER, AppConfig::CURRENT_ACADEMIC_YEAR)) {
				const std::string code = enrollment.getCourseCode();
				Course course;
				const bool found = Course::findById(code, course);
				registeredRows->Add(gcnew cli::array<System::Object^>(3) {
					toManaged(code),
					toManaged(found ? course.getTitle() : std::string()),
					toManaged(found ? std::to_string(course.getCreditHours()) : std::string())
				});
			}

			gridAvailableCourses->Rows->Clear();
			for each (cli::array<System::Object^>^ row in availableRows) {
				gridAvailableCourses->Rows->Add(row);
			}
			gridRegisteredCourses->Rows->Clear();
			for each (cli::array<System::Object^>^ row in registeredRows) {
				gridRegisteredCourses->Rows->Add(row);
			}
			gridAvailableCourses->ClearSelection();
			gridRegisteredCourses->ClearSelection();
		}

		void RegistrationPage1_Load(System::Object^, System::EventArgs^)
		{
			if (this->DesignMode ||
				System::ComponentModel::LicenseManager::UsageMode == System::ComponentModel::LicenseUsageMode::Designtime) {
				return;
			}
			try {
				Student student;
				LoadSignedInStudent(student);
				LoadRegistrationData(student);
			}
			catch (const std::exception& ex) {
				MessageBox::Show(toManaged(ex.what()), L"Course Registration", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		void btnRegister_Click(System::Object^, System::EventArgs^)
		{
			if (gridAvailableCourses->SelectedRows->Count == 0) {
				MessageBox::Show(L"Select an available course first.", L"Course Registration");
				return;
			}
			try {
				Student student;
				LoadSignedInStudent(student);
				System::String^ code = safe_cast<System::String^>(
					gridAvailableCourses->SelectedRows[0]->Cells[L"colAvailableCode"]->Value);
				student.registerCourse(toStd(code));
				LoadRegistrationData(student);
			}
			catch (const std::exception& ex) {
				MessageBox::Show(toManaged(ex.what()), L"Course Registration", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		void btnDrop_Click(System::Object^, System::EventArgs^)
		{
			if (gridRegisteredCourses->SelectedRows->Count == 0) {
				MessageBox::Show(L"Select a registered course first.", L"Course Registration");
				return;
			}
			try {
				Student student;
				LoadSignedInStudent(student);
				System::String^ code = safe_cast<System::String^>(
					gridRegisteredCourses->SelectedRows[0]->Cells[L"colRegisteredCode"]->Value);
				student.dropCourse(toStd(code));
				LoadRegistrationData(student);
			}
			catch (const std::exception& ex) {
				MessageBox::Show(toManaged(ex.what()), L"Course Registration", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}
	};
}
