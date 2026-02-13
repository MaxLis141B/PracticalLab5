#include "MainForm.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace FractalApp;

[STAThread]
int main()
{
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);
	Application::Run(gcnew MainForm());
	return 0;
}