#include <iostream>
#include <cstdint>
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <string>
#include <fstream>

void Spacer(std::int32_t n)
{
	for (std::int32_t i = 0; i < n; i++)
		std::cout << "-";

	std::cout << "\n";
}

void Heading(std::int32_t n, const std::string& text)
{
	for (std::int32_t i = 0; i < n; i++)
		std::cout << "-";

	std::cout << " " << text << " ";

	for (std::int32_t i = 0; i < n; i++)
		std::cout << "-";

	std::cout << "\n";
}

#define DEFAULT 11
#define YELLOW 14
#define ORANGE 6
#define RED 4

void SetColor(std::int16_t color)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), static_cast<WORD>(color));
}
void ColorDebug()
{
	for (std::int32_t i = 0; i < 256; i++)
	{
		SetColor(i);
		std::cout << i << ": " << "Some text\n";
	}
}

int main()
{
	SetColor(DEFAULT);
	std::string pesel;

	// Input
	bool success = false;
	while (!success)
	{
		std::cout << "Wpisz PESEL: ";
		std::cin >> pesel;

		success = !std::cin.fail();

		if (!success)
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		}
		else
		{
			if (pesel.length() > 11)
				pesel = pesel.substr(0, 11);
		}
	}

	std::ofstream input;
	input.open(pesel + ".txt");
	input.close();

	// Output
	std::cout << "Pesel: " << pesel << std::endl;
	for (std::int32_t i = 0; i < 11; i++)
	{
		switch (i)
		{
			case 0:
			{
				SetColor(YELLOW);
				Heading(5, "Rok urodzenia");
				SetColor(DEFAULT);
			} break;

			case 6:
			{
				SetColor(YELLOW);
				Heading(5, "Numer serii");
				SetColor(DEFAULT);
			} break;

			case 9:
			{
				SetColor(YELLOW);
				Heading(3, "Plec");
				SetColor(DEFAULT);
			} break;

			case 10:
			{
				SetColor(YELLOW);
				Heading(5, "Cyfra kontrolna");
				SetColor(DEFAULT);
			} break;
		}

		SetColor(DEFAULT);
		std::cout << "cyfra [" << i + 1 << "]: ";
		SetColor(ORANGE);
		std::cout << pesel[i] << std::endl;
	}

	SetColor(DEFAULT);
	std::cout << std::endl;

	// Year of birth
	std::int32_t year = std::atoi(pesel.substr(0, 2).c_str());

	// Month of birth
	std::int32_t month = std::atoi(pesel.substr(2, 2).c_str());
	std::int32_t series = 1;
	if (month > 80)
	{ // This means this is 1800-1899
		month -= 80;
		series = 0;
	}
	else if (month > 60)
	{ // This means this is 2200-2299
		month -= 60;
		series = 4;
	}
	else if (month > 40)
	{ // 2100-2199
		month -= 40;
		series = 3;
	}
	else if (month > 20)
	{
		// 2000-2099
		month -= 20;
		series = 2;
	}

	const std::string months[12] = {
		"Stycznia", "Lutego", "Marca", "Kwietnia", "Maja", "Czerwca", "Lipca", "Sierpnia", "Wrzesnia", "Pazdziernika", "Listopada", "Grudnia"
	};

	// Day of birth
	std::int32_t day = std::atoi(pesel.substr(4, 2).c_str());

	std::string reconstructedYear = "";
	switch (series)
	{
		case 0:
		{
			reconstructedYear = "18";
		} break;

		case 1:
		{
			reconstructedYear = "19";
		} break;

		case 2:
		{
			reconstructedYear = "20";
		} break;

		case 3:
		{
			reconstructedYear = "21";
		} break;

		case 4:
		{
			reconstructedYear = "22";
		} break;
	}

	reconstructedYear += pesel.substr(0, 2);

	std::cout << "Data urodzenia: " << day << " " << months[month-1] << " " << reconstructedYear << std::endl;

	// Sex
	std::int32_t sex = std::atoi(pesel.substr(9, 1).c_str());

	if (sex % 2 == 0)
		std::cout << "Kobieta\n";
	else
		std::cout << "Mezczyzna\n";

	// Control


	return 0;
}