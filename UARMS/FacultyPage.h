#pragma once
#include "models/Faculty.h"
#include "models/Department.h"
#include "models/AdminStaff.h"
#include "models/Session.h"
#include "util/StringConvert.h"
#include "FacultyDialog.h"
#include <map>

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;


namespace UARMS {

	/// <summary>
	/// Summary for FacultyPage
	/// </summary>
	public ref class FacultyPage : public System::Windows::Forms::UserControl
	{
	public:
		FacultyPage(void)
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
		~FacultyPage()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::DataGridView^ gridFaculty;
	protected:
	private: System::Windows::Forms::ToolStrip^ tsStudents;
	private: System::Windows::Forms::ToolStripButton^ btnNew;
	private: System::Windows::Forms::ToolStripSeparator^ toolStripSeparator1;
	private: System::Windows::Forms::ToolStripButton^ btnEdit;
	private: System::Windows::Forms::ToolStripSeparator^ toolStripSeparator2;
	private: System::Windows::Forms::ToolStripButton^ btnDelete;
	private: System::Windows::Forms::ToolStripSeparator^ toolStripSeparator3;
	private: System::Windows::Forms::ToolStripButton^ btnRefresh;
	private: System::Windows::Forms::ToolStripSeparator^ toolStripSeparator4;
	private: System::Windows::Forms::ToolStripLabel^ lblSearch;
	private: System::Windows::Forms::ToolStripTextBox^ txtSearch;
	private: System::Windows::Forms::ToolStripSeparator^ toolStripSeparator5;
	private: System::Windows::Forms::GroupBox^ grpDetails;
	private: System::Windows::Forms::TextBox^ txtDetails;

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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(FacultyPage::typeid));
			this->gridFaculty = (gcnew System::Windows::Forms::DataGridView());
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
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridFaculty))->BeginInit();
			this->tsStudents->SuspendLayout();
			this->grpDetails->SuspendLayout();
			this->SuspendLayout();
			// 
			// gridFaculty
			// 
			this->gridFaculty->AllowUserToAddRows = false;
			this->gridFaculty->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->gridFaculty->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->gridFaculty->Dock = System::Windows::Forms::DockStyle::Fill;
			this->gridFaculty->Location = System::Drawing::Point(0, 50);
			this->gridFaculty->Margin = System::Windows::Forms::Padding(6);
			this->gridFaculty->MultiSelect = false;
			this->gridFaculty->Name = L"gridFaculty";
			this->gridFaculty->ReadOnly = true;
			this->gridFaculty->RowHeadersWidth = 82;
			this->gridFaculty->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->gridFaculty->Size = System::Drawing::Size(1087, 562);
			this->gridFaculty->TabIndex = 5;
			// 
			// tsStudents
			// 
			this->tsStudents->ImageScalingSize = System::Drawing::Size(32, 32);
			this->tsStudents->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(11) {
				this->btnNew, this->toolStripSeparator1,
					this->btnEdit, this->toolStripSeparator2, this->btnDelete, this->toolStripSeparator3, this->btnRefresh, this->toolStripSeparator4,
					this->lblSearch, this->txtSearch, this->toolStripSeparator5
			});
			this->tsStudents->Location = System::Drawing::Point(0, 0);
			this->tsStudents->Name = L"tsStudents";
			this->tsStudents->Padding = System::Windows::Forms::Padding(0, 0, 4, 0);
			this->tsStudents->Size = System::Drawing::Size(1087, 50);
			this->tsStudents->TabIndex = 3;
			this->tsStudents->Text = L"toolStrip1";
			// 
			// btnNew
			// 
			this->btnNew->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->btnNew->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnNew.Image")));
			this->btnNew->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->btnNew->Name = L"btnNew";
			this->btnNew->Size = System::Drawing::Size(245, 44);
			this->btnNew->Text = L"New Faculty Member";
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
			// 
			// toolStripSeparator2
			// 
			this->toolStripSeparator2->Name = L"toolStripSeparator2";
			this->toolStripSeparator2->Size = System::Drawing::Size(6, 50);
			// 
			// btnDelete
			// 
			this->btnDelete->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
			this->btnDelete->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"btnDelete.Image")));
			this->btnDelete->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(88, 44);
			this->btnDelete->Text = L"Delete";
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
			// 
			// toolStripSeparator4
			// 
			this->toolStripSeparator4->Name = L"toolStripSeparator4";
			this->toolStripSeparator4->Size = System::Drawing::Size(6, 50);
			// 
			// lblSearch
			// 
			this->lblSearch->Name = L"lblSearch";
			this->lblSearch->Size = System::Drawing::Size(85, 44);
			this->lblSearch->Text = L"Search";
			// 
			// txtSearch
			// 
			this->txtSearch->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			this->txtSearch->Name = L"txtSearch";
			this->txtSearch->Size = System::Drawing::Size(100, 50);
			// 
			// toolStripSeparator5
			// 
			this->toolStripSeparator5->Name = L"toolStripSeparator5";
			this->toolStripSeparator5->Size = System::Drawing::Size(6, 50);
			// 
			// grpDetails
			// 
			this->grpDetails->Controls->Add(this->txtDetails);
			this->grpDetails->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->grpDetails->Location = System::Drawing::Point(0, 612);
			this->grpDetails->Margin = System::Windows::Forms::Padding(6);
			this->grpDetails->Name = L"grpDetails";
			this->grpDetails->Padding = System::Windows::Forms::Padding(6);
			this->grpDetails->Size = System::Drawing::Size(1087, 338);
			this->grpDetails->TabIndex = 4;
			this->grpDetails->TabStop = false;
			this->grpDetails->Text = L"Faculty Details";
			// 
			// txtDetails
			// 
			this->txtDetails->Dock = System::Windows::Forms::DockStyle::Fill;
			this->txtDetails->Location = System::Drawing::Point(6, 30);
			this->txtDetails->Margin = System::Windows::Forms::Padding(6);
			this->txtDetails->Multiline = true;
			this->txtDetails->Name = L"txtDetails";
			this->txtDetails->ReadOnly = true;
			this->txtDetails->Size = System::Drawing::Size(1075, 302);
			this->txtDetails->TabIndex = 0;
			// 
			// FacultyPage
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->gridFaculty);
			this->Controls->Add(this->tsStudents);
			this->Controls->Add(this->grpDetails);
			this->Name = L"FacultyPage";
			this->Size = System::Drawing::Size(1087, 950);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridFaculty))->EndInit();
			this->tsStudents->ResumeLayout(false);
			this->tsStudents->PerformLayout();
			this->grpDetails->ResumeLayout(false);
			this->grpDetails->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	};
}
