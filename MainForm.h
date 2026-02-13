#pragma once

namespace FractalApp {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class MainForm : public System::Windows::Forms::Form
	{
	private:
		TextBox^ txtX1, ^ txtY1, ^ txtX2, ^ txtY2;
		TextBox^ txtVx1, ^ txtVy1, ^ txtVx2, ^ txtVy2;
		TextBox^ txtOrder;
		Button^ btnHermite;
		Button^ btnDandelion;
		PictureBox^ pictureBox;

		const float DEFAULT_X1 = 100.0f;
		const float DEFAULT_Y1 = 300.0f;
		const float DEFAULT_X2 = 500.0f;
		const float DEFAULT_Y2 = 300.0f;
		const float DEFAULT_VX1 = 200.0f;
		const float DEFAULT_VY1 = -100.0f;
		const float DEFAULT_VX2 = -200.0f;
		const float DEFAULT_VY2 = -100.0f;
		const int DEFAULT_ORDER = 3;

	public:
		MainForm(void)
		{
			InitializeComponent();
			SetupDefaultValues();
		}

	private:
		void InitializeComponent(void)
		{
			Label^ lblP1 = gcnew Label(); lblP1->Text = "P1 (X1,Y1):"; lblP1->Location = Point(10, 10);
			txtX1 = gcnew TextBox(); txtX1->Location = Point(110, 10); txtX1->Width = 60; txtX1->Text = "100";
			txtY1 = gcnew TextBox(); txtY1->Location = Point(180, 10); txtY1->Width = 60; txtY1->Text = "300";

			Label^ lblP2 = gcnew Label(); lblP2->Text = "P2 (X2,Y2):"; lblP2->Location = Point(10, 40);
			txtX2 = gcnew TextBox(); txtX2->Location = Point(110, 40); txtX2->Width = 60; txtX2->Text = "500";
			txtY2 = gcnew TextBox(); txtY2->Location = Point(180, 40); txtY2->Width = 60; txtY2->Text = "300";

			Label^ lblV1 = gcnew Label(); lblV1->Text = "V1 (Vx1,Vy1):"; lblV1->Location = Point(10, 70);
			txtVx1 = gcnew TextBox(); txtVx1->Location = Point(110, 70); txtVx1->Width = 60; txtVx1->Text = "200";
			txtVy1 = gcnew TextBox(); txtVy1->Location = Point(180, 70); txtVy1->Width = 60; txtVy1->Text = "-100";

			Label^ lblV2 = gcnew Label(); lblV2->Text = "V2 (Vx2,Vy2):"; lblV2->Location = Point(10, 100);
			txtVx2 = gcnew TextBox(); txtVx2->Location = Point(110, 100); txtVx2->Width = 60; txtVx2->Text = "-200";
			txtVy2 = gcnew TextBox(); txtVy2->Location = Point(180, 100); txtVy2->Width = 60; txtVy2->Text = "-100";


			Label^ lblOrder = gcnew Label(); lblOrder->Text = "Порядок K:"; lblOrder->Location = Point(10, 130);
			txtOrder = gcnew TextBox(); txtOrder->Location = Point(110, 130); txtOrder->Width = 60; txtOrder->Text = "3";

	
			btnHermite = gcnew Button();
			btnHermite->Text = "Малювати криву Ерміта";
			btnHermite->Location = Point(10, 160);
			btnHermite->Width = 200;
			btnHermite->Click += gcnew EventHandler(this, &MainForm::btnHermite_Click);

			btnDandelion = gcnew Button();
			btnDandelion->Text = "Малювати фрактал \"Кульбабка\"";
			btnDandelion->Location = Point(10, 190);
			btnDandelion->Width = 200;
			btnDandelion->Click += gcnew EventHandler(this, &MainForm::btnDandelion_Click);

			pictureBox = gcnew PictureBox();
			pictureBox->Location = Point(250, 10);
			pictureBox->Size = Drawing::Size(600, 500);
			pictureBox->BorderStyle = BorderStyle::FixedSingle;
			pictureBox->BackColor = Color::White;

			this->Controls->Add(lblP1); this->Controls->Add(txtX1); this->Controls->Add(txtY1);
			this->Controls->Add(lblP2); this->Controls->Add(txtX2); this->Controls->Add(txtY2);
			this->Controls->Add(lblV1); this->Controls->Add(txtVx1); this->Controls->Add(txtVy1);
			this->Controls->Add(lblV2); this->Controls->Add(txtVx2); this->Controls->Add(txtVy2);
			this->Controls->Add(lblOrder); this->Controls->Add(txtOrder);
			this->Controls->Add(btnHermite);
			this->Controls->Add(btnDandelion);
			this->Controls->Add(pictureBox);

			this->Text = "Крива Ерміта та фрактал \"Кульбабка\"";
			this->Size = Drawing::Size(900, 600);
			this->StartPosition = FormStartPosition::CenterScreen;
		}

		void SetupDefaultValues()
		{
			txtX1->Text = DEFAULT_X1.ToString();
			txtY1->Text = DEFAULT_Y1.ToString();
			txtX2->Text = DEFAULT_X2.ToString();
			txtY2->Text = DEFAULT_Y2.ToString();
			txtVx1->Text = DEFAULT_VX1.ToString();
			txtVy1->Text = DEFAULT_VY1.ToString();
			txtVx2->Text = DEFAULT_VX2.ToString();
			txtVy2->Text = DEFAULT_VY2.ToString();
			txtOrder->Text = DEFAULT_ORDER.ToString();
		}

		void DrawHermiteCurve(float x1, float y1, float x2, float y2, float vx1, float vy1, float vx2, float vy2)
		{
			Graphics^ g = pictureBox->CreateGraphics();
			g->Clear(Color::White);

			g->DrawEllipse(Pens::Red, (float)x1 - 5.0f, (float)y1 - 5.0f, 10.0f, 10.0f);
			g->DrawEllipse(Pens::Red, (float)x2 - 5.0f, (float)y2 - 5.0f, 10.0f, 10.0f);
			g->DrawLine(Pens::Blue, x1, y1, x1 + vx1, y1 + vy1); 
			g->DrawLine(Pens::Green, x2, y2, x2 + vx2, y2 + vy2); 

			Bitmap^ bmp = gcnew Bitmap(pictureBox->Width, pictureBox->Height);
			Graphics^ gBmp = Graphics::FromImage(bmp);
			gBmp->Clear(Color::White);

			float t = 0.0f;
			const float dt = 0.01f;
			PointF prevPoint;

			while (t <= 1.0f)
			{
				float h00 = 2 * t * t * t - 3 * t * t + 1;
				float h10 = t * t * t - 2 * t * t + t;
				float h01 = -2 * t * t * t + 3 * t * t;
				float h11 = t * t * t - t * t;

				float x = h00 * x1 + h10 * vx1 + h01 * x2 + h11 * vx2;
				float y = h00 * y1 + h10 * vy1 + h01 * y2 + h11 * vy2;

				PointF currentPoint(x, y);

				if (t > 0)
					gBmp->DrawLine(Pens::Black, prevPoint, currentPoint);

				prevPoint = currentPoint;
				t += dt;
			}

			g->DrawImage(bmp, 0, 0);
			delete gBmp;
			delete bmp;
			delete g;
		}

		void DrawDandelionFractal(int order)
		{
			Graphics^ g = pictureBox->CreateGraphics();
			g->Clear(Color::White);

			float x1 = Convert::ToSingle(txtX1->Text->Trim());
			float y1 = Convert::ToSingle(txtY1->Text->Trim());
			float x2 = Convert::ToSingle(txtX2->Text->Trim());
			float y2 = Convert::ToSingle(txtY2->Text->Trim());

			PointF p1(x1, y1);
			PointF p2(x2, y2);

			DrawDandelionOnSegment(g, p1, p2, order, 0);

			Pen^ dashedPen = gcnew Pen(Color::Gray, 1.0f);
			dashedPen->DashStyle = System::Drawing::Drawing2D::DashStyle::Dot;
			g->DrawLine(dashedPen, p1, p2);
			delete dashedPen;

			delete g;
		}


		void DrawDandelionOnSegment(Graphics^ g, PointF p1, PointF p2, int maxOrder, int currentOrder)
		{
			if (currentOrder >= maxOrder)
			{
	
				g->DrawLine(Pens::Brown, p1, p2);
				return;
			}

		
			PointF mid((p1.X + p2.X) / 2.0f, (p1.Y + p2.Y) / 2.0f);

			float dx = p2.X - p1.X;
			float dy = p2.Y - p1.Y;
			float length = Math::Sqrt(dx * dx + dy * dy);

			float nx = -dy / length;
			float ny = dx / length;


			int seedCount = 5;
			float seedLength = length * 0.35f; 

			for (int i = 0; i < seedCount; i++)
			{

				float angle = (i - seedCount / 2.0f) * (Math::PI / 4.0f); 


				float endX = mid.X + seedLength * (nx * Math::Cos(angle) - ny * Math::Sin(angle));
				float endY = mid.Y + seedLength * (nx * Math::Sin(angle) + ny * Math::Cos(angle));
				PointF seedEnd(endX, endY);

				DrawDandelionOnSegment(g, mid, seedEnd, maxOrder, currentOrder + 1);
			}

			DrawDandelionOnSegment(g, p1, mid, maxOrder, currentOrder + 1);
			DrawDandelionOnSegment(g, mid, p2, maxOrder, currentOrder + 1);
		}

		

		System::Void btnHermite_Click(System::Object^ sender, System::EventArgs^ e)
		{
			try
			{
				float x1 = Convert::ToSingle(txtX1->Text);
				float y1 = Convert::ToSingle(txtY1->Text);
				float x2 = Convert::ToSingle(txtX2->Text);
				float y2 = Convert::ToSingle(txtY2->Text);
				float vx1 = Convert::ToSingle(txtVx1->Text);
				float vy1 = Convert::ToSingle(txtVy1->Text);
				float vx2 = Convert::ToSingle(txtVx2->Text);
				float vy2 = Convert::ToSingle(txtVy2->Text);

				DrawHermiteCurve(x1, y1, x2, y2, vx1, vy1, vx2, vy2);
			}
			catch (Exception^ ex)
			{
				MessageBox::Show("Помилка введення даних:\n" + ex->Message, "Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		System::Void btnDandelion_Click(System::Object^ sender, System::EventArgs^ e)
		{
			try
			{
				int order = Convert::ToInt32(txtOrder->Text->Trim());

				if (order < 0)
				{
					MessageBox::Show("Порядок не може бути від'ємним!", "Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
					return;
				}
				if (order > 5)
				{
					MessageBox::Show("Порядок > 5 може бути занадто повільним.\nВикористовується K=5.", "Увага", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					order = 5;
				}

				DrawDandelionFractal(order);
			}
			catch (FormatException^)
			{
				MessageBox::Show("Введіть ціле число в поле 'Порядок K'!", "Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
			catch (Exception^ ex)
			{
				MessageBox::Show("Помилка малювання: " + ex->Message, "Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}
	};
}