#pragma once
#include "models/Faculty.h"
#include "models/Department.h"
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
	/// Summary for FacultyDialog
	/// </summary>
	public ref class FacultyDialog : public System::Windows::Forms::Form
	{
	public:
		FacultyDialog(void)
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
		~FacultyDialog()
		{
			if (components)
			{
				delete components;
			}
		}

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
			this->SuspendLayout();
			// 
			// FacultyDialog
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 30);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(879, 814);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.25F));
			this->Margin = System::Windows::Forms::Padding(3, 4, 3, 4);
			this->Name = L"FacultyDialog";
			this->Text = L"FacultyDialog";
			this->ResumeLayout(false);

		}
#pragma endregion
	};
}
