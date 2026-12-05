#pragma once
#include "models/Student.h"
#include "models/Programme.h"
#include "models/AdminStaff.h"
#include "models/Session.h"
#include "util/StringConvert.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for StudentDialog
	/// </summary>
	public ref class StudentDialog : public System::Windows::Forms::Form
	{
	public:
		StudentDialog(void)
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
		~StudentDialog()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::GroupBox^ groupBox1;
	protected:
	private: System::Windows::Forms::GroupBox^ groupBox2;
	private: System::Windows::Forms::GroupBox^ groupBox3;
	private: System::Windows::Forms::GroupBox^ groupBox4;
	private: System::Windows::Forms::TextBox^ txtFirstName;

	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::GroupBox^ groupBox5;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::ComboBox^ cboGender;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::DateTimePicker^ dtpDateOfBirth;
	private: System::Windows::Forms::TextBox^ txtLastName;


	private: System::Windows::Forms::TextBox^ txtNationality;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::Label^ label6;
	private: System::Windows::Forms::TextBox^ txtAddress;
	private: System::Windows::Forms::Label^ label7;
	private: System::Windows::Forms::Label^ txtPhone;
	private: System::Windows::Forms::TextBox^ textBox3;
	private: System::Windows::Forms::TextBox^ txtEmail;
	private: System::Windows::Forms::Label^ txtGuardianName;
	private: System::Windows::Forms::TextBox^ txtGuardianPhone;
	private: System::Windows::Forms::Label^ label8;
	private: System::Windows::Forms::TextBox^ textBox4;
	private: System::Windows::Forms::Label^ label9;
	private: System::Windows::Forms::TextBox^ txtPreviousSchool;
	private: System::Windows::Forms::Label^ label11;
	private: System::Windows::Forms::ComboBox^ cboProgramme;
	private: System::Windows::Forms::TextBox^ txtStudentId;
	private: System::Windows::Forms::Label^ label10;
	private: System::Windows::Forms::Label^ label14;
	private: System::Windows::Forms::ComboBox^ cboStatus;
	private: System::Windows::Forms::Label^ label13;
	private: System::Windows::Forms::DateTimePicker^ dtpAdmissionDate;
	private: System::Windows::Forms::NumericUpDown^ numYearGroup;
	private: System::Windows::Forms::Label^ label12;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::Button^ btnCancel;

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
			this->txtNationality = (gcnew System::Windows::Forms::TextBox());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->cboGender = (gcnew System::Windows::Forms::ComboBox());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->dtpDateOfBirth = (gcnew System::Windows::Forms::DateTimePicker());
			this->txtLastName = (gcnew System::Windows::Forms::TextBox());
			this->txtFirstName = (gcnew System::Windows::Forms::TextBox());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->groupBox2 = (gcnew System::Windows::Forms::GroupBox());
			this->txtAddress = (gcnew System::Windows::Forms::TextBox());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->txtPhone = (gcnew System::Windows::Forms::Label());
			this->textBox3 = (gcnew System::Windows::Forms::TextBox());
			this->txtEmail = (gcnew System::Windows::Forms::TextBox());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->groupBox3 = (gcnew System::Windows::Forms::GroupBox());
			this->label9 = (gcnew System::Windows::Forms::Label());
			this->txtPreviousSchool = (gcnew System::Windows::Forms::TextBox());
			this->txtGuardianPhone = (gcnew System::Windows::Forms::TextBox());
			this->label8 = (gcnew System::Windows::Forms::Label());
			this->textBox4 = (gcnew System::Windows::Forms::TextBox());
			this->txtGuardianName = (gcnew System::Windows::Forms::Label());
			this->groupBox4 = (gcnew System::Windows::Forms::GroupBox());
			this->label14 = (gcnew System::Windows::Forms::Label());
			this->cboStatus = (gcnew System::Windows::Forms::ComboBox());
			this->label13 = (gcnew System::Windows::Forms::Label());
			this->dtpAdmissionDate = (gcnew System::Windows::Forms::DateTimePicker());
			this->numYearGroup = (gcnew System::Windows::Forms::NumericUpDown());
			this->label12 = (gcnew System::Windows::Forms::Label());
			this->label11 = (gcnew System::Windows::Forms::Label());
			this->cboProgramme = (gcnew System::Windows::Forms::ComboBox());
			this->txtStudentId = (gcnew System::Windows::Forms::TextBox());
			this->label10 = (gcnew System::Windows::Forms::Label());
			this->groupBox5 = (gcnew System::Windows::Forms::GroupBox());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->groupBox1->SuspendLayout();
			this->groupBox2->SuspendLayout();
			this->groupBox3->SuspendLayout();
			this->groupBox4->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numYearGroup))->BeginInit();
			this->SuspendLayout();
			// 
			// groupBox1
			// 
			this->groupBox1->Controls->Add(this->txtNationality);
			this->groupBox1->Controls->Add(this->label5);
			this->groupBox1->Controls->Add(this->label4);
			this->groupBox1->Controls->Add(this->cboGender);
			this->groupBox1->Controls->Add(this->label3);
			this->groupBox1->Controls->Add(this->dtpDateOfBirth);
			this->groupBox1->Controls->Add(this->txtLastName);
			this->groupBox1->Controls->Add(this->txtFirstName);
			this->groupBox1->Controls->Add(this->label2);
			this->groupBox1->Controls->Add(this->label1);
			this->groupBox1->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->groupBox1->Location = System::Drawing::Point(2, 2);
			this->groupBox1->Name = L"groupBox1";
			this->groupBox1->Size = System::Drawing::Size(369, 181);
			this->groupBox1->TabIndex = 0;
			this->groupBox1->TabStop = false;
			this->groupBox1->Text = L"Personal Information";
			// 
			// txtNationality
			// 
			this->txtNationality->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->txtNationality->Location = System::Drawing::Point(100, 135);
			this->txtNationality->Name = L"txtNationality";
			this->txtNationality->Size = System::Drawing::Size(245, 22);
			this->txtNationality->TabIndex = 9;
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label5->Location = System::Drawing::Point(11, 138);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(66, 13);
			this->label5->TabIndex = 8;
			this->label5->Text = L"Nationality:";
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label4->Location = System::Drawing::Point(12, 110);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(48, 13);
			this->label4->TabIndex = 7;
			this->label4->Text = L"Gender:";
			// 
			// cboGender
			// 
			this->cboGender->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboGender->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->cboGender->FormattingEnabled = true;
			this->cboGender->Items->AddRange(gcnew cli::array< System::Object^  >(2) { L"Male", L"Female" });
			this->cboGender->Location = System::Drawing::Point(100, 106);
			this->cboGender->Name = L"cboGender";
			this->cboGender->Size = System::Drawing::Size(245, 21);
			this->cboGender->TabIndex = 6;
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label3->Location = System::Drawing::Point(11, 84);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(76, 13);
			this->label3->TabIndex = 5;
			this->label3->Text = L"Date of Birth:";
			// 
			// dtpDateOfBirth
			// 
			this->dtpDateOfBirth->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->dtpDateOfBirth->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpDateOfBirth->Location = System::Drawing::Point(100, 80);
			this->dtpDateOfBirth->Name = L"dtpDateOfBirth";
			this->dtpDateOfBirth->Size = System::Drawing::Size(245, 22);
			this->dtpDateOfBirth->TabIndex = 4;
			// 
			// txtLastName
			// 
			this->txtLastName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->txtLastName->Location = System::Drawing::Point(100, 54);
			this->txtLastName->Name = L"txtLastName";
			this->txtLastName->Size = System::Drawing::Size(245, 22);
			this->txtLastName->TabIndex = 3;
			// 
			// txtFirstName
			// 
			this->txtFirstName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->txtFirstName->Location = System::Drawing::Point(100, 27);
			this->txtFirstName->Name = L"txtFirstName";
			this->txtFirstName->Size = System::Drawing::Size(245, 22);
			this->txtFirstName->TabIndex = 2;
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label2->Location = System::Drawing::Point(10, 57);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(62, 13);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Last Name:";
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label1->Location = System::Drawing::Point(10, 30);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(64, 13);
			this->label1->TabIndex = 0;
			this->label1->Text = L"First Name:";
			// 
			// groupBox2
			// 
			this->groupBox2->Controls->Add(this->txtAddress);
			this->groupBox2->Controls->Add(this->label7);
			this->groupBox2->Controls->Add(this->txtPhone);
			this->groupBox2->Controls->Add(this->textBox3);
			this->groupBox2->Controls->Add(this->txtEmail);
			this->groupBox2->Controls->Add(this->label6);
			this->groupBox2->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->groupBox2->Location = System::Drawing::Point(377, 2);
			this->groupBox2->Name = L"groupBox2";
			this->groupBox2->Size = System::Drawing::Size(379, 181);
			this->groupBox2->TabIndex = 1;
			this->groupBox2->TabStop = false;
			this->groupBox2->Text = L"Contact Information";
			// 
			// txtAddress
			// 
			this->txtAddress->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->txtAddress->Location = System::Drawing::Point(69, 90);
			this->txtAddress->Multiline = true;
			this->txtAddress->Name = L"txtAddress";
			this->txtAddress->Size = System::Drawing::Size(285, 59);
			this->txtAddress->TabIndex = 5;
			// 
			// label7
			// 
			this->label7->AutoSize = true;
			this->label7->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label7->Location = System::Drawing::Point(10, 90);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(51, 13);
			this->label7->TabIndex = 4;
			this->label7->Text = L"Address:";
			// 
			// txtPhone
			// 
			this->txtPhone->AutoSize = true;
			this->txtPhone->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->txtPhone->Location = System::Drawing::Point(10, 59);
			this->txtPhone->Name = L"txtPhone";
			this->txtPhone->Size = System::Drawing::Size(43, 13);
			this->txtPhone->TabIndex = 3;
			this->txtPhone->Text = L"Phone:";
			// 
			// textBox3
			// 
			this->textBox3->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->textBox3->Location = System::Drawing::Point(69, 56);
			this->textBox3->Name = L"textBox3";
			this->textBox3->Size = System::Drawing::Size(285, 22);
			this->textBox3->TabIndex = 2;
			// 
			// txtEmail
			// 
			this->txtEmail->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->txtEmail->Location = System::Drawing::Point(69, 27);
			this->txtEmail->Name = L"txtEmail";
			this->txtEmail->Size = System::Drawing::Size(285, 22);
			this->txtEmail->TabIndex = 1;
			// 
			// label6
			// 
			this->label6->AutoSize = true;
			this->label6->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label6->Location = System::Drawing::Point(10, 30);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(37, 13);
			this->label6->TabIndex = 0;
			this->label6->Text = L"Email:";
			// 
			// groupBox3
			// 
			this->groupBox3->Controls->Add(this->label9);
			this->groupBox3->Controls->Add(this->txtPreviousSchool);
			this->groupBox3->Controls->Add(this->txtGuardianPhone);
			this->groupBox3->Controls->Add(this->label8);
			this->groupBox3->Controls->Add(this->textBox4);
			this->groupBox3->Controls->Add(this->txtGuardianName);
			this->groupBox3->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->groupBox3->Location = System::Drawing::Point(2, 189);
			this->groupBox3->Name = L"groupBox3";
			this->groupBox3->Size = System::Drawing::Size(369, 214);
			this->groupBox3->TabIndex = 2;
			this->groupBox3->TabStop = false;
			this->groupBox3->Text = L"Guardian Information";
			// 
			// label9
			// 
			this->label9->AutoSize = true;
			this->label9->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label9->Location = System::Drawing::Point(12, 108);
			this->label9->Name = L"label9";
			this->label9->Size = System::Drawing::Size(91, 13);
			this->label9->TabIndex = 5;
			this->label9->Text = L"Previous School:";
			// 
			// txtPreviousSchool
			// 
			this->txtPreviousSchool->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->txtPreviousSchool->Location = System::Drawing::Point(132, 104);
			this->txtPreviousSchool->Name = L"txtPreviousSchool";
			this->txtPreviousSchool->Size = System::Drawing::Size(213, 22);
			this->txtPreviousSchool->TabIndex = 4;
			// 
			// txtGuardianPhone
			// 
			this->txtGuardianPhone->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->txtGuardianPhone->Location = System::Drawing::Point(132, 65);
			this->txtGuardianPhone->Name = L"txtGuardianPhone";
			this->txtGuardianPhone->Size = System::Drawing::Size(213, 22);
			this->txtGuardianPhone->TabIndex = 3;
			// 
			// label8
			// 
			this->label8->AutoSize = true;
			this->label8->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label8->Location = System::Drawing::Point(10, 68);
			this->label8->Name = L"label8";
			this->label8->Size = System::Drawing::Size(94, 13);
			this->label8->TabIndex = 2;
			this->label8->Text = L"Guardian Phone:";
			// 
			// textBox4
			// 
			this->textBox4->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->textBox4->Location = System::Drawing::Point(132, 30);
			this->textBox4->Name = L"textBox4";
			this->textBox4->Size = System::Drawing::Size(213, 22);
			this->textBox4->TabIndex = 1;
			// 
			// txtGuardianName
			// 
			this->txtGuardianName->AutoSize = true;
			this->txtGuardianName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->txtGuardianName->Location = System::Drawing::Point(10, 33);
			this->txtGuardianName->Name = L"txtGuardianName";
			this->txtGuardianName->Size = System::Drawing::Size(90, 13);
			this->txtGuardianName->TabIndex = 0;
			this->txtGuardianName->Text = L"Guardian Name:";
			// 
			// groupBox4
			// 
			this->groupBox4->Controls->Add(this->label14);
			this->groupBox4->Controls->Add(this->cboStatus);
			this->groupBox4->Controls->Add(this->label13);
			this->groupBox4->Controls->Add(this->dtpAdmissionDate);
			this->groupBox4->Controls->Add(this->numYearGroup);
			this->groupBox4->Controls->Add(this->label12);
			this->groupBox4->Controls->Add(this->label11);
			this->groupBox4->Controls->Add(this->cboProgramme);
			this->groupBox4->Controls->Add(this->txtStudentId);
			this->groupBox4->Controls->Add(this->label10);
			this->groupBox4->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->groupBox4->Location = System::Drawing::Point(377, 189);
			this->groupBox4->Name = L"groupBox4";
			this->groupBox4->Size = System::Drawing::Size(379, 214);
			this->groupBox4->TabIndex = 3;
			this->groupBox4->TabStop = false;
			this->groupBox4->Text = L"Academic Information";
			// 
			// label14
			// 
			this->label14->AutoSize = true;
			this->label14->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label14->Location = System::Drawing::Point(10, 174);
			this->label14->Name = L"label14";
			this->label14->Size = System::Drawing::Size(42, 13);
			this->label14->TabIndex = 15;
			this->label14->Text = L"Status:";
			// 
			// cboStatus
			// 
			this->cboStatus->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboStatus->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->cboStatus->FormattingEnabled = true;
			this->cboStatus->Items->AddRange(gcnew cli::array< System::Object^  >(4) { L"Active", L"Suspended", L"Withdrawn", L"Graduated" });
			this->cboStatus->Location = System::Drawing::Point(113, 170);
			this->cboStatus->Name = L"cboStatus";
			this->cboStatus->Size = System::Drawing::Size(230, 21);
			this->cboStatus->TabIndex = 14;
			// 
			// label13
			// 
			this->label13->AutoSize = true;
			this->label13->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label13->Location = System::Drawing::Point(10, 140);
			this->label13->Name = L"label13";
			this->label13->Size = System::Drawing::Size(90, 13);
			this->label13->TabIndex = 13;
			this->label13->Text = L"Admission Date:";
			// 
			// dtpAdmissionDate
			// 
			this->dtpAdmissionDate->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->dtpAdmissionDate->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpAdmissionDate->Location = System::Drawing::Point(113, 136);
			this->dtpAdmissionDate->Name = L"dtpAdmissionDate";
			this->dtpAdmissionDate->Size = System::Drawing::Size(231, 22);
			this->dtpAdmissionDate->TabIndex = 12;
			// 
			// numYearGroup
			// 
			this->numYearGroup->Location = System::Drawing::Point(113, 104);
			this->numYearGroup->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 2100, 0, 0, 0 });
			this->numYearGroup->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 2000, 0, 0, 0 });
			this->numYearGroup->Name = L"numYearGroup";
			this->numYearGroup->Size = System::Drawing::Size(120, 22);
			this->numYearGroup->TabIndex = 11;
			this->numYearGroup->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 2000, 0, 0, 0 });
			// 
			// label12
			// 
			this->label12->AutoSize = true;
			this->label12->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label12->Location = System::Drawing::Point(10, 107);
			this->label12->Name = L"label12";
			this->label12->Size = System::Drawing::Size(65, 13);
			this->label12->TabIndex = 10;
			this->label12->Text = L"Year group:";
			// 
			// label11
			// 
			this->label11->AutoSize = true;
			this->label11->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label11->Location = System::Drawing::Point(10, 74);
			this->label11->Name = L"label11";
			this->label11->Size = System::Drawing::Size(68, 13);
			this->label11->TabIndex = 9;
			this->label11->Text = L"Programme:";
			// 
			// cboProgramme
			// 
			this->cboProgramme->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboProgramme->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->cboProgramme->FormattingEnabled = true;
			this->cboProgramme->Location = System::Drawing::Point(113, 70);
			this->cboProgramme->Name = L"cboProgramme";
			this->cboProgramme->Size = System::Drawing::Size(230, 21);
			this->cboProgramme->TabIndex = 8;
			// 
			// txtStudentId
			// 
			this->txtStudentId->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->txtStudentId->Location = System::Drawing::Point(113, 30);
			this->txtStudentId->Name = L"txtStudentId";
			this->txtStudentId->ReadOnly = true;
			this->txtStudentId->Size = System::Drawing::Size(232, 22);
			this->txtStudentId->TabIndex = 3;
			// 
			// label10
			// 
			this->label10->AutoSize = true;
			this->label10->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->label10->Location = System::Drawing::Point(10, 33);
			this->label10->Name = L"label10";
			this->label10->Size = System::Drawing::Size(65, 13);
			this->label10->TabIndex = 2;
			this->label10->Text = L"Student ID:";
			// 
			// groupBox5
			// 
			this->groupBox5->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->groupBox5->Location = System::Drawing::Point(2, 409);
			this->groupBox5->Name = L"groupBox5";
			this->groupBox5->Size = System::Drawing::Size(754, 95);
			this->groupBox5->TabIndex = 4;
			this->groupBox5->TabStop = false;
			this->groupBox5->Text = L"Login Account";
			// 
			// btnSave
			// 
			this->btnSave->Location = System::Drawing::Point(535, 521);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(98, 34);
			this->btnSave->TabIndex = 5;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &StudentDialog::btnSave_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = System::Drawing::Point(639, 521);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(92, 34);
			this->btnCancel->TabIndex = 6;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			// 
			// StudentDialog
			// 
			this->AcceptButton = this->btnSave;
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->btnCancel;
			this->ClientSize = System::Drawing::Size(756, 567);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->groupBox5);
			this->Controls->Add(this->groupBox4);
			this->Controls->Add(this->groupBox3);
			this->Controls->Add(this->groupBox2);
			this->Controls->Add(this->groupBox1);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"StudentDialog";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"StudentDialog";
			this->Load += gcnew System::EventHandler(this, &StudentDialog::StudentDialog_Load);
			this->groupBox1->ResumeLayout(false);
			this->groupBox1->PerformLayout();
			this->groupBox2->ResumeLayout(false);
			this->groupBox2->PerformLayout();
			this->groupBox3->ResumeLayout(false);
			this->groupBox3->PerformLayout();
			this->groupBox4->ResumeLayout(false);
			this->groupBox4->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numYearGroup))->EndInit();
			this->ResumeLayout(false);

		}

	public:
		System::String^ editStudentId;   // empty = adding a new student; set = editing that student
private:
	System::Collections::Generic::List<int>^ programmeIds;   // matches cboProgramme's items, in order

	static System::DateTime toDate(const std::string& text) {
		return text.empty() ? System::DateTime::Today : System::DateTime::Parse(toManaged(text));
	}
	static std::string fromDate(System::DateTime date) {
		return toStd(date.ToString("yyyy-MM-dd"));
	}
#pragma endregion
	private: System::Void StudentDialog_Load(System::Object^ sender, System::EventArgs^ e) {
		try {
			programmeIds = gcnew System::Collections::Generic::List<int>();
			cboProgramme->Items->Clear();
			for (const Programme& p : Programme::findAll()) {
				cboProgramme->Items->Add(toManaged(p.getName()));
				programmeIds->Add(p.getProgrammeId());
			}

			if (System::String::IsNullOrEmpty(editStudentId)) {
				this->Text = "Add Student";
				txtStudentId->Text = "(generated on save)";
				cboGender->SelectedIndex = 0;
				cboStatus->SelectedItem = "Active";
				numYearGroup->Value = System::DateTime::Today.Year + 4;
				if (cboProgramme->Items->Count > 0) cboProgramme->SelectedIndex = 0;
				return;
			}

			this->Text = "Edit Student";
			Student s;
			if (!Student::findById(toStd(editStudentId), s)) {
				MessageBox::Show("Student not found.");
				this->Close();
				return;
			}
			txtStudentId->Text = toManaged(s.getStudentId());
			txtFirstName->Text = toManaged(s.getFirstName());
			txtLastName->Text = toManaged(s.getLastName());
			dtpDateOfBirth->Value = toDate(s.getDateOfBirth());
			cboGender->SelectedItem = toManaged(s.getGender());
			txtNationality->Text = toManaged(s.getNationality());
			txtEmail->Text = toManaged(s.getEmail());
			txtPhone->Text = toManaged(s.getPhone());
			txtAddress->Text = toManaged(s.getAddress());
			txtGuardianName->Text = toManaged(s.getGuardianName());
			txtGuardianPhone->Text = toManaged(s.getGuardianPhone());
			txtPreviousSchool->Text = toManaged(s.getPreviousSchool());
			cboProgramme->SelectedIndex = programmeIds->IndexOf(s.getProgrammeId());
			numYearGroup->Value = s.getYearGroup();
			dtpAdmissionDate->Value = toDate(s.getAdmissionDate());
			cboStatus->SelectedItem = toManaged(s.getStatus());
		}
		catch (const std::exception& ex) {
			MessageBox::Show(toManaged(ex.what()), "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}
private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
	try {
		bool editing = !System::String::IsNullOrEmpty(editStudentId);
		Student s;
		if (editing) Student::findById(toStd(editStudentId), s);   // keeps its personId and studentId

		int index = cboProgramme->SelectedIndex;
		

		s.setFirstName(toStd(txtFirstName->Text->Trim()));
		s.setLastName(toStd(txtLastName->Text->Trim()));
		s.setDateOfBirth(fromDate(dtpDateOfBirth->Value));
		s.setGender(toStd(cboGender->Text));
		s.setNationality(toStd(txtNationality->Text->Trim()));
		s.setEmail(toStd(txtEmail->Text->Trim()));
		s.setPhone(toStd(txtPhone->Text->Trim()));
		s.setAddress(toStd(txtAddress->Text->Trim()));
		s.setGuardianName(toStd(txtGuardianName->Text->Trim()));
		s.setGuardianPhone(toStd(txtGuardianPhone->Text->Trim()));
		s.setPreviousSchool(toStd(txtPreviousSchool->Text->Trim()));
		s.setProgrammeId(index >= 0 && index < programmeIds->Count ? programmeIds[index] : 0);
		s.setYearGroup(System::Decimal::ToInt32(numYearGroup->Value));
		s.setAdmissionDate(fromDate(dtpAdmissionDate->Value));
		s.setStatus(toStd(cboStatus->Text));

		AdminStaff admin;
		AdminStaff::findByPersonId(Session::current().getPersonId(), admin);

		if (editing) {
			admin.updateStudent(s);
		}
		else {
			admin.addStudent(s);
			MessageBox::Show(toManaged("Student saved with ID " + s.getStudentId() +
				".\n\nTheir username and first password are both " + s.getStudentId() + "."),
				"Student added", MessageBoxButtons::OK, MessageBoxIcon::Information);
		}
		this->DialogResult = System::Windows::Forms::DialogResult::OK;
		this->Close();
	}
	catch (const std::exception& ex) {
		MessageBox::Show(toManaged(ex.what()), "Cannot save", MessageBoxButtons::OK, MessageBoxIcon::Warning);
	}
}
};
}
