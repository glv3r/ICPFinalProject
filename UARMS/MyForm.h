#pragma once
#include "data/Database.h"
#include "util/StringConvert.h"
#include "models/Student.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for MyForm
	/// </summary>
	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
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
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::DataGridView^ grid;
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
			this->grid = (gcnew System::Windows::Forms::DataGridView());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->grid))->BeginInit();
			this->SuspendLayout();
			// 
			// grid
			// 
			this->grid->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->grid->Dock = System::Windows::Forms::DockStyle::Fill;
			this->grid->Location = System::Drawing::Point(0, 0);
			this->grid->Name = L"grid";
			this->grid->Size = System::Drawing::Size(637, 451);
			this->grid->TabIndex = 0;
			this->grid->CellContentClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &MyForm::grid_CellContentClick);
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(637, 451);
			this->Controls->Add(this->grid);
			this->Name = L"MyForm";
			this->Text = L"MyForm";
			this->Load += gcnew System::EventHandler(this, &MyForm::MyForm_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->grid))->EndInit();
			this->ResumeLayout(false);

		}
#pragma endregion
	private: System::Void grid_CellContentClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
	}
	private: System::Void MyForm_Load(System::Object^ sender, System::EventArgs^ e) {
		grid->Columns->Clear();
		grid->Columns->Add("id", "Student ID");
		grid->Columns->Add("name", "Name");
		grid->Columns->Add("year", "Year Group");
		grid->Columns->Add("status", "Status");
		try {
			std::vector<Student> students = Student::findAll();
			for (const Student& s : students) {
				grid->Rows->Add(toManaged(s.getStudentId()), toManaged(s.getFullName()),
					toManaged(std::to_string(s.getYearGroup())), toManaged(s.getStatus()));
			}

			// Polymorphism test: a Person* pointing at a Student calls Student's getRole()
			if (!students.empty()) {
				Person* p = &students[0];
				this->Text = toManaged(p->getRole() + " - " + p->getFullName());
			}
		}
		catch (const std::exception& ex) {
			MessageBox::Show(toManaged(ex.what()), "Database error",
				MessageBoxButtons::OK, MessageBoxIcon::Error);
		}
	}
	};
}
