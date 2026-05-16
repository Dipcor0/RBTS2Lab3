#include <iostream> // Подключение ввод/вывод
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <list>        

#include <windows.h>
#include <cstdlib>  // для system()
#include <conio.h>  // _getwch

#include <thread>
#include <chrono>

#include <random>
#include "sqlite3.h"
using namespace std;


const wstring mes_after_task = L"Задача завершена.\n1. Выполнить задачу еще раз\n2. Вернуться в главное меню\nВыберите действие: ";
const wstring mes_error_int = L"Неверный ввод. Пожалуйста, введите целое число: ";
const wstring mes_error_float = L"Неверный ввод. Пожалуйста, введите число: ";
int action;


void clean_cin() {
	// Очистка флагов ошибок потока
	cin.clear();
	// суть этого блока в том, что идет проверка есть ли символы в буфере, и если
	// они есть, их удаляют
	if (cin.rdbuf()->in_avail() > 0) {
		cin.ignore(10000, '\n');
	}
}
void clean_wcin() {
	// Очистка флагов ошибок потока
	wcin.clear();

	// Суть этого блока в том, что идет проверка, есть ли символы в буфере, и если
	// они есть, их удаляют
	if (wcin.rdbuf()->in_avail() > 0) {
		wcin.ignore(10000, L'\n');
	}
}
void secure_cin_int(int* uk) {
	clean_cin();
	clean_wcin();
	while (!(cin >> *uk)) {
		wcout << mes_error_int;
		clean_cin();
		clean_wcin();
	}
	clean_wcin();
	clean_cin();
}
void secure_cin_float(float* uk) {
	clean_cin();
	while (!(std::cin >> *uk)) {
		wcout << mes_error_float;
		clean_cin();
	}
	clean_cin();
}
void secure_cin_double(double* uk) {
	clean_cin();
	while (!(std::cin >> *uk)) {
		wcout << mes_error_float;
		clean_cin();
	}
	clean_cin();
}
bool repeat_task() {
	while (true) {
		wcout << mes_after_task;
		secure_cin_int(&action);
		wcout << endl;
		if (action == 1) {
			return true;
		}
		else if (action == 2) {
			return false;
		}
		else {
			wcout << L"Введите определенное действие!\n";
		}
	}
}
void setupConsole() {
	// 1. Настраиваем кодировку консоли для русского текста
	SetConsoleOutputCP(CP_UTF8);  // UTF-8 для вывода
	SetConsoleCP(CP_UTF8);        // UTF-8 для ввода

	// 2. Сбрасываем числовой формат к стандартному (с точкой)
	// Это гарантирует, что числа будут выводиться с точкой, а не запятой
	setlocale(LC_NUMERIC, "C");

	// 3. Для wcin и wcout настраиваем только символы, но не числа
	// Создаем локаль, которая копирует классическую локаль, 
	// но использует русскую для символьных операций
	locale russian_text_only(locale::classic(), "ru_RU.UTF-8", locale::ctype);

	// Применяем к потокам
	wcout.imbue(russian_text_only);
	wcin.imbue(russian_text_only);

	// Альтернатива - просто не настраивать числовой формат
	// wcout.imbue(locale("ru_RU.UTF-8")); // Но тогда числа будут с запятой
}
void waitForKey() {
	wcout << L"Нажмите любую клавишу...";
	_getch();
}



class Client {
private:
	int id;
	wstring name;
	int age;
	int experience;
	double balance;
	int remainingMinutes;
	bool hasDiscount;
public:
	int getId() const { return id; }
	wstring getName() const { return name; }
	int getAge() const { return age; }
	int getExperience() const { return experience; }
	double getBalance() const { return balance; }
	int getRemainingMinutes() const { return remainingMinutes; }
	bool getHasDiscount() const { return hasDiscount; }
	void setBalance(double value) { balance += value; }

	Client(int id, wstring name, int age, int experience, double balance, int remainingMinutes, bool hasDiscount)
		: id(id), name(name), age(age), experience(experience), balance(balance), remainingMinutes(remainingMinutes), hasDiscount(hasDiscount) {
	}
	~Client() {}
};

class Car {
private:
	wstring brand;
	wstring model;
	wstring type;
	int id;
	wstring startOfOperation;
	double dayRate;
	double nightRate;
public:
	wstring getBrand() const { return brand; }
	wstring getModel() const { return model; }
	wstring getType() const { return type; }
	int getId() const { return id; }
	wstring getStartOfOperation() const { return startOfOperation; }
	double getDayRate() const { return dayRate; }
	double getNightRate() const { return nightRate; }

	Car(int id, wstring brand, wstring model, wstring type, wstring startOfOperation, double dayRate, double nightRate)
		: id(id), brand(brand), model(model), type(type), startOfOperation(startOfOperation), dayRate(dayRate), nightRate(nightRate) {
	}
	Car() {}
	virtual ~Car() {}
};

class EconomyCar : public Car {
public:
	EconomyCar(int id, wstring brand, wstring model, wstring startOfOperation, double dayRate, double nightRate)
		: Car(id, brand, model, L"EconomyCar", startOfOperation, dayRate, nightRate) {
	}
	~EconomyCar() {}
};
class BusinessCar : public Car {
public:
	BusinessCar(int id, wstring brand, wstring model, wstring startOfOperation, double dayRate, double nightRate)
		: Car(id, brand, model, L"BusinessCar", startOfOperation, dayRate, nightRate) {
	}
	~BusinessCar() {}
};
class Minivan : public Car {
public:
	Minivan(int id, wstring brand, wstring model, wstring startOfOperation, double dayRate, double nightRate)
		: Car(id, brand, model, L"Minivan", startOfOperation, dayRate, nightRate) {
	}
	~Minivan() {}
};
class ElectricCar : public Car {
public:
	ElectricCar(int id, wstring brand, wstring model, wstring startOfOperation, double dayRate, double nightRate)
		: Car(id, brand, model, L"ElectricCar", startOfOperation, dayRate, nightRate) {
	}
	~ElectricCar() {}
};

class CarSharingSystem {
private:
	Client* selectedClient;
	vector<Car*> availableCars;
	bool isNight;



	void getClient() {
		wcout << L"Логин: ";
		wstring login;
		wcin >> login;
		wcout << L"Пароль: ";
		wstring password;
		wcin >> password;

		sqlite3* db;
		sqlite3_open("task1.db", &db);

		sqlite3_stmt* stmt;
		sqlite3_prepare_v2(db, "SELECT id, name, age, experience, balance, remainingMinutes, hasDiscount FROM clients WHERE login = ? AND password = ?;", -1, &stmt, nullptr);
		sqlite3_bind_text16(stmt, 1, login.c_str(), -1, SQLITE_STATIC);
		sqlite3_bind_text16(stmt, 2, password.c_str(), -1, SQLITE_STATIC);

		if (sqlite3_step(stmt) == SQLITE_ROW) {
			int id = sqlite3_column_int(stmt, 0);
			wstring name = (const wchar_t*)sqlite3_column_text16(stmt, 1);
			int age = sqlite3_column_int(stmt, 2);
			int experience = sqlite3_column_int(stmt, 3);
			double balance = sqlite3_column_double(stmt, 4);
			int remainingMinutes = sqlite3_column_int(stmt, 5);
			bool hasDiscount = sqlite3_column_int(stmt, 6);

			selectedClient = new Client(id, name, age, experience, balance, remainingMinutes, hasDiscount);
		}
		else {
			wcout << L"Неверный логин или пароль." << endl;
			waitForKey();
		}

		sqlite3_finalize(stmt);
		sqlite3_close(db);
	}
	void registerClient() {
		sqlite3* db;
		sqlite3_open("task1.db", &db);
		wstring name, login, password;
		int age, experience;
		wcout << L"ФИО: ";
		wcin >> name;
		wcout << L"Возраст: ";
		secure_cin_int(&age);
		wcout << L"Стаж (лет): ";
		secure_cin_int(&experience);
		wcout << L"Логин: ";
		wcin >> login;

		sqlite3_stmt* stmtCheck;
		sqlite3_prepare_v2(db, "SELECT id FROM clients WHERE login = ?;", -1, &stmtCheck, nullptr);
		sqlite3_bind_text16(stmtCheck, 1, login.c_str(), -1, SQLITE_STATIC);
		if (sqlite3_step(stmtCheck) == SQLITE_ROW) {
			wcout << L"Пользователь с таким логином уже существует. " << endl;
			sqlite3_finalize(stmtCheck);
			sqlite3_close(db);
			waitForKey();
			return;
		}
		sqlite3_finalize(stmtCheck);

		wcout << L"Пароль: ";
		wcin >> password;
		int newId = 1;
		sqlite3_stmt* stmtId;
		sqlite3_prepare_v2(db, "SELECT MAX(id) FROM clients;", -1, &stmtId, nullptr);
		if (sqlite3_step(stmtId) == SQLITE_ROW && sqlite3_column_type(stmtId, 0) != SQLITE_NULL)
			newId = sqlite3_column_int(stmtId, 0) + 1;
		sqlite3_finalize(stmtId);
		Client* client = new Client(newId, name, age, experience, 0, 0, false);
		const char* sql = "INSERT INTO clients (id, name, age, experience, balance, remainingMinutes, hasDiscount, login, password) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?);";
		sqlite3_stmt* stmt;
		sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
		sqlite3_bind_int(stmt, 1, client->getId());
		sqlite3_bind_text16(stmt, 2, client->getName().c_str(), -1, SQLITE_STATIC);
		sqlite3_bind_int(stmt, 3, client->getAge());
		sqlite3_bind_int(stmt, 4, client->getExperience());
		sqlite3_bind_double(stmt, 5, client->getBalance());
		sqlite3_bind_int(stmt, 6, client->getRemainingMinutes());
		sqlite3_bind_int(stmt, 7, client->getHasDiscount());
		sqlite3_bind_text16(stmt, 8, login.c_str(), -1, SQLITE_STATIC);
		sqlite3_bind_text16(stmt, 9, password.c_str(), -1, SQLITE_STATIC);
		sqlite3_step(stmt);
		sqlite3_finalize(stmt);
		sqlite3_close(db);
		delete client;
	}

	int simulateRent(Car* car, int plannedMinutes, double totalCost) {
		selectedClient->setBalance(-totalCost);
		sqlite3* db;
		sqlite3_open("task1.db", &db);
		sqlite3_stmt* stmt;
		sqlite3_prepare_v2(db, "UPDATE clients SET balance = ? WHERE id = ?;", -1, &stmt, nullptr);
		sqlite3_bind_double(stmt, 1, selectedClient->getBalance());
		sqlite3_bind_int(stmt, 2, selectedClient->getId());
		sqlite3_step(stmt);
		sqlite3_finalize(stmt);
		sqlite3_close(db);
		wcout << L"Аренда начата! Нажмите любую клавишу для досрочного завершения." << endl;
		int elapsed = 0;
		while (elapsed < plannedMinutes) {
			Sleep(350);
			elapsed++;
			wcout << L"\rПрошло: " << elapsed << L" мин. из " << plannedMinutes << L" мин.";
			if (_kbhit()) {
				_getch();
				break;
			}
		}
		wcout << endl;
		wcout << L"Аренда завершена. Потрачено: " << elapsed << L" мин. из " << plannedMinutes << L" мин." << endl;
		wcout << L"Списано: " << totalCost << L" руб. Остаток баланса: " << selectedClient->getBalance() << L" руб." << endl;
		return elapsed;
	}
	void addHistory(Car* car, wstring startDateTime, wstring endDateTime) {
		sqlite3* db;
		sqlite3_open("task1.db", &db);
		sqlite3_stmt* stmtId;
		int newId = 1;

		sqlite3_prepare_v2(db, "SELECT MAX(id) FROM history;", -1, &stmtId, nullptr);

		if (sqlite3_step(stmtId) == SQLITE_ROW && sqlite3_column_type(stmtId, 0) != SQLITE_NULL)
			newId = sqlite3_column_int(stmtId, 0) + 1;

		sqlite3_finalize(stmtId);
		sqlite3_stmt* stmt;
		sqlite3_prepare_v2(db, "INSERT INTO history (id, clientId, carId, startDateTime, endDateTime) VALUES (?, ?, ?, ?, ?);", -1, &stmt, nullptr);
		sqlite3_bind_int(stmt, 1, newId);
		sqlite3_bind_int(stmt, 2, selectedClient->getId());
		sqlite3_bind_int(stmt, 3, car->getId());
		sqlite3_bind_text16(stmt, 4, startDateTime.c_str(), -1, SQLITE_STATIC);
		sqlite3_bind_text16(stmt, 5, endDateTime.c_str(), -1, SQLITE_STATIC);
		sqlite3_step(stmt);
		sqlite3_finalize(stmt);
		sqlite3_close(db);
	}
	void rent() {
		system("cls");
		wcout << L"\n=== ВЫБОР КЛАССА ===" << endl;
		map<wstring, vector<Car*>> byType;
		for (Car* car : availableCars)
			byType[car->getType()].push_back(car);
		vector<wstring> types;
		int i = 1;
		for (auto& pair : byType) {
			wcout << i << L". " << pair.first << L": " << pair.second.size() << L" шт." << endl;
			types.push_back(pair.first);
			i++;
		}
		wcout << L"0. Назад" << endl;
		wcout << L"Ваш выбор: ";
		int choice;
		secure_cin_int(&choice);
		if (choice == 0) return;
		if (choice < 1 || choice >(int)types.size()) return;
		wstring selectedType = types[choice - 1];
		if (selectedType == L"BusinessCar") {
			if (selectedClient->getExperience() < 5 || selectedClient->getAge() < 25) {
				wcout << L"Для аренды бизнес-класса необходим стаж от 5 лет и возраст от 25 лет." << endl;
				waitForKey();
				return;
			}
		}
		vector<Car*>& cars = byType[selectedType];


		system("cls");
		wcout << L"\n=== ВЫБОР АВТОМОБИЛЯ ===" << endl;
		i = 1;
		for (Car* car : cars) {
			wcout << i << L". " << car->getBrand() << L" - " << car->getModel() << endl;
			i++;
		}
		wcout << L"0. Назад" << endl;
		wcout << L"Ваш выбор: ";
		secure_cin_int(&choice);
		if (choice == 0) { rent(); return; }
		if (choice < 1 || choice >(int)cars.size()) return;
		Car* car = cars[choice - 1];
		double rate = isNight ? car->getNightRate() : car->getDayRate();


		// шаг 3: выбор тарифа
		while (true) {
			system("cls");
			wcout << L"\n=== ВЫБОР ТАРИФА ===" << endl;
			wcout << L"1. Поминутно (" << rate << L" руб/мин)" << endl;
			wcout << L"2. 1 час (" << rate * 60 * 0.95 << L" руб, скидка 5%)" << endl;
			wcout << L"3. 2 часа (" << rate * 120 * 0.90 << L" руб, скидка 10%)" << endl;
			wcout << L"4. 3 часа (" << rate * 180 * 0.80 << L" руб, скидка 20%)" << endl;
			wcout << L"5. Сутки (" << rate * 1440 * 0.70 << L" руб, скидка 30%)" << endl;
			wcout << L"6. История этого автомобиля" << endl;
			wcout << L"0. Назад" << endl;
			wcout << L"Ваш выбор: ";
			secure_cin_int(&choice);
			if (choice == 0) { rent(); return; }
			if (choice == 6) {
				system("cls");
				wcout << L"\n=== ИСТОРИЯ АВТОМОБИЛЯ ===" << endl;
				sqlite3* db;
				sqlite3_open("task1.db", &db);
				sqlite3_stmt* stmtH;
				sqlite3_prepare_v2(db, "SELECT h.id, c2.name, h.startDateTime, h.endDateTime FROM history h JOIN clients c2 ON h.clientId = c2.id WHERE h.carId = ?;", -1, &stmtH, nullptr);
				sqlite3_bind_int(stmtH, 1, car->getId());
				bool found = false;
				while (sqlite3_step(stmtH) == SQLITE_ROW) {
					found = true;
					int id = sqlite3_column_int(stmtH, 0);
					wstring clientName = (const wchar_t*)sqlite3_column_text16(stmtH, 1);
					wstring start = (const wchar_t*)sqlite3_column_text16(stmtH, 2);
					wstring end = (const wchar_t*)sqlite3_column_text16(stmtH, 3);
					wcout << id << L". " << clientName << L" | " << start << L" - " << end << endl;
				}
				if (!found)
					wcout << L"История пуста." << endl;
				sqlite3_finalize(stmtH);
				sqlite3_close(db);
				waitForKey();
				continue;
			}
			double cost = 0;
			int minutes = 0;
			if (choice == 1) {
				wcout << L"Введите количество минут: ";
				secure_cin_int(&minutes);
				if (minutes <= 0) continue;
				cost = rate * minutes;
			}
			else if (choice == 2) { cost = rate * 60 * 0.95;  minutes = 60; }
			else if (choice == 3) { cost = rate * 120 * 0.90; minutes = 120; }
			else if (choice == 4) { cost = rate * 180 * 0.80; minutes = 180; }
			else if (choice == 5) { cost = rate * 1440 * 0.70; minutes = 1440; }
			else continue;
			if (selectedClient->getBalance() < cost) {
				wcout << L"Недостаточно средств на балансе." << endl;
				wcout << L"Необходимо: " << cost << L" руб., доступно: " << selectedClient->getBalance() << L" руб." << endl;
				waitForKey();
				continue;
			}
			wcout << L"Стоимость аренды: " << cost << L" руб. Подтвердить? (1 - да, 0 - нет): ";
			secure_cin_int(&choice);
			if (choice != 1) continue;
			time_t startTime = time(nullptr);
			int elapsed = simulateRent(car, minutes, cost);
			time_t endTime = startTime + elapsed * 60;
			tm tStartBuf, tEndBuf;
			localtime_s(&tStartBuf, &startTime);
			wchar_t bufStart[20];
			wcsftime(bufStart, 20, L"%Y-%m-%d %H:%M:%S", &tStartBuf);
			localtime_s(&tEndBuf, &endTime);
			wchar_t bufEnd[20];
			wcsftime(bufEnd, 20, L"%Y-%m-%d %H:%M:%S", &tEndBuf);
			addHistory(car, wstring(bufStart), wstring(bufEnd));
			waitForKey();
			return;
		}
		waitForKey();
	}
	void aboutClient() {
		if (selectedClient) {
			wcout << L"Информация о пользователе:" << endl;
			wcout << L"ФИО: " << selectedClient->getName() << endl;
			wcout << L"Возраст: " << selectedClient->getAge() << endl;
			wcout << L"Стаж: " << selectedClient->getExperience() << endl;
			wcout << L"Баланс: " << selectedClient->getBalance() << endl;
			wcout << L"Осталось минут: " << selectedClient->getRemainingMinutes() << endl;
			wcout << L"Скидка: " << (selectedClient->getHasDiscount() ? L"Да" : L"Нет") << endl;
		}
		waitForKey();
	}
	void clientHistory() {
		if (selectedClient) {
			wcout << L"История поездок пользователя:" << endl;

			sqlite3* db;
			sqlite3_open("task1.db", &db);

			sqlite3_stmt* stmt;
			sqlite3_prepare_v2(db, "SELECT h.id, c.brand, c.model, h.startDateTime, h.endDateTime FROM history h JOIN cars c ON h.carId = c.id WHERE h.clientId = ?;", -1, &stmt, nullptr);
			sqlite3_bind_int(stmt, 1, selectedClient->getId());

			bool found = false;
			while (sqlite3_step(stmt) == SQLITE_ROW) {
				found = true;
				int id = sqlite3_column_int(stmt, 0);
				wstring brand = (const wchar_t*)sqlite3_column_text16(stmt, 1);
				wstring model = (const wchar_t*)sqlite3_column_text16(stmt, 2);
				wstring start = (const wchar_t*)sqlite3_column_text16(stmt, 3);
				wstring end = (const wchar_t*)sqlite3_column_text16(stmt, 4);
				wcout << id << L". " << brand << L" " << model << L" | " << start << L" - " << end << endl;
			}

			if (!found)
				wcout << L"История поездок пуста." << endl;

			sqlite3_finalize(stmt);
			sqlite3_close(db);
		}
		waitForKey();
	}
	void topUpBalance() {
		if (selectedClient) {
			wcout << L"Введите сумму для пополнения баланса: ";
			double amount;
			secure_cin_double(&amount);
			if (amount > 0) {
				selectedClient->setBalance(amount);

				sqlite3* db;
				sqlite3_open("task1.db", &db);
				sqlite3_stmt* stmt;
				sqlite3_prepare_v2(db, "UPDATE clients SET balance = ? WHERE id = ?;", -1, &stmt, nullptr);
				sqlite3_bind_double(stmt, 1, selectedClient->getBalance());
				sqlite3_bind_int(stmt, 2, selectedClient->getId());
				sqlite3_step(stmt);
				sqlite3_finalize(stmt);
				sqlite3_close(db);

				wcout << L"Баланс успешно пополнен!" << endl;
			}
			else {
				wcout << L"Сумма должна быть положительной!" << endl;
			}
		}
		waitForKey();
	}

	void openSession() {
		while (true) {
			system("cls");
			wcout << L"\n=== МЕНЮ ===" << endl;
			wcout << L"Режим: " << (isNight ? L"Ночь" : L"День") << endl;
			wcout << L"1. Аренда" << endl;
			wcout << L"2. О пользователе" << endl;
			wcout << L"3. История поездок" << endl;
			wcout << L"4. Пополнить баланс" << endl;
			wcout << L"5. Сменить режим (день/ночь)" << endl;
			wcout << L"0. Выход" << endl;
			wcout << L"Ваш выбор: ";
			int choice;
			secure_cin_int(&choice);
			if (choice == 0) {
				delete selectedClient;
				selectedClient = nullptr;
				break;
			}
			else if (choice == 1) rent();
			else if (choice == 2) aboutClient();
			else if (choice == 3) clientHistory();
			else if (choice == 4) topUpBalance();
			else if (choice == 5) isNight = !isNight;
		}
	}

	void load() {
		sqlite3* db;
		sqlite3_open("task1.db", &db);

		const char* sql = "SELECT * FROM cars;";
		sqlite3_stmt* stmt;

		sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

		while (sqlite3_step(stmt) == SQLITE_ROW) {
			int id = sqlite3_column_int(stmt, 0);
			wstring brand = (const wchar_t*)sqlite3_column_text16(stmt, 1);
			wstring model = (const wchar_t*)sqlite3_column_text16(stmt, 2);
			wstring type = (const wchar_t*)sqlite3_column_text16(stmt, 3);
			wstring startOfOperation = (const wchar_t*)sqlite3_column_text16(stmt, 4);
			double dayRate = sqlite3_column_double(stmt, 5);
			double nightRate = sqlite3_column_double(stmt, 6);

			Car* car = nullptr;
			if (type == L"EconomyCar")       car = new EconomyCar(id, brand, model, startOfOperation, dayRate, nightRate);
			else if (type == L"BusinessCar") car = new BusinessCar(id, brand, model, startOfOperation, dayRate, nightRate);
			else if (type == L"Minivan")     car = new Minivan(id, brand, model, startOfOperation, dayRate, nightRate);
			else if (type == L"ElectricCar") car = new ElectricCar(id, brand, model, startOfOperation, dayRate, nightRate);

			if (car != nullptr) availableCars.push_back(car);
		}

		sqlite3_finalize(stmt);
		sqlite3_close(db);
	}

public:
	CarSharingSystem() : selectedClient(nullptr), isNight(false) {}
	~CarSharingSystem() {
		for (Car* car : availableCars)
			delete car;
		availableCars.clear();
		if (selectedClient != nullptr)
			delete selectedClient;
	}

	void init() {
		sqlite3* db;
		ifstream dbFile("task1.db");
		bool exists = dbFile.good();
		dbFile.close();
		sqlite3_open("task1.db", &db);
		if (exists) {
			load();
		}
		else {
			const char* sql =
				"CREATE TABLE IF NOT EXISTS clients ("
				"id INTEGER PRIMARY KEY,"
				"name TEXT,"
				"age INTEGER,"
				"experience INTEGER,"
				"balance REAL,"
				"remainingMinutes INTEGER,"
				"hasDiscount INTEGER,"
				"login TEXT,"
				"password TEXT"
				");"
				"CREATE TABLE IF NOT EXISTS cars ("
				"id INTEGER PRIMARY KEY,"
				"brand TEXT,"
				"model TEXT,"
				"type TEXT,"
				"startOfOperation TEXT,"
				"dayRate REAL,"
				"nightRate REAL"
				");"
				"CREATE TABLE IF NOT EXISTS history ("
				"id INTEGER PRIMARY KEY,"
				"clientId INTEGER,"
				"carId INTEGER,"
				"startDateTime TEXT,"
				"endDateTime TEXT"
				");";
			sqlite3_exec(db, sql, nullptr, nullptr, nullptr);

			const char* insertCars =
				"INSERT INTO cars VALUES (1, 'Kia', 'Rio', 'EconomyCar', '2020-01-01', 5.0, 3.0);"
				"INSERT INTO cars VALUES (2, 'Mercedes', 'E-Class', 'BusinessCar', '2021-03-15', 15.0, 10.0);"
				"INSERT INTO cars VALUES (3, 'Volkswagen', 'Multivan', 'Minivan', '2019-06-20', 12.0, 8.0);"
				"INSERT INTO cars VALUES (4, 'Tesla', 'Model 3', 'ElectricCar', '2022-11-10', 10.0, 7.0);";
			sqlite3_exec(db, insertCars, nullptr, nullptr, nullptr);

			load();
		}
		sqlite3_close(db);
	}

	void run() {
		while (true) {
			system("cls");
			if (selectedClient != nullptr) {
				openSession();
			}
			else {
				wcout << L"\n=== КАРШЕРИНГ ===" << endl;
				wcout << L"1. Войти" << endl;
				wcout << L"2. Регистрация" << endl;
				wcout << L"0. Выход" << endl;
				wcout << L"Ваш выбор: ";
				int choice;
				secure_cin_int(&choice);
				if (choice == 0) break;
				else if (choice == 1) getClient();
				else if (choice == 2) registerClient();
				
			}
			
		}
	}
};

void task1() {
	CarSharingSystem css;
	css.init();
	css.run();
};





class Webinar {
private:
	wstring connectionLink;  // ссылка для подключения

public:
	Webinar(wstring link) : connectionLink(link) {}
	~Webinar() {}

	void open() {
		system("cls");
		wcout << L"Подключение к вебинару по ссылке: " << connectionLink << endl;
		wcout << L"Нажмите любую клавишу для выхода..." << endl;
		_getch();
	}
};
class VideoLecture {
private:
	wstring videoLink;  // ссылка на запись

public:
	VideoLecture(wstring link) : videoLink(link) {}
	~VideoLecture() {}

	void open() {
		system("cls");
		wcout << L"Просмотр видео-лекции по ссылке: " << videoLink << endl;
		wcout << L"Нажмите любую клавишу для выхода..." << endl;
		_getch();
	}
};
class Text {
private:
	wstring content;  // сам текст

public:
	Text(wstring text) : content(text) {}
	~Text() {}

	void open() {
		system("cls");
		wcout << L"=== ТЕКСТОВАЯ ЛЕКЦИЯ ===" << endl;
		wcout << content << endl;
		wcout << L"========================" << endl;
		wcout << L"Нажмите любую клавишу для выхода..." << endl;
		_getch();
	}
};
class Assignment {
private:
	vector<wstring> questions;              // вопросы
	vector<vector<wstring>> answerOptions;  // варианты ответов (для каждого вопроса свой список)
	vector<int> correctAnswers;             // список правильных ответов (индексы)
	vector<bool> isCompleted;               // флаги: какие вопросы уже решены правильно

public:
	Assignment(vector<wstring> questions_, vector<vector<wstring>> answerOptions_, vector<int> correctAnswers_) {
		questions = questions_;
		answerOptions = answerOptions_;
		correctAnswers = correctAnswers_;
		isCompleted = vector<bool>(questions.size(), false);
	}
	~Assignment() {}

	int getQuestionsCount() const { return questions.size(); }
	bool isQuestionCompleted(int index) const {
		return index >= 0 && index < isCompleted.size() ? isCompleted[index] : false;
	}

	void open() {
		system("cls");
		wcout << L"=== ТЕСТИРОВАНИЕ ===" << endl;

		bool exitTest = false;
		vector<bool> attemptedThisSession;  // Флаги: пробовали ли отвечать на вопрос в текущей сессии
		attemptedThisSession.resize(questions.size(), false);

		while (!exitTest) {
			bool allCompleted = true;

			for (int i = 0; i < questions.size(); i++) {
				if (!isCompleted[i]) {
					allCompleted = false;
					break;
				}
			}

			if (allCompleted) {
				wcout << L"\nПоздравляем! Все вопросы решены правильно!" << endl;
				wcout << L"1. Пройти тест заново" << endl;
				wcout << L"0. Выйти" << endl;
				wcout << L"Ваш выбор: ";

				int choice;
				secure_cin_int(&choice);

				if (choice == 1) {
					// Сбрасываем все флаги
					for (int i = 0; i < isCompleted.size(); i++) {
						isCompleted[i] = false;
					}
					for (int i = 0; i < attemptedThisSession.size(); i++) {
						attemptedThisSession[i] = false;
					}
					wcout << L"\nТест начат заново!" << endl;
					continue;
				}
				else {
					break;
				}
			}

			// Проходим по нерешенным вопросам, которые еще не пробовали в этой сессии
			bool hasUnattemptedQuestion = false;
			for (int i = 0; i < questions.size(); i++) {
				if (!isCompleted[i] && !attemptedThisSession[i]) {
					hasUnattemptedQuestion = true;
					break;
				}
			}

			if (!hasUnattemptedQuestion) {
				wcout << L"\nВы уже ответили на все доступные вопросы, но не все правильно." << endl;
				wcout << L"Начните тест заново, чтобы попробовать еще раз." << endl;
				wcout << L"1. Пройти тест заново" << endl;
				wcout << L"0. Выйти" << endl;
				wcout << L"Ваш выбор: ";

				int choice;
				secure_cin_int(&choice);

				if (choice == 1) {
					for (int i = 0; i < isCompleted.size(); i++) {
						isCompleted[i] = false;
					}
					for (int i = 0; i < attemptedThisSession.size(); i++) {
						attemptedThisSession[i] = false;
					}
					wcout << L"\nТест начат заново!" << endl;
					continue;
				}
				else {
					break;
				}
			}

			// Проходим по нерешенным вопросам, которые еще не пробовали
			for (int i = 0; i < questions.size(); i++) {
				if (!isCompleted[i] && !attemptedThisSession[i]) {
					wcout << L"\nВопрос " << (i + 1) << L": " << questions[i] << endl;
					wcout << L"Варианты ответов:" << endl;

					for (int j = 0; j < answerOptions[i].size(); j++) {
						wcout << L"  " << (j + 1) << L". " << answerOptions[i][j] << endl;
					}

					wcout << L"0. Выйти из тестирования" << endl;
					wcout << L"Ваш выбор: ";

					int choice;
					secure_cin_int(&choice);

					if (choice == 0) {
						exitTest = true;
						break;
					}

					if (choice >= 1 && choice <= answerOptions[i].size()) {
						if (choice - 1 == correctAnswers[i]) {
							wcout << L"Правильно!" << endl;
							isCompleted[i] = true;
						}
						else {
							wcout << L"Неправильно. Правильный ответ: "
								<< answerOptions[i][correctAnswers[i]] << endl;
							// Отмечаем, что вопрос уже пробовали в этой сессии
							attemptedThisSession[i] = true;
						}
					}
					else {
						wcout << L"Неверный выбор!" << endl;
					}
				}
			}

			if (exitTest) {
				wcout << L"Выход из тестирования..." << endl;
			}
		}

		wcout << L"Нажмите любую клавишу для выхода..." << endl;
		_getch();
	}

	void setQuestionCompleted(int index, bool completed) {
		if (index >= 0 && index < isCompleted.size()) {
			isCompleted[index] = completed;
		}
	}

	bool isFullyCompleted() const {
		for (bool completed : isCompleted) {
			if (!completed) return false;
		}
		return true;
	}
};

class Block {
private:
	wstring name;
	Webinar* webinar;
	VideoLecture* videoLecture;
	Text* text;
	Assignment* assignment;

	// Прогресс
	bool isWebinarWatched;     
	bool isVideoWatched;
	bool isTextRead;
	bool isAssignmentCompleted;

public:
	// Конструктор - параметр name, поле name
	Block(wstring name) : name(name),  
		webinar(nullptr),
		videoLecture(nullptr),
		text(nullptr),
		assignment(nullptr),
		isWebinarWatched(false),
		isVideoWatched(false),
		isTextRead(false),
		isAssignmentCompleted(false) {
	}
	~Block() {}


	// Геттер для имени
	wstring getName() { return name; }

	// Геттеры прогресса
	bool getIsWebinarWatched() const { return isWebinarWatched; }
	bool getIsVideoWatched() const { return isVideoWatched; }
	bool getIsTextRead() const { return isTextRead; }
	bool getIsAssignmentCompleted() const { return isAssignmentCompleted; }
	Assignment* getAssignment() { return assignment; }

	// Сеттеры прогресса
	void setWebinarWatched(bool watched) { isWebinarWatched = watched; }
	void setVideoWatched(bool watched) { isVideoWatched = watched; }
	void setTextRead(bool read) { isTextRead = read; }
	void setAssignmentCompleted(bool completed) { isAssignmentCompleted = completed; }

	// Сеттеры для материалов
	void setWebinar(Webinar* w) { webinar = w; }
	void setVideoLecture(VideoLecture* v) { videoLecture = v; }
	void setText(Text* t) { text = t; }
	void setAssignment(Assignment* a) { assignment = a; }


	// Метод отображения содержимого
	void showContents() {
		wcout << L"\n=== БЛОК: " << name << L" ===" << endl;  // <- используем name
		int option = 1;

		if (webinar != nullptr) {
			wcout << option << L". Вебинар";
			if (isWebinarWatched) wcout << L" [ПРОСМОТРЕНО]";
			wcout << endl;
			option++;
		}
		if (videoLecture != nullptr) {
			wcout << option << L". Видео-лекция";
			if (isVideoWatched) wcout << L" [ПРОСМОТРЕНО]";
			wcout << endl;
			option++;
		}
		if (text != nullptr) {
			wcout << option << L". Текст";
			if (isTextRead) wcout << L" [ПРОЧИТАНО]";
			wcout << endl;
			option++;
		}
		if (assignment != nullptr) {
			wcout << option << L". Тест";
			if (isAssignmentCompleted) wcout << L" [ПРОЙДЕН]";
			wcout << endl;
			option++;
		}
	}

	// Метод открытия материала
	void openMaterial(int materialNumber) {
		int currentOption = 1;

		if (webinar != nullptr) {
			if (materialNumber == currentOption) {
				webinar->open();
				isWebinarWatched = true;
				wcout << L"Прогресс сохранен: вебинар просмотрен!" << endl;
				return;
			}
			currentOption++;
		}

		if (videoLecture != nullptr) {
			if (materialNumber == currentOption) {
				videoLecture->open();
				isVideoWatched = true;
				wcout << L"Прогресс сохранен: видео просмотрено!" << endl;
				return;
			}
			currentOption++;
		}

		if (text != nullptr) {
			if (materialNumber == currentOption) {
				text->open();
				isTextRead = true;
				wcout << L"Прогресс сохранен: текст прочитан!" << endl;
				return;
			}
			currentOption++;
		}

		if (assignment != nullptr) {
			if (materialNumber == currentOption) {
				assignment->open();
				if (assignment->isFullyCompleted()) {
					isAssignmentCompleted = true;
					wcout << L"Прогресс сохранен: тест пройден!" << endl;
				}
				return;
			}
			currentOption++;
		}

		wcout << L"Неверный выбор!" << endl;
	}

	// Проверка полного прохождения блока
	bool isFullyCompleted() const {
		bool allCompleted = true;

		if (webinar != nullptr) {
			allCompleted = allCompleted && isWebinarWatched;
		}
		if (videoLecture != nullptr) {
			allCompleted = allCompleted && isVideoWatched;
		}
		if (text != nullptr) {
			allCompleted = allCompleted && isTextRead;
		}
		if (assignment != nullptr) {
			allCompleted = allCompleted && isAssignmentCompleted;
		}

		return allCompleted;
	}


	void open() {
		while (true) {
			system("cls");
			wcout << L"\n=== БЛОК КУРСА ===" << endl;
			int option = 1;

			if (webinar != nullptr) {
				wcout << option << L". Открыть вебинар";
				if (isWebinarWatched) wcout << L" [ПРОСМОТРЕНО]";
				wcout << endl;
				option++;
			}
			if (videoLecture != nullptr) {
				wcout << option << L". Открыть видео-лекцию";
				if (isVideoWatched) wcout << L" [ПРОСМОТРЕНО]";
				wcout << endl;
				option++;
			}
			if (text != nullptr) {
				wcout << option << L". Открыть текст";
				if (isTextRead) wcout << L" [ПРОЧИТАНО]";
				wcout << endl;
				option++;
			}
			if (assignment != nullptr) {
				wcout << option << L". Пройти тест";
				if (isAssignmentCompleted) wcout << L" [ПРОЙДЕН]";
				wcout << endl;
				option++;
			}
			wcout << L"0. Выйти из блока" << endl;
			wcout << L"Ваш выбор: ";

			int choice;
			secure_cin_int(&choice);

			if (choice == 0) {
				break;
			}

			int currentOption = 1;

			if (webinar != nullptr) {
				if (choice == currentOption) {
					webinar->open();
					isWebinarWatched = true;
					wcout << L"Прогресс сохранен: вебинар просмотрен!" << endl;
				}
				currentOption++;
			}

			if (videoLecture != nullptr) {
				if (choice == currentOption) {
					videoLecture->open();
					isVideoWatched = true;
					wcout << L"Прогресс сохранен: видео просмотрено!" << endl;
				}
				currentOption++;
			}

			if (text != nullptr) {
				if (choice == currentOption) {
					text->open();
					isTextRead = true;
					wcout << L"Прогресс сохранен: текст прочитан!" << endl;
				}
				currentOption++;
			}

			if (assignment != nullptr) {
				if (choice == currentOption) {
					assignment->open();
					if (assignment->isFullyCompleted()) {
						isAssignmentCompleted = true;
						wcout << L"Прогресс сохранен: тест пройден!" << endl;
					}
				}
				currentOption++;
			}

			if (choice < 1 || choice > currentOption - 1) {
				wcout << L"Неверный выбор!" << endl;
			}
		}
	}


	// Геттеры для прогресса
	bool CheckIsWebinarWatched() const { return isWebinarWatched; }
	bool CheckIsVideoWatched() const { return isVideoWatched; }
	bool CheckIsTextRead() const { return isTextRead; }
	bool CheckIsAssignmentCompleted() const { return isAssignmentCompleted; }



	// Синхронизация прогресса теста
	void syncAssignmentProgress(int questionIndex, bool completed) {
		if (assignment != nullptr) {
			assignment->setQuestionCompleted(questionIndex, completed);

			if (assignment->isFullyCompleted()) {
				isAssignmentCompleted = true;
			}
		}
	}
};
class Course {
private:
	vector<Block*> blocks;  // список блоков в курсе
	int currentBlockIndex;  // индекс текущего открытого блока
	wstring name;

	// Отзывы и оценки
	vector<pair<wstring, int>> reviews;  // {текст отзыва, оценка}
	double averageRating;

public:
	Course(wstring courseName) : currentBlockIndex(0), name(courseName), averageRating(0.0) {}
	~Course() {
		for (Block* block : blocks) {
			delete block;
		}
		blocks.clear();
	}

	void addReviewFromDB(const wstring& text, int rating) {
		reviews.push_back({ text, rating });
		// Пересчитываем среднюю оценку
		double sum = 0;
		for (const auto& r : reviews) {
			sum += r.second;
		}
		averageRating = sum / reviews.size();
	}

	vector<pair<wstring, int>> getReviews() const {
		return reviews;
	}

	void leaveReview() {
		wcout << L"\n=== ОСТАВИТЬ ОТЗЫВ О КУРСЕ: " << name << L" ===" << endl;

		wcout << L"Оцените курс от 1 до 5: ";
		int rating;
		secure_cin_int(&rating);
		//wcin >> rating;

		while (rating < 1 || rating > 5) {
			wcout << L"Оценка должна быть от 1 до 5. Повторите ввод: ";
			secure_cin_int(&rating);
		}

		wcout << L"Напишите ваш отзыв: ";
		wcin.ignore();
		wstring reviewText;
		getline(wcin, reviewText);

		reviews.push_back({ reviewText, rating });

		// Пересчитываем среднюю оценку
		double sum = 0;
		for (const auto& review : reviews) {
			sum += review.second;
		}
		averageRating = sum / reviews.size();

		wcout << L"\nСпасибо за ваш отзыв!" << endl;
	}

	wstring getName() { return name; }

	// Добавить блок в курс
	void addBlock(Block* block) {
		if (block != nullptr) {
			blocks.push_back(block);
		}
	}

	// Открыть блок по индексу
	void openBlock(int index) {
		if (index >= 0 && index < blocks.size()) {
			currentBlockIndex = index;
			blocks[currentBlockIndex]->open();
		}
	}

	// Получить текущий блок
	Block* getCurrentBlock() {
		if (currentBlockIndex >= 0 && currentBlockIndex < blocks.size()) {
			return blocks[currentBlockIndex];
		}
		return nullptr;
	}

	// Получить количество блоков
	int getBlocksCount() {
		return blocks.size();
	}

	// Получить процент прохождения курса
	int getCompletionPercentage() {
		if (blocks.empty()) {
			return 0;
		}

		int completedBlocks = 0;
		for (Block* block : blocks) {
			if (block->isFullyCompleted()) {
				completedBlocks++;
			}
		}

		return (completedBlocks * 100) / blocks.size();
	}

	// Проверка, полностью ли пройден курс
	bool isFullyCompleted() {
		for (Block* block : blocks) {
			if (!block->isFullyCompleted()) {
				return false;
			}
		}
		return !blocks.empty();
	}

	// Создать сертификат
	void generateCertificate() {
		if (!isFullyCompleted()) {
			wcout << L"\nВы не можете получить сертификат, так как курс пройден не полностью!" << endl;
			wcout << L"Прогресс: " << getCompletionPercentage() << L"%" << endl;
			return;
		}

		// Получаем имя пользователя
		wcout << L"\nВведите ваше имя для сертификата: ";
		//wcin.ignore();
		wstring userName;
		getline(wcin, userName);

		if (userName.empty()) {
			userName = L"Уважаемый студент";
		}

		// Получаем текущую дату и время
		time_t now = time(0);
		struct tm timeInfo;

#ifdef _WIN32
		localtime_s(&timeInfo, &now);
#else
		localtime_r(&now, &timeInfo);
#endif

		wstringstream dateStream;
		dateStream << setfill(L'0')
			<< 1900 + timeInfo.tm_year << L"-"
			<< setw(2) << 1 + timeInfo.tm_mon << L"-"
			<< setw(2) << timeInfo.tm_mday;
		wstring currentDate = dateStream.str();

		// Генерируем случайное число
		srand(time(nullptr));
		int randomNum = rand() % 10000 + 1;

		// Формируем имя файла (только дата + случайное число)
		wstring filename = L"certificate_" + currentDate + L"_" + to_wstring(randomNum) + L".txt";

		// Открываем файл для записи в UTF-8 с BOM (для Windows)
		ofstream file(WstringToUtf8(filename));

		if (!file.is_open()) {
			wcout << L"Ошибка создания файла сертификата!" << endl;
			return;
		}

		// Записываем BOM для UTF-8
		unsigned char bom[] = { 0xEF, 0xBB, 0xBF };
		file.write(reinterpret_cast<char*>(bom), 3);

		// Записываем сертификат в файл
		string utf8Separator = WstringToUtf8(L"========================================\n");
		string utf8Title = WstringToUtf8(L"        СЕРТИФИКАТ ОБ ОКОНЧАНИИ\n");
		string utf8Confirm = WstringToUtf8(L"Настоящим подтверждается, что\n");
		string utf8User = WstringToUtf8(L"        " + userName + L"\n");
		string utf8Completed = WstringToUtf8(L"успешно завершил(а) курс:\n");
		string utf8CourseName = WstringToUtf8(L"        \"" + name + L"\"\n");
		string utf8Date = WstringToUtf8(L"Дата выдачи: " + currentDate + L"\n");
		string utf8Progress = WstringToUtf8(L"Прогресс: 100%\n");
		string utf8Signature = WstringToUtf8(L"      Подпись: Директор курсов\n");
		string utf8CertNumber = WstringToUtf8(L"Номер сертификата: " + to_wstring(randomNum) + L"\n");

		file << utf8Separator;
		file << utf8Title;
		file << utf8Separator;
		file << utf8Confirm;
		file << utf8User;
		file << utf8Completed;
		file << utf8CourseName;
		file << utf8Date;
		file << utf8Progress;
		file << utf8CertNumber;
		file << utf8Separator;
		file << utf8Signature;
		file << utf8Separator;

		file.close();

		// Выводим в консоль
		wcout << L"\n========================================" << endl;
		wcout << L"        СЕРТИФИКАТ ОБ ОКОНЧАНИИ" << endl;
		wcout << L"========================================" << endl;
		wcout << L"Настоящим подтверждается, что" << endl;
		wcout << L"        " << userName << endl;
		wcout << L"успешно завершил(а) курс:" << endl;
		wcout << L"        \"" << name << L"\"" << endl;
		wcout << L"Дата выдачи: " << currentDate << endl;
		wcout << L"Номер сертификата: " << randomNum << endl;
		wcout << L"========================================" << endl;
		wcout << L"      Подпись: Директор курсов" << endl;
		wcout << L"========================================" << endl;

		wcout << L"\nСертификат сохранен в файл: " << filename << endl;
	}

	string WstringToUtf8(const wstring& wstr) {
		if (wstr.empty()) return "";
		int len = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, NULL, 0, NULL, NULL);
		if (len <= 0) return "";
		char* buffer = new char[len];
		WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, buffer, len, NULL, NULL);
		string result(buffer);
		delete[] buffer;
		return result;
	}

	// Показать все отзывы
	void showReviews() {
		wcout << L"\n=== ОТЗЫВЫ О КУРСЕ: " << name << L" ===" << endl;
		wcout << L"Средняя оценка: ";

		if (averageRating > 0) {
			wcout << fixed << setprecision(1) << averageRating << L" / 5" << endl;
		}
		else {
			wcout << L"Нет отзывов" << endl;
		}

		wcout << L"------------------------" << endl;

		if (reviews.empty()) {
			wcout << L"Отзывов пока нет. Будьте первым!" << endl;
		}
		else {
			for (int i = 0; i < reviews.size(); i++) {
				wcout << i + 1 << L". Оценка: " << reviews[i].second << L"/5" << endl;
				wcout << L"   Отзыв: " << reviews[i].first << endl;
				wcout << L"------------------------" << endl;
			}
		}
	}

	// Получить среднюю оценку
	double getAverageRating() {
		return averageRating;
	}

	// Показать список всех блоков
	void showBlocksList() {
		wcout << L"\n=== СПИСОК БЛОКОВ КУРСА: " << name << L" ===" << endl;
		wcout << L"Прогресс курса: " << getCompletionPercentage() << L"%" << endl;
		wcout << L"Средняя оценка: ";
		if (averageRating > 0) {
			wcout << fixed << setprecision(1) << averageRating << L" / 5";
		}
		else {
			wcout << L"Нет оценок";
		}
		wcout << endl;
		wcout << L"------------------------" << endl;

		for (int i = 0; i < blocks.size(); i++) {
			wcout << i + 1 << L". " << blocks[i]->getName();
			if (blocks[i]->isFullyCompleted()) {
				wcout << L" [ПРОЙДЕН]";
			}
			wcout << endl;
		}
	}

	// Метод для получения всех блоков курса (добавить в класс Course)
	vector<Block*> getAllBlocks() { return blocks; }
};

class CourseManager {
private:
	vector<Course*> courses;
	int currentCourseIndex;

public:
	CourseManager() : currentCourseIndex(0) {}
	~CourseManager() {
		// Сохраняем данные в базу данных перед закрытием
		saveToDatabase();

		// Очищаем память
		for (Course* course : courses) {
			delete course;
		}
		courses.clear();
	}


	void init() {
		// Проверяем существование файла базы данных
		ifstream dbFile("task2.db");
		bool dbExists = dbFile.good();
		dbFile.close();

		if (!dbExists) {
			// Базы данных нет - создаем и наполняем тестовыми данными
			wcout << L"База данных не найдена. Создаем новую БД с тестовым курсом..." << endl;

			sqlite3* db;
			char* errMsg = 0;

			// Открываем или создаем БД
			int rc = sqlite3_open("task2.db", &db);
			if (rc) {
				wcout << L"Ошибка открытия БД: " << sqlite3_errmsg(db) << endl;
				return;
			}

			// Устанавливаем кодировку UTF-8
			sqlite3_exec(db, "PRAGMA encoding = 'UTF-8';", 0, 0, &errMsg);

			// ========== СОЗДАНИЕ ТАБЛИЦ ==========

			// Таблица курсов
			string sqlCourses =
				"CREATE TABLE IF NOT EXISTS Курсы ("
				"id_курса INTEGER PRIMARY KEY AUTOINCREMENT, "
				"название TEXT NOT NULL);";

			// Таблица блоков
			string sqlBlocks =
				"CREATE TABLE IF NOT EXISTS Блоки ("
				"id_блока INTEGER PRIMARY KEY AUTOINCREMENT, "
				"id_курса INTEGER, "
				"порядковый_номер INTEGER, "
				"название_блока TEXT, "
				"FOREIGN KEY(id_курса) REFERENCES Курсы(id_курса));";

			// Таблица прогресса блоков
			string sqlBlockProgress =
				"CREATE TABLE IF NOT EXISTS Блок_прогресс ("
				"id_блока INTEGER PRIMARY KEY, "
				"просмотрен_ли_вебинар INTEGER DEFAULT 0, "     
				"просмотрен_ли_видео INTEGER DEFAULT 0, "
				"прочитан_ли_текст INTEGER DEFAULT 0, "
				"сделаны_ли_все_задания INTEGER DEFAULT 0, "
				"FOREIGN KEY(id_блока) REFERENCES Блоки(id_блока));";

			// Таблица вебинаров/лекций
			string sqlWebinars =
				"CREATE TABLE IF NOT EXISTS Вебинары ("
				"id_курса INTEGER, "
				"id_блока INTEGER, "
				"ссылка TEXT, "
				"FOREIGN KEY(id_курса) REFERENCES Курсы(id_курса), "
				"FOREIGN KEY(id_блока) REFERENCES Блоки(id_блока));";

			// Таблица текстов
			string sqlTexts =
				"CREATE TABLE IF NOT EXISTS Текст ("
				"id_курса INTEGER, "
				"id_блока INTEGER, "
				"текст TEXT, "
				"FOREIGN KEY(id_курса) REFERENCES Курсы(id_курса), "
				"FOREIGN KEY(id_блока) REFERENCES Блоки(id_блока));";

			// Таблица заданий
			string sqlAssignments =
				"CREATE TABLE IF NOT EXISTS Задание ("
				"id_курса INTEGER, "
				"id_блока INTEGER, "
				"порядковый_номер INTEGER, "
				"вопрос TEXT, "
				"ответы TEXT, "
				"правильный_ответ INTEGER, "
				"FOREIGN KEY(id_курса) REFERENCES Курсы(id_курса), "
				"FOREIGN KEY(id_блока) REFERENCES Блоки(id_блока));";

			// Таблица прогресса заданий
			string sqlAssignmentProgress =
				"CREATE TABLE IF NOT EXISTS Задание_прогресс ("
				"id_курса INTEGER, "
				"id_блока INTEGER, "
				"порядковый_номер INTEGER, "
				"флаг_прогресса INTEGER DEFAULT 0, "
				"FOREIGN KEY(id_курса) REFERENCES Курсы(id_курса), "
				"FOREIGN KEY(id_блока) REFERENCES Блоки(id_блока));";

			// Таблица отзывов (должна быть создана)
			string sqlReviews =
				"CREATE TABLE IF NOT EXISTS Отзывы ("
				"id_отзыва INTEGER PRIMARY KEY AUTOINCREMENT, "
				"id_курса INTEGER, "
				"оценка INTEGER, "
				"текст TEXT, "
				"дата TEXT, "
				"FOREIGN KEY(id_курса) REFERENCES Курсы(id_курса));";
			sqlite3_exec(db, sqlReviews.c_str(), 0, 0, &errMsg);

			// Выполняем создание таблиц
			sqlite3_exec(db, sqlCourses.c_str(), 0, 0, &errMsg);
			sqlite3_exec(db, sqlBlocks.c_str(), 0, 0, &errMsg);
			sqlite3_exec(db, sqlBlockProgress.c_str(), 0, 0, &errMsg);
			sqlite3_exec(db, sqlWebinars.c_str(), 0, 0, &errMsg);
			sqlite3_exec(db, sqlTexts.c_str(), 0, 0, &errMsg);
			sqlite3_exec(db, sqlAssignments.c_str(), 0, 0, &errMsg);
			sqlite3_exec(db, sqlAssignmentProgress.c_str(), 0, 0, &errMsg);

			// ========== ЗАПОЛНЕНИЕ ТЕСТОВЫМИ ДАННЫМИ ==========

// Вставляем курс 1: Основы программирования
			string insertCourse1 = "INSERT INTO Курсы (id_курса, название) VALUES (1, '" +
				escapeSqlString(WstringToUtf8(L"Основы программирования")) + "');";
			sqlite3_exec(db, insertCourse1.c_str(), 0, 0, &errMsg);

			// Вставляем курс 2: Продвинутое программирование
			string insertCourse2 = "INSERT INTO Курсы (id_курса, название) VALUES (2, '" +
				escapeSqlString(WstringToUtf8(L"Продвинутое программирование")) + "');";
			sqlite3_exec(db, insertCourse2.c_str(), 0, 0, &errMsg);

			// ========== БЛОКИ ДЛЯ КУРСА 1 ==========
			string insertBlocksCourse1 =
				"INSERT INTO Блоки (id_блока, id_курса, порядковый_номер, название_блока) VALUES "
				"(1, 1, 1, '" + escapeSqlString(WstringToUtf8(L"Введение в программирование")) + "'), "
				"(2, 1, 2, '" + escapeSqlString(WstringToUtf8(L"Условия и циклы")) + "');";
			sqlite3_exec(db, insertBlocksCourse1.c_str(), 0, 0, &errMsg);

			// ========== БЛОКИ ДЛЯ КУРСА 2 ==========
			string insertBlocksCourse2 =
				"INSERT INTO Блоки (id_блока, id_курса, порядковый_номер, название_блока) VALUES "
				"(3, 2, 1, '" + escapeSqlString(WstringToUtf8(L"Объектно-ориентированное программирование")) + "'), "
				"(4, 2, 2, '" + escapeSqlString(WstringToUtf8(L"Паттерны проектирования")) + "');";
			sqlite3_exec(db, insertBlocksCourse2.c_str(), 0, 0, &errMsg);

			// ========== ПРОГРЕСС БЛОКОВ ==========
			string insertBlockProgress =
				"INSERT INTO Блок_прогресс (id_блока, просмотрен_ли_вебинар, просмотрен_ли_видео, прочитан_ли_текст, сделаны_ли_все_задания) VALUES "
				"(1, 0, 0, 0, 0), "
				"(2, 0, 0, 0, 0), "
				"(3, 0, 0, 0, 0), "
				"(4, 0, 0, 0, 0);";
			sqlite3_exec(db, insertBlockProgress.c_str(), 0, 0, &errMsg);

			// ========== ВЕБИНАРЫ ДЛЯ ВСЕХ БЛОКОВ ==========
			string insertWebinars =
				"INSERT INTO Вебинары (id_курса, id_блока, ссылка) VALUES "
				"(1, 1, '" + escapeSqlString(WstringToUtf8(L"https://zoom.us/webinar/intro")) + "'), "
				"(1, 2, '" + escapeSqlString(WstringToUtf8(L"https://zoom.us/webinar/loops")) + "'), "
				"(2, 3, '" + escapeSqlString(WstringToUtf8(L"https://zoom.us/webinar/oop")) + "'), "
				"(2, 4, '" + escapeSqlString(WstringToUtf8(L"https://zoom.us/webinar/patterns")) + "');";
			sqlite3_exec(db, insertWebinars.c_str(), 0, 0, &errMsg);

			// ========== ВИДЕО-ЛЕКЦИИ ДЛЯ ВСЕХ БЛОКОВ ==========
			string insertVideos =
				"INSERT INTO Вебинары (id_курса, id_блока, ссылка) VALUES "
				"(1, 1, '" + escapeSqlString(WstringToUtf8(L"https://youtube.com/watch?v=programming_intro")) + "'), "
				"(1, 2, '" + escapeSqlString(WstringToUtf8(L"https://youtube.com/watch?v=conditions_loops")) + "'), "
				"(2, 3, '" + escapeSqlString(WstringToUtf8(L"https://youtube.com/watch?v=oop_basics")) + "'), "
				"(2, 4, '" + escapeSqlString(WstringToUtf8(L"https://youtube.com/watch?v=design_patterns")) + "');";
			sqlite3_exec(db, insertVideos.c_str(), 0, 0, &errMsg);

			// ========== ТЕКСТЫ ДЛЯ ВСЕХ БЛОКОВ ==========
			string insertTexts =
				"INSERT INTO Текст (id_курса, id_блока, текст) VALUES "
				"(1, 1, '" + escapeSqlString(WstringToUtf8(L"Программирование - это процесс создания компьютерных программ. Основные понятия: алгоритм - последовательность действий для решения задачи; переменная - именованная область памяти для хранения данных; цикл - многократное выполнение блока кода.")) + "'), "
				"(1, 2, '" + escapeSqlString(WstringToUtf8(L"Условный оператор if позволяет выполнять код в зависимости от условия. Цикл for используется когда известно количество повторений. Цикл while выполняется пока условие истинно.")) + "'), "
				"(2, 3, '" + escapeSqlString(WstringToUtf8(L"ООП основано на классах и объектах. Инкапсуляция скрывает внутреннее состояние. Наследование позволяет создавать классы на основе существующих. Полиморфизм позволяет использовать объекты разных классов через единый интерфейс.")) + "'), "
				"(2, 4, '" + escapeSqlString(WstringToUtf8(L"Паттерны проектирования - типовые решения. Singleton создает единственный экземпляр класса. Factory создает объекты без указания конкретного класса. Observer оповещает объекты об изменениях. Strategy определяет семейство алгоритмов.")) + "');";
			sqlite3_exec(db, insertTexts.c_str(), 0, 0, &errMsg);

			// ========== ТЕСТЫ ДЛЯ КУРСА 1 ==========
			string insertAssignments1 =
				"INSERT INTO Задание (id_курса, id_блока, порядковый_номер, вопрос, ответы, правильный_ответ) VALUES "
				"(1, 1, 1, '" + escapeSqlString(WstringToUtf8(L"Что такое алгоритм?")) + "', '" + escapeSqlString(WstringToUtf8(L"Последовательность действий для решения задачи;Хранилище данных;Цикл;Переменная")) + "', 0), "
				"(1, 1, 2, '" + escapeSqlString(WstringToUtf8(L"Что такое переменная?")) + "', '" + escapeSqlString(WstringToUtf8(L"Именованная область памяти для хранения данных;Функция;Массив;Цикл")) + "', 0), "
				"(1, 2, 1, '" + escapeSqlString(WstringToUtf8(L"Какой оператор используется для условия?")) + "', '" + escapeSqlString(WstringToUtf8(L"if;for;while;switch")) + "', 0), "
				"(1, 2, 2, '" + escapeSqlString(WstringToUtf8(L"Какой цикл используется, когда известно количество повторений?")) + "', '" + escapeSqlString(WstringToUtf8(L"for;while;do-while;if")) + "', 0);";
			sqlite3_exec(db, insertAssignments1.c_str(), 0, 0, &errMsg);

			// ========== ТЕСТЫ ДЛЯ КУРСА 2 ==========
			string insertAssignments2 =
				"INSERT INTO Задание (id_курса, id_блока, порядковый_номер, вопрос, ответы, правильный_ответ) VALUES "
				"(2, 3, 1, '" + escapeSqlString(WstringToUtf8(L"Что такое инкапсуляция?")) + "', '" + escapeSqlString(WstringToUtf8(L"Сокрытие данных и объединение их с методами;Наследование;Полиморфизм;Абстракция")) + "', 0), "
				"(2, 3, 2, '" + escapeSqlString(WstringToUtf8(L"Что такое наследование?")) + "', '" + escapeSqlString(WstringToUtf8(L"Создание нового класса на основе существующего;Сокрытие данных;Один интерфейс - много реализаций;Объединение данных")) + "', 0), "
				"(2, 4, 1, '" + escapeSqlString(WstringToUtf8(L"Какой паттерн создает единственный экземпляр класса?")) + "', '" + escapeSqlString(WstringToUtf8(L"Singleton;Factory;Observer;Strategy")) + "', 0), "
				"(2, 4, 2, '" + escapeSqlString(WstringToUtf8(L"Какой паттерн оповещает объекты об изменениях?")) + "', '" + escapeSqlString(WstringToUtf8(L"Observer;Singleton;Factory;Strategy")) + "', 0);";
			sqlite3_exec(db, insertAssignments2.c_str(), 0, 0, &errMsg);

			// ========== ПРОГРЕСС ЗАДАНИЙ ==========
			string insertAssignmentProgress =
				"INSERT INTO Задание_прогресс (id_курса, id_блока, порядковый_номер, флаг_прогресса) VALUES "
				"(1, 1, 1, 0), "
				"(1, 1, 2, 0), "
				"(1, 2, 1, 0), "
				"(1, 2, 2, 0), "
				"(2, 3, 1, 0), "
				"(2, 3, 2, 0), "
				"(2, 4, 1, 0), "
				"(2, 4, 2, 0);";
			sqlite3_exec(db, insertAssignmentProgress.c_str(), 0, 0, &errMsg);

			sqlite3_close(db);

			wcout << L"База данных создана и заполнена тестовыми данными (2 курса по 2 блока каждый)!" << endl;

			// Загружаем из БД в объекты
			loadFromDatabase();
		}
		else {
			// База данных существует - загружаем из БД
			wcout << L"Загрузка данных из базы данных..." << endl;
			loadFromDatabase();
		}
	}

	void loadFromDatabase() {
		sqlite3* db;
		sqlite3_open("task2.db", &db);

		sqlite3_exec(db, "PRAGMA encoding = 'UTF-8';", 0, 0, 0);
		sqlite3_stmt* stmt;

		// 1. Загружаем курсы
		string sqlCourses = "SELECT id_курса, название FROM Курсы;";
		sqlite3_prepare_v2(db, sqlCourses.c_str(), -1, &stmt, 0);

		map<int, Course*> courseMap;  // <-- СОЗДАЕМ courseMap

		while (sqlite3_step(stmt) == SQLITE_ROW) {
			int courseId = sqlite3_column_int(stmt, 0);
			const unsigned char* courseName = sqlite3_column_text(stmt, 1);

			wstring wCourseName = Utf8ToWstring(reinterpret_cast<const char*>(courseName));
			Course* course = new Course(wCourseName);
			courseMap[courseId] = course;
			addCourse(course);
		}
		sqlite3_finalize(stmt);

		// 2. Загружаем блоки
		string sqlBlocks = "SELECT id_блока, id_курса, порядковый_номер, название_блока FROM Блоки ORDER BY порядковый_номер;";
		sqlite3_prepare_v2(db, sqlBlocks.c_str(), -1, &stmt, 0);

		map<int, Block*> blockMap;  // <-- СОЗДАЕМ blockMap

		while (sqlite3_step(stmt) == SQLITE_ROW) {
			int blockId = sqlite3_column_int(stmt, 0);
			int courseId = sqlite3_column_int(stmt, 1);
			const unsigned char* blockName = sqlite3_column_text(stmt, 3);

			wstring wBlockName = Utf8ToWstring(reinterpret_cast<const char*>(blockName));
			Block* block = new Block(wBlockName);
			blockMap[blockId] = block;  // <-- ЗАПОЛНЯЕМ blockMap

			if (courseMap.find(courseId) != courseMap.end()) {
				courseMap[courseId]->addBlock(block);
			}
		}
		sqlite3_finalize(stmt);

		// 3. Загружаем прогресс блоков (ТЕПЕРЬ blockMap УЖЕ ЕСТЬ)
		string sqlBlockProgress = "SELECT id_блока, просмотрен_ли_вебинар, просмотрен_ли_видео, прочитан_ли_текст, сделаны_ли_все_задания FROM Блок_прогресс;";
		sqlite3_prepare_v2(db, sqlBlockProgress.c_str(), -1, &stmt, 0);

		while (sqlite3_step(stmt) == SQLITE_ROW) {
			int blockId = sqlite3_column_int(stmt, 0);
			bool webinarWatched = sqlite3_column_int(stmt, 1) == 1;
			bool videoWatched = sqlite3_column_int(stmt, 2) == 1;
			bool textRead = sqlite3_column_int(stmt, 3) == 1;
			bool assignmentCompleted = sqlite3_column_int(stmt, 4) == 1;

			// ИСПОЛЬЗУЕМ blockMap ДЛЯ ПОИСКА БЛОКА
			if (blockMap.find(blockId) != blockMap.end()) {
				Block* block = blockMap[blockId];
				block->setWebinarWatched(webinarWatched);
				block->setVideoWatched(videoWatched);
				block->setTextRead(textRead);
				block->setAssignmentCompleted(assignmentCompleted);
			}
		}
		sqlite3_finalize(stmt);

		// 4. Загружаем тексты
		string sqlTexts = "SELECT id_блока, текст FROM Текст;";
		sqlite3_prepare_v2(db, sqlTexts.c_str(), -1, &stmt, 0);

		while (sqlite3_step(stmt) == SQLITE_ROW) {
			int blockId = sqlite3_column_int(stmt, 0);
			const unsigned char* content = sqlite3_column_text(stmt, 1);

			if (blockMap.find(blockId) != blockMap.end()) {
				wstring wContent = Utf8ToWstring(reinterpret_cast<const char*>(content));
				Text* text = new Text(wContent);
				blockMap[blockId]->setText(text);
			}
		}
		sqlite3_finalize(stmt);

		// 5. Загружаем вебинары
		string sqlWebinars = "SELECT id_блока, ссылка FROM Вебинары;";
		sqlite3_prepare_v2(db, sqlWebinars.c_str(), -1, &stmt, 0);

		while (sqlite3_step(stmt) == SQLITE_ROW) {
			int blockId = sqlite3_column_int(stmt, 0);
			const unsigned char* link = sqlite3_column_text(stmt, 1);

			if (blockMap.find(blockId) != blockMap.end()) {
				wstring wLink = Utf8ToWstring(reinterpret_cast<const char*>(link));
				Webinar* webinar = new Webinar(wLink);
				blockMap[blockId]->setWebinar(webinar);
			}
		}
		sqlite3_finalize(stmt);

		// 6. Загружаем задания
		string sqlAssignments = "SELECT id_блока, порядковый_номер, вопрос, ответы, правильный_ответ FROM Задание ORDER BY порядковый_номер;";
		sqlite3_prepare_v2(db, sqlAssignments.c_str(), -1, &stmt, 0);

		map<int, vector<wstring>> questionsMap;
		map<int, vector<vector<wstring>>> answersMap;
		map<int, vector<int>> correctMap;

		while (sqlite3_step(stmt) == SQLITE_ROW) {
			int blockId = sqlite3_column_int(stmt, 0);
			const unsigned char* question = sqlite3_column_text(stmt, 2);
			const unsigned char* answers = sqlite3_column_text(stmt, 3);
			int correct = sqlite3_column_int(stmt, 4);

			wstring wQuestion = Utf8ToWstring(reinterpret_cast<const char*>(question));
			questionsMap[blockId].push_back(wQuestion);

			string answersStr = reinterpret_cast<const char*>(answers);
			vector<wstring> answerList;
			stringstream ss(answersStr);
			string answer;
			while (getline(ss, answer, ';')) {
				answerList.push_back(Utf8ToWstring(answer));
			}
			answersMap[blockId].push_back(answerList);
			correctMap[blockId].push_back(correct);
		}
		sqlite3_finalize(stmt);

		// Создаем задания для блоков
		for (const auto& [blockId, questions] : questionsMap) {
			if (blockMap.find(blockId) != blockMap.end()) {
				Assignment* assignment = new Assignment(
					questionsMap[blockId],
					answersMap[blockId],
					correctMap[blockId]
				);
				blockMap[blockId]->setAssignment(assignment);
			}
		}

		// 7. Загружаем прогресс заданий
		string sqlAssignmentProgress = "SELECT id_блока, порядковый_номер, флаг_прогресса FROM Задание_прогресс;";
		sqlite3_prepare_v2(db, sqlAssignmentProgress.c_str(), -1, &stmt, 0);

		while (sqlite3_step(stmt) == SQLITE_ROW) {
			int blockId = sqlite3_column_int(stmt, 0);
			int questionNum = sqlite3_column_int(stmt, 1);
			bool completed = sqlite3_column_int(stmt, 2) == 1;

			if (blockMap.find(blockId) != blockMap.end()) {
				blockMap[blockId]->syncAssignmentProgress(questionNum - 1, completed);
			}
		}
		sqlite3_finalize(stmt);

		// ========== ЗАГРУЖАЕМ ОТЗЫВЫ ==========
		string sqlReviews = "SELECT id_курса, оценка, текст FROM Отзывы;";
		sqlite3_prepare_v2(db, sqlReviews.c_str(), -1, &stmt, 0);

		while (sqlite3_step(stmt) == SQLITE_ROW) {
			int courseId = sqlite3_column_int(stmt, 0);
			int rating = sqlite3_column_int(stmt, 1);
			const unsigned char* reviewText = sqlite3_column_text(stmt, 2);

			wstring wReviewText = Utf8ToWstring(reinterpret_cast<const char*>(reviewText));

			if (courseMap.find(courseId) != courseMap.end()) {
				courseMap[courseId]->addReviewFromDB(wReviewText, rating);
			}
		}
		sqlite3_finalize(stmt);

		sqlite3_close(db);

		wcout << L"Данные успешно загружены из базы данных!" << endl;
	}

	// Вспомогательная функция для экранирования строк SQL
	string escapeSqlString(const string& str) {
		string result;
		for (char c : str) {
			if (c == '\'') result += "''";
			else result += c;
		}
		return result;
	}

	// Конвертация wstring в UTF-8
	string WstringToUtf8(const wstring& wstr) {
		if (wstr.empty()) return "";
		int len = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, NULL, 0, NULL, NULL);
		char* buffer = new char[len];
		WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, buffer, len, NULL, NULL);
		string result(buffer);
		delete[] buffer;
		return result;
	}

	// Конвертация UTF-8 в wstring (из const char*)
	wstring Utf8ToWstring(const char* utf8str) {
		if (!utf8str) return L"";
		int len = MultiByteToWideChar(CP_UTF8, 0, utf8str, -1, NULL, 0);
		wchar_t* wstr = new wchar_t[len];
		MultiByteToWideChar(CP_UTF8, 0, utf8str, -1, wstr, len);
		wstring result(wstr);
		delete[] wstr;
		return result;
	}

	// Конвертация UTF-8 в wstring (из string)
	wstring Utf8ToWstring(const string& utf8str) {
		if (utf8str.empty()) return L"";
		return Utf8ToWstring(utf8str.c_str());
	}

	void saveToDatabase() {
		sqlite3* db;
		sqlite3_open("task2.db", &db);

		// Устанавливаем кодировку UTF-8
		sqlite3_exec(db, "PRAGMA encoding = 'UTF-8';", 0, 0, 0);

		char* errMsg = 0;

		// Очищаем существующие данные о прогрессе и отзывах
		string clearProgress =
			"DELETE FROM Блок_прогресс;"
			"DELETE FROM Задание_прогресс;"
			"DELETE FROM Отзывы;";  // ДОБАВИТЬ ОЧИСТКУ ОТЗЫВОВ
		sqlite3_exec(db, clearProgress.c_str(), 0, 0, &errMsg);

		// Сохраняем прогресс каждого курса
		for (Course* course : courses) {
			// Находим id курса в БД (по названию)
			string findCourseSql = "SELECT id_курса FROM Курсы WHERE название = '" +
				escapeSqlString(WstringToUtf8(course->getName())) + "';";

			sqlite3_stmt* stmt;
			int courseId = -1;

			sqlite3_prepare_v2(db, findCourseSql.c_str(), -1, &stmt, 0);
			if (sqlite3_step(stmt) == SQLITE_ROW) {
				courseId = sqlite3_column_int(stmt, 0);
			}
			sqlite3_finalize(stmt);

			if (courseId == -1) continue;

			// ========== СОХРАНЯЕМ ОТЗЫВЫ ==========
			vector<pair<wstring, int>> reviews = course->getReviews();
			for (const auto& review : reviews) {
				string insertReview =
					"INSERT INTO Отзывы (id_курса, оценка, текст, дата) VALUES (" +
					to_string(courseId) + ", " +
					to_string(review.second) + ", '" +
					escapeSqlString(WstringToUtf8(review.first)) + "', datetime('now'));";
				sqlite3_exec(db, insertReview.c_str(), 0, 0, &errMsg);
			}

			// Сохраняем прогресс блоков
			vector<Block*> blocks = course->getAllBlocks();
			for (int i = 0; i < blocks.size(); i++) {
				Block* block = blocks[i];

				// Находим id блока
				string findBlockSql = "SELECT id_блока FROM Блоки WHERE id_курса = " +
					to_string(courseId) + " AND порядковый_номер = " + to_string(i + 1) + ";";

				int blockId = -1;
				sqlite3_prepare_v2(db, findBlockSql.c_str(), -1, &stmt, 0);
				if (sqlite3_step(stmt) == SQLITE_ROW) {
					blockId = sqlite3_column_int(stmt, 0);
				}
				sqlite3_finalize(stmt);

				if (blockId == -1) continue;

				// Обновляем прогресс блока
				string updateBlockProgress =
					"INSERT OR REPLACE INTO Блок_прогресс (id_блока, просмотрен_ли_вебинар, просмотрен_ли_видео, прочитан_ли_текст, сделаны_ли_все_задания) VALUES (" +
					to_string(blockId) + ", " +
					to_string(block->getIsWebinarWatched() ? 1 : 0) + ", " +
					to_string(block->getIsVideoWatched() ? 1 : 0) + ", " +
					to_string(block->getIsTextRead() ? 1 : 0) + ", " +
					to_string(block->getIsAssignmentCompleted() ? 1 : 0) + ");";
				sqlite3_exec(db, updateBlockProgress.c_str(), 0, 0, &errMsg);

				// Сохраняем прогресс заданий
				Assignment* assignment = block->getAssignment();
				if (assignment != nullptr) {
					for (int j = 0; j < assignment->getQuestionsCount(); j++) {
						string updateQuestionProgress =
							"INSERT OR REPLACE INTO Задание_прогресс (id_курса, id_блока, порядковый_номер, флаг_прогресса) VALUES (" +
							to_string(courseId) + ", " +
							to_string(blockId) + ", " +
							to_string(j + 1) + ", " +
							to_string(assignment->isQuestionCompleted(j) ? 1 : 0) + ");";
						sqlite3_exec(db, updateQuestionProgress.c_str(), 0, 0, &errMsg);
					}
				}
			}
		}

		sqlite3_close(db);
		wcout << L"Прогресс и отзывы сохранены в базу данных!" << endl;
	}

	void addCourse(Course* course) {
		if (course != nullptr) {
			courses.push_back(course);
		}
	}

	void selectCourse() {

		while (true) {
			system("cls");
			wcout << L"\n=== ДОСТУПНЫЕ КУРСЫ ===" << endl;

			if (courses.empty()) {
				wcout << L"Нет доступных курсов!" << endl;
				return;
			}

			for (int i = 0; i < courses.size(); i++) {
				wcout << i + 1 << L". Курс " << i + 1 << endl;
			}
			wcout << L"0. Выход" << endl;
			wcout << L"Выберите курс: ";

			int choice;
			secure_cin_int(&choice);
			//wcin >> ;

			if (choice == 0) {
				wcout << L"До свидания!" << endl;
				break;
			}

			if (choice >= 1 && choice <= courses.size()) {
				currentCourseIndex = choice - 1;
				run();
			}
			else {
				wcout << L"Неверный выбор! Попробуйте снова." << endl;
			}
		}
	}

	void run() {
		Course* currentCourse = courses[currentCourseIndex];

		while (true) {
			system("cls");
			wcout << L"\n=== ТЕКУЩИЙ КУРС: " << currentCourse->getName() << L" ===" << endl;

			// Показываем все блоки сразу
			currentCourse->showBlocksList();

			wcout << L"\n1. Выбрать блок для открытия" << endl;
			wcout << L"2. Получить сертификат" << endl;
			wcout << L"3. Оставить отзыв" << endl;
			wcout << L"4. Посмотреть отзывы" << endl;
			wcout << L"0. Выйти из курса" << endl;
			wcout << L"Ваш выбор: ";

			int choice;
			secure_cin_int(&choice);

			if (choice == 0) {
				break;
			}
			else if (choice == 1) {
				wcout << L"\nВведите номер блока для открытия: ";
				int blockNum;
				secure_cin_int(&blockNum);

				if (blockNum >= 1 && blockNum <= currentCourse->getBlocksCount()) {
					currentCourse->openBlock(blockNum - 1);
				}
				else {
					wcout << L"Неверный выбор!" << endl;
				}
			}
			else if (choice == 2) {
				currentCourse->generateCertificate();
				wcout << L"\nНажмите любую клавишу для продолжения..." << endl;
				_getch();
			}
			else if (choice == 3) {
				currentCourse->leaveReview();
				wcout << L"\nНажмите любую клавишу для продолжения..." << endl;
				_getch();
			}
			else if (choice == 4) {
				currentCourse->showReviews();
				wcout << L"\nНажмите любую клавишу для продолжения..." << endl;
				_getch();
			}
			else {
				wcout << L"Неверный выбор!" << endl;
			}
		}
	}
};

void task2() {

	CourseManager manager;
	manager.init();

	// Запускаем выбор курса
	manager.selectCourse();
	//курсы
//айди   курс_гнахвание
//
//блок
//айди_блок айди_курс порядковый_номре название_блок
//
//блок_прогресс
//айди_блок просмотрен_ли_видео прочитан_ли_текст сделаны_ли_все_задания
//
//вебинары\лекции
//айди_курс айди_блок ссылка
//
//текст
//айди_курс айди_блок текст
//
//задание
//айди_курс айди_блок  порядковый_номер вопрос ответы правильный_ответ
//
//задание_прогресс
//айди_курс айди_блок  порядковый_номер  флаги_прогресса на вопросы
}






class Station {
private:
	int id;

	wstring name;                           // Имя станции
	wstring color;                          // Цвет ветки метро
	Station* nextStation;                   // Указатель на следующую станцию
	int nextTravelTime;                     // Время в пути до следующей станции (в минутах)
	Station* prevStation;                   // Указатель на предыдущую станцию
	int prevTravelTime;                     // Время в пути до предыдущей станции (в минутах)

	bool isClosed;   // true - станция закрыта (авария/ремонт)


	// Структура для хранения перехода: цвет ветки -> (указатель на станцию, время перехода)
	vector<pair<wstring, pair<Station*, int>>> transfers;

public:
	// Измените конструктор, добавив id в список инициализации:
	Station(wstring name_, wstring color_, int id_)
		: name(name_), color(color_), id(id_),
		nextStation(nullptr), nextTravelTime(0),
		prevStation(nullptr), prevTravelTime(0),
		isClosed(false)
	{
		// transfers инициализируется автоматически
	}
	// Деструктор
	~Station() {
		wcout << L"удален" << endl;
		// Указатели nextStation и prevStation не удаляются,
		// так как они принадлежат другим объектам и могут быть удалены вне этого класса.
		// Указатели в векторе transfers также не удаляются (чужие станции).
		// При необходимости можно добавить отладочный вывод:
		// wcout << L"Станция " << name << L" удалена" << endl;
	}

	wstring getName() {
		return name;
	}
	wstring getColor() {
		return color;
	}
	int getId() const {
		return id;
	}

	pair<Station*, int> getNextStation() {
		return { nextStation, nextTravelTime };
	}
	pair<Station*, int> getPrevStation() {
		return { prevStation, prevTravelTime };
	}
	pair<Station*, int> getTransferStation(wstring targetColor) {
		for (const auto& transfer : transfers) {
			if (transfer.first == targetColor) {
				return transfer.second;
			}
		}
		return { nullptr, 0 };
	}

	vector<pair<Station*, int>> getAllNeighbors() const {
		vector<pair<Station*, int>> neighbors;

		if (nextStation != nullptr) {
			neighbors.push_back({ nextStation, nextTravelTime });
		}
		if (prevStation != nullptr) {
			neighbors.push_back({ prevStation, prevTravelTime });
		}
		for (const auto& transfer : transfers) {
			// transfer = {color, {station, time}}
			neighbors.push_back(transfer.second);
		}
		return neighbors;
	}
	int getTravelTimeTo(const Station* neighbor) const {
		if (nextStation == neighbor) return nextTravelTime;
		if (prevStation == neighbor) return prevTravelTime;
		for (const auto& t : transfers) {
			if (t.second.first == neighbor) return t.second.second;
		}
		return 0; // or -1 if not a neighbor
	}


	// Дополнительные методы
	void setNextStation(Station* station, int travelTime) {
		nextStation = station;
		nextTravelTime = travelTime;
	}
	void setPrevStation(Station* station, int travelTime) {
		prevStation = station;
		prevTravelTime = travelTime;
	}
	void addTransfer(wstring transferColor, Station* station, int transferTime) {
		transfers.push_back({ transferColor, {station, transferTime} });
	}
	vector<pair<wstring, pair<Station*, int>>> getAllTransfers() {
		return transfers;
	}

	bool hasTransferToColor(wstring targetColor) {
		for (const auto& transfer : transfers) {
			if (transfer.first == targetColor) {
				return true;
			}
		}
		return false;
	}
	void closeStation() {
		isClosed = true;
	}
	void openStation() {
		isClosed = false;
	}
	bool getIsClosed() const {
		return isClosed;
	}
	bool isTransferStation() const {
		return !transfers.empty();
	}

	// Опционально: операторы сравнения (например, для map/set)
	bool operator==(const Station& other) const {
		return id == other.id;
	}
	bool operator<(const Station& other) const {
		return id < other.id;
	}
};

class Metro {
private:
	vector<Station*> allStations;                // все станции метро
	map<wstring, vector<Station*>> lines;        // цвет ветки -> список станций (в порядке следования)
	map<wstring, int> lineIntervals;             // цвет ветки -> интервал движения поездов (минуты)

public:
	// Конструктор и деструктор
	Metro() {};
	~Metro() {
		clear();
	}

	void init() {
		// ==================== КРАСНАЯ ВЕТКА (8 станций) ====================

		// 1. Создаём станции с уникальными id
		Station* s1 = new Station(L"Сокольники", L"Красная", 1);
		Station* s2 = new Station(L"Красносельская", L"Красная", 2);
		Station* s3 = new Station(L"Комсомольская", L"Красная", 3);
		Station* s4 = new Station(L"Красные Ворота", L"Красная", 4);
		Station* s5 = new Station(L"Чистые пруды", L"Красная", 5);
		Station* s6 = new Station(L"Лубянка", L"Красная", 6);
		Station* s7 = new Station(L"Охотный Ряд", L"Красная", 7);
		Station* s8 = new Station(L"Библиотека имени Ленина", L"Красная", 8);

		// 2. Соединяем станции в линию (туннели в обе стороны)
		// Между 1 и 2: время пути 2 минуты
		s1->setNextStation(s2, 2);
		s2->setPrevStation(s1, 2);

		// Между 2 и 3: время пути 3 минуты
		s2->setNextStation(s3, 3);
		s3->setPrevStation(s2, 3);

		// Между 3 и 4: время пути 2 минуты
		s3->setNextStation(s4, 2);
		s4->setPrevStation(s3, 2);

		// Между 4 и 5: время пути 3 минуты
		s4->setNextStation(s5, 3);
		s5->setPrevStation(s4, 3);

		// Между 5 и 6: время пути 2 минуты
		s5->setNextStation(s6, 2);
		s6->setPrevStation(s5, 2);

		// Между 6 и 7: время пути 2 минуты
		s6->setNextStation(s7, 2);
		s7->setPrevStation(s6, 2);

		// Между 7 и 8: время пути 3 минуты
		s7->setNextStation(s8, 3);
		s8->setPrevStation(s7, 3);

		// 3. Добавляем станции в метро
		addStation(s1);
		addStation(s2);
		addStation(s3);
		addStation(s4);
		addStation(s5);
		addStation(s6);
		addStation(s7);
		addStation(s8);

		// 4. Строим линию (указываем порядок станций)
		vector<Station*> redLineStations = { s1, s2, s3, s4, s5, s6, s7, s8 };
		buildLine(L"Красная", redLineStations);

		// 5. Устанавливаем интервал движения поездов на линии (5 минут)
		setLineInterval(L"Красная", 5);

		// ==================== СИНЯЯ ВЕТКА (8 станций с пересадкой на Красносельской) ====================

		// 1. Создаём станции синей ветки (все названия уникальные)
		Station* b1 = new Station(L"Преображенская площадь", L"Синяя", 10);
		Station* b2 = new Station(L"Электрозаводская", L"Синяя", 11);
		Station* b3 = new Station(L"Бауманская", L"Синяя", 12);
		Station* b4 = new Station(L"Курская", L"Синяя", 13);
		Station* b5 = new Station(L"Таганская", L"Синяя", 14);
		Station* b6 = new Station(L"Пролетарская", L"Синяя", 15);
		Station* b7 = new Station(L"Волгоградский проспект", L"Синяя", 16);

		// 2. Создаём пересадочную станцию на синей ветке (с таким же именем как на красной)
		Station* blueKrasnoselskaya = new Station(L"Красносельская", L"Синяя", 17);

		// 3. Соединяем станции синей ветки в линию
		// b1 - b2: 3 минуты
		b1->setNextStation(b2, 3);
		b2->setPrevStation(b1, 3);

		// b2 - переходная станция: 2 минуты
		b2->setNextStation(blueKrasnoselskaya, 2);
		blueKrasnoselskaya->setPrevStation(b2, 2);

		// переходная станция - b3: 2 минуты
		blueKrasnoselskaya->setNextStation(b3, 2);
		b3->setPrevStation(blueKrasnoselskaya, 2);

		// b3 - b4: 3 минуты
		b3->setNextStation(b4, 3);
		b4->setPrevStation(b3, 3);

		// b4 - b5: 2 минуты
		b4->setNextStation(b5, 2);
		b5->setPrevStation(b4, 2);

		// b5 - b6: 2 минуты
		b5->setNextStation(b6, 2);
		b6->setPrevStation(b5, 2);

		// b6 - b7: 3 минуты
		b6->setNextStation(b7, 3);
		b7->setPrevStation(b6, 3);

		// 4. Добавляем все станции синей ветки в метро
		addStation(b1);
		addStation(b2);
		addStation(b3);
		addStation(b4);
		addStation(b5);
		addStation(b6);
		addStation(b7);
		addStation(blueKrasnoselskaya);

		// 5. Строим синюю линию (с учётом пересадочной станции)
		vector<Station*> blueLineStations = { b1, b2, blueKrasnoselskaya, b3, b4, b5, b6, b7 };
		buildLine(L"Синяя", blueLineStations);

		// 6. Устанавливаем интервал для синей ветки (4 минуты)
		setLineInterval(L"Синяя", 4);

		// 7. СОЗДАЁМ ПЕРЕСАДКУ между красной и синей ветками на станции "Красносельская"
		addTransfer(s2, blueKrasnoselskaya, L"Синяя", 3);


		// ==================== ЗЕЛЁНАЯ ВЕТКА (начинается от Охотный Ряд, 7 станций) ====================

// 1. Находим существующую станцию "Охотный Ряд" на красной ветке для пересадки
		Station* redOkhotnyRyad = findStationByName(L"Охотный Ряд");  // с красной ветки (id=7)

		// 2. Создаём станции зелёной ветки (уникальные названия)
		Station* g1 = new Station(L"Охотный Ряд", L"Зелёная", 20);     // пересадочная станция (начальная)
		Station* g2 = new Station(L"Театральная", L"Зелёная", 21);
		Station* g3 = new Station(L"Тверская", L"Зелёная", 22);
		Station* g4 = new Station(L"Маяковская", L"Зелёная", 23);
		Station* g5 = new Station(L"Белорусская", L"Зелёная", 24);
		Station* g6 = new Station(L"Динамо", L"Зелёная", 25);
		Station* g7 = new Station(L"Аэропорт", L"Зелёная", 26);

		// 3. Соединяем станции зелёной ветки в линию (от Охотный Ряд до Аэропорт)
		// g1 - g2: 2 минуты
		g1->setNextStation(g2, 2);
		g2->setPrevStation(g1, 2);

		// g2 - g3: 2 минуты
		g2->setNextStation(g3, 2);
		g3->setPrevStation(g2, 2);

		// g3 - g4: 3 минуты
		g3->setNextStation(g4, 3);
		g4->setPrevStation(g3, 3);

		// g4 - g5: 2 минуты
		g4->setNextStation(g5, 2);
		g5->setPrevStation(g4, 2);

		// g5 - g6: 3 минуты
		g5->setNextStation(g6, 3);
		g6->setPrevStation(g5, 3);

		// g6 - g7: 2 минуты
		g6->setNextStation(g7, 2);
		g7->setPrevStation(g6, 2);

		// 4. Добавляем все станции зелёной ветки в метро
		addStation(g1);
		addStation(g2);
		addStation(g3);
		addStation(g4);
		addStation(g5);
		addStation(g6);
		addStation(g7);

		// 5. Строим зелёную линию (начиная с Охотный Ряд)
		vector<Station*> greenLineStations = { g1, g2, g3, g4, g5, g6, g7 };
		buildLine(L"Зелёная", greenLineStations);

		// 6. Устанавливаем интервал для зелёной ветки (4 минуты)
		setLineInterval(L"Зелёная", 4);

		// 7. СОЗДАЁМ ПЕРЕСАДКУ между красной и зелёной ветками на станции "Охотный Ряд"
		addTransfer(redOkhotnyRyad, g1, L"Зелёная", 2);
	};

	// добавить станцию в общий список
	void addStation(Station* station) {
		if (station == nullptr) {
			wcout << L"пусто" << endl;
			return;
		}

		// Проверяем, нет ли уже такой станции в списке
		for (Station* s : allStations) {
			if (s->getId() == station->getId()) {
				wcout << L"Уже есть" << endl;
				return; // Станция уже есть
			}
		}

		allStations.push_back(station);
		wcout << L"успешно" << endl;
	}
	// удалить станцию из списка и со всех линий
	void removeStation(Station* station) {
		if (station == nullptr) {
			return;
		}

		// 1. Удаляем станцию из allStations
		auto it = find(allStations.begin(), allStations.end(), station);
		if (it != allStations.end()) {
			allStations.erase(it);
		}
		else {
			return; // Станция не найдена
		}

		// 2. Удаляем станцию из всех линий (веток)
		for (auto& [color, stations] : lines) {
			auto stationIt = find(stations.begin(), stations.end(), station);
			if (stationIt != stations.end()) {
				stations.erase(stationIt);
			}
		}

		// 3. Удаляем все связи, указывающие на эту станцию
		//    (проходим по всем станциям и убираем ссылки на удаляемую)
		for (Station* s : allStations) {
			// Убираем ссылку на nextStation, если она указывает на удаляемую станцию
			if (s->getNextStation().first == station) {
				s->setNextStation(nullptr, 0);
			}
			// Убираем ссылку на prevStation, если она указывает на удаляемую станцию
			if (s->getPrevStation().first == station) {
				s->setPrevStation(nullptr, 0);
			}

			// Убираем переходы на эту станцию
			// (придется добавить метод removeTransferToStation в Station, либо пересоздавать transfers)
			// Для простоты пока оставляем так
		}

		// 4. Удаляем саму станцию из памяти
		delete station;
	}
	// создать переход между ветками
	void addTransfer(Station* from, Station* to, wstring toColor, int transferTime) {
		if (from == nullptr || to == nullptr) {
			return;
		}

		from->addTransfer(toColor, to, transferTime);
		to->addTransfer(from->getColor(), from, transferTime);
	}
	// построить ветку, соединив станции по порядку
	void buildLine(wstring color, vector<Station*> stations) {
		if (stations.empty()) {
			return;
		}

		// Добавляем все станции в список lines[color]
		lines[color] = stations;

		// Проверяем, что все станции имеют правильный цвет
		for (Station* s : stations) {
			if (s->getColor() != color) {
				wcout << L"есть не правильный цвет на линии" << endl;
				// Можно исправить цвет станции
				// Или просто проигнорировать - зависит от логики
			}
		}
	}
	void setLineInterval(wstring color, int interval) {
		if (interval <= 0) {
			return;
		}
		lineIntervals[color] = interval;
	}
	// удалить всю ветку (очистить связи станций на ней)
	void removeLine(wstring color) {
		// Проверяем, существует ли такая ветка
		if (lines.find(color) == lines.end()) {
			return;
		}

		// Получаем список станций на ветке
		vector<Station*> stationsOnLine = lines[color];

		// Удаляем связи между станциями на этой ветке
		for (Station* s : stationsOnLine) {
			// Проверяем, является ли следующий/предыдущий сосед частью этой же ветки
			auto nextPair = s->getNextStation();
			if (nextPair.first != nullptr && nextPair.first->getColor() == color) {
				s->setNextStation(nullptr, 0);
			}

			auto prevPair = s->getPrevStation();
			if (prevPair.first != nullptr && prevPair.first->getColor() == color) {
				s->setPrevStation(nullptr, 0);
			}
		}

		// Удаляем ветку из map
		lines.erase(color);

		// Удаляем интервал для этой ветки (если был)
		if (lineIntervals.find(color) != lineIntervals.end()) {
			lineIntervals.erase(color);
		}
	}

	list<Station*> findShortestPath(Station* a, Station* b) {
		if (a == nullptr || b == nullptr) {
			return {};
		}

		// map для хранения минимального времени до каждой станции
		map<Station*, int> dist;
		// map для хранения предыдущей станции на пути
		map<Station*, Station*> prev;
		// set для хранения непосещенных станций (сортировка по времени)
		set<pair<int, Station*>> unvisited;

		// Инициализация
		for (Station* s : allStations) {
			dist[s] = INT_MAX;
			prev[s] = nullptr;
		}
		dist[a] = 0;
		unvisited.insert({ 0, a });

		while (!unvisited.empty()) {
			// Берем станцию с минимальным расстоянием
			Station* current = unvisited.begin()->second;
			unvisited.erase(unvisited.begin());

			// Если достигли целевой станции, можно остановиться
			if (current == b) {
				break;
			}

			// Проходим по всем соседям текущей станции (даже если она закрыта, соседей все равно рассматриваем)
			vector<pair<Station*, int>> neighbors = current->getAllNeighbors();
			for (const auto& neighborPair : neighbors) {
				Station* neighbor = neighborPair.first;
				int travelTime = neighborPair.second;

				if (neighbor == nullptr) {
					continue;
				}

				// Вычисляем новое расстояние
				int newDist = dist[current] + travelTime;

				// Если нашли более короткий путь
				if (newDist < dist[neighbor]) {
					// Удаляем старую запись из unvisited, если она была
					unvisited.erase({ dist[neighbor], neighbor });

					// Обновляем расстояние и предыдущую станцию
					dist[neighbor] = newDist;
					prev[neighbor] = current;

					// Добавляем обновленную запись
					unvisited.insert({ newDist, neighbor });
				}
			}
		}

		// Если путь не найден
		if (dist[b] == INT_MAX) {
			return {};
		}

		// Восстанавливаем путь
		list<Station*> path;
		Station* current = b;
		while (current != nullptr) {
			path.push_front(current);
			current = prev[current];
		}

		return path;
	}          
	// вычислить общее время пути (сумма переходов и интервалов ожидания)
	int getTravelTime(const list<Station*>& path) {
		if (path.empty() || path.size() < 2) {
			return 0;
		}

		int totalTime = 0;
		auto it = path.begin();
		Station* prev = *it;
		++it;

		for (; it != path.end(); ++it) {
			Station* current = *it;

			// Ищем время перехода от prev к current
			int travelTime = prev->getTravelTimeTo(current);
			if (travelTime > 0) {
				totalTime += travelTime;
			}
			else {
				// Если прямой связи нет, возможно это переход между ветками
				// Время перехода уже должно быть сохранено в transfers
				// Если не нашли, добавляем 0
			}

			prev = current;
		}

		// Добавляем время ожидания поезда при пересадках
		wstring currentLine = getLineColorOfStation(*path.begin());
		for (auto it = path.begin(); it != path.end(); ++it) {
			wstring stationLine = getLineColorOfStation(*it);

			// Если сменилась линия (пересадка)
			if (stationLine != currentLine && !stationLine.empty() && !currentLine.empty()) {
				// Добавляем время ожидания на новой линии
				if (lineIntervals.find(stationLine) != lineIntervals.end()) {
					totalTime += lineIntervals[stationLine]; // Время ожидания = интервал движения
				}
				currentLine = stationLine;
			}
		}

		return totalTime;
	}
	// подсчитать количество пересадок в маршруте
	int getTransferCount(const list<Station*>& path) {
		if (path.size() < 2) {
			return 0;
		}

		int transferCount = 0;
		wstring currentLine = getLineColorOfStation(*path.begin());

		for (Station* s : path) {
			wstring stationLine = getLineColorOfStation(s);

			// Если станция принадлежит другой линии и это не пустая строка
			if (stationLine != currentLine && !stationLine.empty() && !currentLine.empty()) {
				transferCount++;
				currentLine = stationLine;
			}
		}

		return transferCount;
	}

	// 3. Симуляция аварий и динамики
	void closeStation(Station* s) {
		if (s == nullptr) {
			return;
		}
		s->closeStation();
	}
	void openStation(Station* s) {
		if (s == nullptr) {
			return;
		}
		s->openStation();
	}

	void closeLine(wstring color) {
		if (lines.find(color) == lines.end()) {
			return;
		}

		for (Station* s : lines[color]) {
			s->closeStation();
		}
	}
	void openLine(wstring color) {
		if (lines.find(color) == lines.end()) {
			return;
		}

		for (Station* s : lines[color]) {
			s->openStation();
		}
	}
	// проверить, работает ли станция (не закрыта)
	bool isStationOperational(Station* s) {
		if (s == nullptr) {
			return false;
		}
		return !s->getIsClosed();
	}

	// 4. Информация и статистика
	// получить список станций на ветке (в порядке следования)
	vector<Station*> getStationsOnLine(wstring color) {
		if (lines.find(color) != lines.end()) {
			return lines[color];
		}
		return {};
	}
	// вывести информацию о ветке: интервал, станции, их статус
	void printLineInfo(wstring color) {
		if (lines.find(color) == lines.end()) {
			wcout << L"Ветка " << color << L" не найдена!" << endl;
			return;
		}

		int interval = (lineIntervals.find(color) != lineIntervals.end()) ? lineIntervals[color] : 0;

		wcout << L"\n=== Ветка: " << color << L" ===" << endl;
		wcout << L"Интервал движения: " << interval << L" минут" << endl;
		wcout << L"Станции (в порядке следования):" << endl;

		int stationNumber = 1;
		for (Station* s : lines[color]) {
			wcout << L"  " << stationNumber++ << L". " << s->getName();
			if (s->getIsClosed()) {
				wcout << L" [ЗАКРЫТА]";
			}
			if (s->isTransferStation()) {
				auto transfers = s->getAllTransfers();
				wcout << L" [ПЕРЕСАДОЧНАЯ на: ";
				for (int j = 0; j < transfers.size(); j++) {
					wcout << transfers[j].first;
					if (j < transfers.size() - 1) wcout << L", ";
				}
				wcout << L"]";
			}
			wcout << endl;
		}
		wcout << L"=========================" << endl;
	}

	// 5. Отладка и визуализация
	void printGraph() {
		wcout << L"\n========================================" << endl;
		wcout << L"СХЕМА МЕТРО" << endl;
		wcout << L"========================================" << endl;

		for (const auto& [color, stations] : lines) {
			wcout << L"\n=== " << color << L" линия ===" << endl;

			// Выводим все станции ветки
			for (int i = 0; i < stations.size(); i++) {
				Station* s = stations[i];

				// Выводим название станции
				wcout << s->getName();
				if (!isStationOperational(s)) {
					wcout << L" [ЗАКРЫТА]";
				}
				if (s->isTransferStation()) {
					wcout << L" ★";
					// Показываем на какие ветки есть переход
					auto transfers = s->getAllTransfers();
					wcout << L" (переход на: ";
					for (int j = 0; j < transfers.size(); j++) {
						wcout << transfers[j].first;
						if (j < transfers.size() - 1) wcout << L", ";
					}
					wcout << L")";
				}

				// Выводим стрелку к следующей станции с временем посередине
				if (i < stations.size() - 1) {
					auto nextPair = s->getNextStation();
					if (nextPair.first != nullptr && nextPair.first->getColor() == color) {
						wcout << L" <-- " << nextPair.second << L" мин --> ";
					}
					else {
						wcout << L" <--> ";
					}
				}
			}
			wcout << endl;
		}

		wcout << L"========================================" << endl;
	}

	// Перегруженная версия для вывода одной ветки
	void printGraph(wstring color) {
		if (lines.find(color) == lines.end()) {
			wcout << L"Ветка " << color << L" не найдена!" << endl;
			return;
		}

		wcout << L"\n========================================" << endl;
		wcout << L"СХЕМА ВЕТКИ: " << color << endl;
		wcout << L"========================================" << endl;

		vector<Station*> stations = lines[color];

		for (int i = 0; i < stations.size(); i++) {
			Station* s = stations[i];

			// Выводим название станции
			wcout << s->getName();
			if (!isStationOperational(s)) {
				wcout << L" [ЗАКРЫТА]";
			}
			if (s->isTransferStation()) {
				wcout << L" ★";
				auto transfers = s->getAllTransfers();
				wcout << L" (переход на: ";
				for (int j = 0; j < transfers.size(); j++) {
					wcout << transfers[j].first;
					if (j < transfers.size() - 1) wcout << L", ";
				}
				wcout << L")";
			}

			// Выводим стрелку к следующей станции с временем посередине
			if (i < stations.size() - 1) {
				auto nextPair = s->getNextStation();
				if (nextPair.first != nullptr && nextPair.first->getColor() == color) {
					wcout << L" <-- " << nextPair.second << L" мин --> ";
				}
				else {
					wcout << L" <--> ";
				}
			}
		}
		wcout << endl;
		wcout << L"========================================" << endl;
	}

	// красивый вывод маршрута с названиями и временем
	void printPath(const list<Station*>& path) {
		if (path.empty()) {
			wcout << L"Путь не найден!" << endl;
			return;
		}

		wcout << L"\n========================================" << endl;
		wcout << L"МАРШРУТ" << endl;
		wcout << L"========================================" << endl;

		int stationNum = 1;
		int totalTime = 0;
		wstring currentLine = getLineColorOfStation(*path.begin());

		auto it = path.begin();
		Station* prevStation = *it;

		// Выводим первую станцию
		wcout << stationNum++ << L". " << prevStation->getName();
		if (!isStationOperational(prevStation)) {
			wcout << L" [НЕ РАБОТАЕТ]";
		}
		wcout << L" (" << currentLine << L" линия)" << endl;

		++it;

		// Выводим остальные станции
		for (; it != path.end(); ++it) {
			Station* currentStation = *it;
			wstring stationLine = getLineColorOfStation(currentStation);

			// Если линии разные - это пересадка (без стрелки)
			if (stationLine != currentLine && !currentLine.empty()) {
				// Находим время перехода между станциями
				int transferTime = prevStation->getTravelTimeTo(currentStation);
				totalTime += transferTime;

				// Добавляем время ожидания на новой линии
				if (lineIntervals.find(stationLine) != lineIntervals.end()) {
					totalTime += lineIntervals[stationLine];
				}

				// Выводим информацию о пересадке
				wcout << L"   ★ ПЕРЕСАДКА (переход " << transferTime << L" мин)" << endl;

				// Обновляем текущую линию
				currentLine = stationLine;
			}
			// Иначе - поездка по линии (со стрелкой)
			else {
				int travelTime = prevStation->getTravelTimeTo(currentStation);
				totalTime += travelTime;
				wcout << L"   ↓ " << travelTime << L" мин" << endl;
			}

			// Выводим текущую станцию
			wcout << stationNum++ << L". " << currentStation->getName();
			if (!isStationOperational(currentStation)) {
				wcout << L" [НЕ РАБОТАЕТ]";
			}
			wcout << L" (" << stationLine << L" линия)";

			// Если станция пересадочная, добавляем звёздочку
			if (currentStation->isTransferStation()) {
				wcout << L" ★";
			}

			wcout << endl;
			prevStation = currentStation;
		}

		wcout << L"========================================" << endl;
		wcout << L"Общее время в пути: " << totalTime << L" минут" << endl;
		wcout << L"========================================" << endl;
	}

	// 6. Вспомогательные       
	// найти станцию по имени (игнорируя регистр)
	Station* findStationByName(wstring name) {
		vector<Station*> foundStations;

		// Ищем все станции с таким именем
		for (Station* s : allStations) {
			if (s->getName() == name) {
				foundStations.push_back(s);
			}
		}

		// Если не нашли ни одной
		if (foundStations.empty()) {
			return nullptr;
		}

		// Если нашли только одну - возвращаем её
		if (foundStations.size() == 1) {
			return foundStations[0];
		}

		// Если нашли несколько (станция принадлежит разным веткам)
		wcout << L"Станция \"" << name << L"\" найдена на нескольких ветках:" << endl;
		for (int i = 0; i < foundStations.size(); i++) {
			wcout << i + 1 << L". " << foundStations[i]->getColor() << L" линия" << endl;
		}

		int choice;
		wcout << L"Выберите ветку (1-" << foundStations.size() << L"): ";
		wcin >> choice;

		if (choice >= 1 && choice <= foundStations.size()) {
			return foundStations[choice - 1];
		}

		wcout << L"Неверный выбор!" << endl;
		return nullptr;
	}
	// определить цвет ветки, к которой принадлежит станция
	wstring getLineColorOfStation(Station* s) {
		if (s == nullptr) {
			return L"";
		}

		for (const auto& [color, stations] : lines) {
			for (Station* station : stations) {
				if (station == s) {
					return color;
				}
			}
		}
		return L"";
	}
	// собрать всех соседей (next, prev, transitions) с учётом закрытия саму станцию? обычно да
	vector<Station*> getAllNeighbors(Station* s) {
		if (s == nullptr) {
			return {};
		}

		vector<Station*> neighbors;

		// Получаем всех соседей через метод getAllNeighbors у Station
		auto neighborsWithTime = s->getAllNeighbors();

		for (const auto& neighbor : neighborsWithTime) {
			if (neighbor.first != nullptr) {
				neighbors.push_back(neighbor.first);
			}
		}

		return neighbors;
	}
	void clear() {
		// Удаляем все станции из памяти
		for (Station* s : allStations) {
			delete s;
		}

		// Очищаем все контейнеры
		allStations.clear();
		lines.clear();
		lineIntervals.clear();
	}


	void run() {
		while (true) {
			system("cls");
			wcout << L"\n=== МЕТРО ===" << endl;
			wcout << L"1. Найти кратчайший путь" << endl;
			wcout << L"2. Закрыть/открыть станцию" << endl;
			wcout << L"3. Показать информацию о линии" << endl;
			wcout << L"4. Показать все линии" << endl;
			wcout << L"5. Показать схему метро" << endl;
			wcout << L"0. Выход" << endl;
			wcout << L"Ваш выбор: ";

			int choice;
			wcin >> choice;

			if (choice == 0) {
				wcout << L"До свидания!" << endl;
				break;
			}

			if (choice == 1) {
				wstring startName, endName;
				wcout << L"Введите название начальной станции: ";
				wcin.ignore();
				getline(wcin, startName);
				wcout << L"Введите название конечной станции: ";
				getline(wcin, endName);

				Station* start = findStationByName(startName);
				Station* end = findStationByName(endName);

				if (start == nullptr) {
					wcout << L"Станция " << startName << L" не найдена!" << endl;
					//continue;
				}
				if (end == nullptr) {
					wcout << L"Станция " << endName << L" не найдена!" << endl;
					//continue;
				}
				if (start != nullptr && end != nullptr) {
					list<Station*> path = findShortestPath(start, end);
					if (path.empty()) {
						wcout << L"Путь не найден!" << endl;
					}
					else {
						printPath(path);
					}
				}
			}
			else if (choice == 2) {
				wstring stationName;
				wcout << L"Введите название станции: ";
				wcin.ignore();
				getline(wcin, stationName);

				Station* s = findStationByName(stationName);
				if (s == nullptr) {
					wcout << L"Станция не найдена!" << endl;
					continue;
				}

				wcout << L"1. Закрыть" << endl;
				wcout << L"2. Открыть" << endl;
				wcout << L"Ваш выбор: ";
				int subChoice;
				wcin >> subChoice;

				if (subChoice == 1) {
					closeStation(s);
					wcout << L"Станция " << stationName << L" закрыта" << endl;
				}
				else if (subChoice == 2) {
					openStation(s);
					wcout << L"Станция " << stationName << L" открыта" << endl;
				}
			}
			else if (choice == 3) {
				wstring color;
				wcout << L"Введите цвет ветки: ";
				wcin.ignore();
				getline(wcin, color);
				printLineInfo(color);
			}
			else if (choice == 4) {
				wcout << L"\n=== ВСЕ ЛИНИИ ===" << endl;
				for (const auto& [color, stations] : lines) {
					int interval = (lineIntervals.find(color) != lineIntervals.end()) ? lineIntervals[color] : 0;
					wcout << L"\nЛиния: " << color << L" (интервал: " << interval << L" мин)" << endl;
					wcout << L"Станций: " << stations.size() << endl;
					int workingCount = 0;
					for (Station* s : stations) {
						if (isStationOperational(s)) workingCount++;
					}
					wcout << L"Работающих станций: " << workingCount << L" из " << stations.size() << endl;
				}
			}
			else if (choice == 5) {
				printGraph();
			}


			wcout << L"Нажмите любую клавишу для продолжения..." << endl;
			_getch();
		}
	}
};
void task3() {
	Metro mtr;
	mtr.init();
	mtr.run();
};




class Food {
protected:
	wstring name;
	wstring typeFood;
	int price;
	wstring expiryDate;

public:
	Food(wstring name_, wstring typeFood_, int price_, wstring expiryDate_) :
		name(name_), typeFood(typeFood_), price(price_), expiryDate(expiryDate_) {
	};

	wstring getName() {
		return name;
	};
	wstring getTypeFood() {
		return typeFood;
	};
	int getPrice() {
		return price;
	};
	wstring getExpiryDate() {
		return expiryDate;
	};

	void setExpiryDate() {
		//wcout << L"S --" << expiryDate << endl;
		expiryDate = to_wstring(stoi(expiryDate) - 1);
		//wcout << L"S --" << expiryDate << endl;
	};
};

class Snack : public Food {
private:
public:
	Snack(wstring name_, int price_, wstring expiryDate_) : Food(name_, L"Snack", price_, expiryDate_) {};
};
class Snickers : public Snack {
public:
	Snickers(wstring expiryDate_) : Snack(L"Snickers", 100, expiryDate_) {};
};
class Bounty : public Snack {
public:
	Bounty(wstring expiryDate_) : Snack(L"Bounty", 120, expiryDate_) {};
};

class HotDrink : public Food {
private:
public:
	HotDrink(wstring name_, int price_, wstring expiryDate_) : Food(name_, L"HotDrink", price_, expiryDate_) {};
};
class Tea : public HotDrink {
public:
	Tea(wstring expiryDate_) : HotDrink(L"Tea", 150, expiryDate_) {};
};
class Cofe : public HotDrink {
public:
	Cofe(wstring expiryDate_) : HotDrink(L"Cofe", 170, expiryDate_) {};
};

class ColdDrink : public Food {
private:
public:
	ColdDrink(wstring name_, int price_, wstring expiryDate_) : Food(name_, L"ColdDrink", price_, expiryDate_) {};
};
class Cola : public ColdDrink {
public:
	Cola(wstring expiryDate_) : ColdDrink(L"Cola", 135, expiryDate_) {};
};
class Lipton : public ColdDrink {
public:
	Lipton(wstring expiryDate_) : ColdDrink(L"Lipton", 135, expiryDate_) {};
};

class VendingMachine {
private:
	int day = 1;
	int counterForTech = 7; // счетчик для технического обслуживания
	int counterForAddFood = 7; // счетчик для добавления еды

	vector<Food*> allItems;
	map<wstring, int> numberItems;// name num   
	map<pair<wstring, int>, int> counterItems; //name price count

	map<wstring, int> statWasteItems; // name count

	int summa;
	map<wstring, int> statSalesItems; // name count

	void printSimple() {
		// 1. allItems
		wcout << L"\n--- Товары ---" << endl;
		for (auto* item : allItems) {
			wcout << L"  " << item->getName() << endl;
		}

		// 2. numberItems
		wcout << L"\n--- Количество по названиям ---" << endl;
		for (const auto& [name, count] : numberItems) {
			wcout << L"  " << name << L": " << count << L" шт" << endl;
		}

		// 3. counterItems
		wcout << L"\n--- Детальная информация ---" << endl;
		for (const auto& [key, count] : counterItems) {
			wcout << L"  " << key.first << L" (цена: " << key.second
				<< L" руб): " << count << L" шт" << endl;
		}
	}


	void printFood() {
		wcout << L"\n=== ДЕНЬ " << day << " ===" << endl;
		wcout << L"=== ТОВАРЫ В НАЛИЧИИ ===" << endl;
		if (counterItems.empty()) {
			wcout << L"Нет товаров" << endl;
		}
		else {
			for (auto item : counterItems) {
				wcout << L"#" << numberItems[item.first.first] << L" " << item.first.first << L" (Цена: " << item.first.second
					<< L" руб) Кол-во: " << item.second << endl;
			}
		}
	}
	//void printSales() {
	//    wcout << L"\n=== ИСТОРИЯ ПРОДАЖ ===" << endl;
	//    if (saleHistory.empty()) {
	//        wcout << L"Продаж не было" << endl;
	//    }
	//    else {
	//        for (auto sale : saleHistory) {
	//            wcout << L"Товар: " << sale.first << L", Дата: " << sale.second << endl;
	//        }
	//    }
	//}
	//void printWaste() {
	//    wcout << L"\n=== ИСТОРИЯ СПИСАНИЙ ===" << endl;
	//    if (wasteHistory.empty()) {
	//        wcout << L"Списаний не было" << endl;
	//    }
	//    else {
	//        for (auto waste : wasteHistory) {
	//            wcout << L"Товар: " << waste.first << L", Дата: " << waste.second << endl;
	//        }
	//    }
	//}

	int find_item_count(wstring key) {
		//return 1;
		for (const auto& item : counterItems) {
			if (item.first.first == key) {
				return 15 - item.second;


			}
		}

		std::random_device rd;  // Получаем случайное зерно
		std::mt19937 gen(rd()); // Генератор Мерсенна Твистера
		std::uniform_int_distribution<> dis(8, 12); // Диапазон [1, 5]
		return dis(gen);
	};

	int gen_time_to_item() {
		//return 5;
		std::random_device rd;  // Получаем случайное зерно
		std::mt19937 gen(rd()); // Генератор Мерсенна Твистера
		std::uniform_int_distribution<> dis(5, 7); // Диапазон [1, 5]
		int val = dis(gen);
		//wcout << val << endl;
		return val;
	};
	void addFood() {

		//wcout << L"---------------" << endl;
		for (int i = 0; i < find_item_count(L"Snickers"); i++) {
			//wcout << i << endl;
			allItems.push_back(new Snickers(to_wstring(gen_time_to_item())));
			//wcout << 1 << endl;
		}
		//wcout << L"---------------" << endl;
		for (int i = 0; i < find_item_count(L"Bounty"); i++) {
			//wcout << i << endl;
			allItems.push_back(new Bounty(to_wstring(gen_time_to_item())));
			//wcout << 2 << endl;
		}
		//wcout << L"---------------" << endl;
		for (int i = 0; i < find_item_count(L"Tea"); i++) {
			//wcout << i << endl;
			allItems.push_back(new Tea(to_wstring(gen_time_to_item())));
			//wcout << 2 << endl;
		}
		//wcout << L"---------------" << endl;
		for (int i = 0; i < find_item_count(L"Cofe"); i++) {
			//wcout << i << endl;
			allItems.push_back(new Cofe(to_wstring(gen_time_to_item())));
			//wcout << 2 << endl;
		}
		//wcout << L"---------------" << endl;
		for (int i = 0; i < find_item_count(L"Cola"); i++) {
			//wcout << i << endl;
			allItems.push_back(new Cola(to_wstring(gen_time_to_item())));
			//wcout << 2 << endl;
		}
		//wcout << L"---------------" << endl;
		for (int i = 0; i < find_item_count(L"Lipton"); i++) {
			//wcout << i << endl;
			allItems.push_back(new Lipton(to_wstring(gen_time_to_item())));
			//wcout << 2 << endl;
		}
		//std::this_thread::sleep_for(std::chrono::seconds(7));
		checkNumbers();
		updateCountersFood();
	};
	void checkNumbers() {
		numberItems.clear();
		int maxNumber = 0;
		for (auto item : allItems) {
			int res = numberItems[item->getName()];
			if (res == 0) {
				numberItems[item->getName()] = maxNumber;
				maxNumber++;
			}

		}
	};
	void updateCountersFood() {
		counterItems.clear();
		for (auto item : allItems) {
			counterItems[{item->getName(), item->getPrice()}] = counterItems[{item->getName(), item->getPrice()}] + 1;
			//wcout << item->getName() << L" " << counterItems[{item->getName(), item->getPrice()}] << endl;
		}
	};

	bool calculateChange(int paid, int price, vector<pair<int, int>>& changeCoins) {
		int change = paid - price;

		if (change < 0) {
			wcout << L"Недостаточно средств! Не хватает " << -change << L" руб." << endl;
			return false;
		}

		if (change == 0) {
			wcout << L"Без сдачи" << endl;
			return true;
		}

		vector<int> denominations = { 10, 5, 2, 1 };
		changeCoins.clear();

		for (int coin : denominations) {
			if (change >= coin) {
				int count = change / coin;
				changeCoins.push_back({ coin, count });
				change -= count * coin;
			}
		}

		return true;
	}
	void buyFood(int numberFood) {
		bool flag = false;
		wstring nameFood;

		for (auto pair : numberItems) {
			if (pair.second == numberFood) {
				flag = true;
				nameFood = pair.first;
				break;
			}
		}

		if (!flag) {
			wcout << L"Товар не найден" << endl;
			std::this_thread::sleep_for(std::chrono::seconds(1));
			return;
		}


		for (auto item : counterItems) {
			if (item.first.first == nameFood) {
				if (counterItems[item.first] >= 1) {
					// Вывод результата:
					int paid;
					wcout << L"Введите сумма для оплаты: ";
					secure_cin_int(&paid);
					if (paid <= 0) {
						wcout << L"Не корректная сумма!" << endl;
						break;
					}

					//statSalesItems
					auto it = statSalesItems.find(nameFood);
					if (it != statSalesItems.end()) {
						statSalesItems[nameFood]++;
					}
					else {
						statSalesItems[nameFood] = 1;
					}

					int price = item.first.second;
					vector<pair<int, int>> coins;

					if (calculateChange(paid, price, coins)) {
						wcout << L"Сдача " << paid - price << L" руб.:" << endl;
						for (auto& coin : coins) {
							wcout << L"  " << coin.first << L" руб. : " << coin.second << L" шт." << endl;
						}
					}
					else {
						break;
					}



					counterItems[item.first]--;

					for (int i = 0; i < allItems.size(); i++) {
						if (allItems.at(i)->getName() == nameFood) {
							delete allItems[i];
							allItems.erase(allItems.begin() + i);
							wcout << L"Товар куплен!" << endl;




							break;

						}
					}
				}
				else {
					wcout << L"Товар закончился!" << endl;
					break;
				}
			}
		}
		std::this_thread::sleep_for(std::chrono::seconds(3));
	};

	void updateDay() {
		day++;
		if (day > 30) {
			day = 1;
		}

		counterForTech--;
		if (counterForTech < 0) {
			counterForTech = 7;
		}

		counterForAddFood--;
		if (counterForAddFood < 0) {
			counterForAddFood = 7;
		}
	};
	void checkFood() {
		// Создаем новый вектор для свежих продуктов
		vector<Food*> freshItems;

		// Проверяем каждый продукт
		for (Food* item : allItems) {
			int daysLeft = stoi(item->getExpiryDate());

			if (daysLeft > 0) {
				// Продукт свежий - добавляем в новый список
				item->setExpiryDate();
				freshItems.push_back(item);
				//wcout << L"✓ Оставлен: " << item->getName()
				//    << L" (годен " << daysLeft << L" дн.)" << endl;
			}
			else {
				// Продукт просрочен - удаляем
				//wcout << L"Удален: " << item->getName()
				//    << L" (просрочен)" << endl;
				auto it = statWasteItems.find(item->getName());
				if (it != statWasteItems.end()) {
					statWasteItems[item->getName()]++;
				}
				else {
					statWasteItems[item->getName()] = 1;
				}
				delete item; // Освобождаем память
			}
		}

		// Заменяем старый список новым
		allItems.clear();  // Очищаем старый вектор
		allItems = freshItems;  // Присваиваем новый список

		wcout << L"\nИтого свежих продуктов: " << allItems.size() << endl;
		checkNumbers();
		updateCountersFood();
	};
	bool canWork() {
		if (counterForTech == 0) {
			wcout << L"\n=====День тех. обслуживания!=====\n" << endl;
		}

		if (counterForAddFood == 0) {
			wcout << L"\n=====День пополнения!=====\n" << endl;
			addFood();
		}

		bool res;
		if (counterForTech == 0 || counterForAddFood == 0) {
			res = false;
		}
		else {
			res = true;
		}
		if (!res) {
			std::this_thread::sleep_for(std::chrono::seconds(1));
		}

		return res;
	};

	void calculateNetProfit() {
		wcout << L"\n========== ФИНАНСОВЫЙ ОТЧЕТ ==========" << endl;

		int totalRevenue = 0;      // Общая выручка от продаж
		int totalWaste = 0;        // Убыток от списания просрочки
		int totalItemsSold = 0;    // Всего продано товаров
		int totalItemsWasted = 0;  // Всего списано товаров

		// 1. Считаем прибыль от продаж
		wcout << L"\n  ПРОДАЖИ:" << endl;
		for (const auto& sale : statSalesItems) {
			wstring productName = sale.first;
			int soldCount = sale.second;

			// Находим цену товара
			int price = 0;
			for (const auto& item : counterItems) {
				if (item.first.first == productName) {
					price = item.first.second;
					break;
				}
			}

			int revenue = price * soldCount;
			totalRevenue += revenue;
			totalItemsSold += soldCount;

			wcout << L"  " << productName << L": " << soldCount
				<< L" шт. x " << price << L" руб. = " << revenue << L" руб." << endl;
		}

		// 2. Считаем убыток от списания просрочки
		wcout << L"\n  СПИСАНИЕ ПРОСРОЧКИ:" << endl;
		for (const auto& waste : statWasteItems) {
			wstring productName = waste.first;
			int wasteCount = waste.second;

			// Находим цену товара
			int price = 0;
			for (const auto& item : counterItems) {
				if (item.first.first == productName) {
					price = item.first.second;
					break;
				}
			}

			int loss = price * wasteCount;
			totalWaste += loss;
			totalItemsWasted += wasteCount;

			wcout << L"  " << productName << L": " << wasteCount
				<< L" шт. x " << price << L" руб. = -" << loss << L" руб." << endl;
		}

		// 3. Итоговый расчет
		int netProfit = totalRevenue - totalWaste;

		wcout << L"\n=======================================" << endl;
		wcout << L"  СТАТИСТИКА:" << endl;
		wcout << L"  Продано товаров: " << totalItemsSold << L" шт." << endl;
		wcout << L"  Списано товаров: " << totalItemsWasted << L" шт." << endl;
		wcout << L"  Всего товаров в обороте: " << totalItemsSold + totalItemsWasted << L" шт." << endl;
		wcout << L"\n  ФИНАНСЫ:" << endl;
		wcout << L"  Выручка: +" << totalRevenue << L" руб." << endl;
		wcout << L"  Убыток от списаний: -" << totalWaste << L" руб." << endl;
		wcout << L"  ЧИСТАЯ ПРИБЫЛЬ: " << netProfit << L" руб." << endl;

		if (totalWaste > 0) {
			double wastePercent = (double)totalWaste / totalRevenue * 100;
			wcout << L"  Процент потерь: " << fixed << setprecision(1)
				<< wastePercent << L"%" << endl;
		}
		wcout << L"=======================================\n" << endl;
	}
	// Проверка конкретной клавиши
	bool isKeyPressed(char key) {
		if (_kbhit()) {
			char pressed = _getch();
			return pressed == key;
		}
		return false;
	}

public:
	VendingMachine() {};
	~VendingMachine() {
		// 1. Очищаем указатели на объекты Food
		for (auto* item : allItems) {
			delete item;
		}
		allItems.clear();

		// 2. Очищаем остальные векторы (они хранят не указатели, просто данные)
		numberItems.clear();
		counterItems.clear();
		//saleHistory.clear();
		//wasteHistory.clear();
		statSalesItems.clear();
		wcout << L"Деструктор VendingMachine, память очищена" << endl;

	};

	void run() {
		//system("cls");
		bool flagSimul = false, run = true;
		addFood();
		//addFood();
		while (run) {
			system("cls");
			if (isKeyPressed('*')) {
				flagSimul = !flagSimul;
			}

			printFood();
			if (false) {}
			else {
				if (!canWork()) {
					updateDay();
					checkFood();
					continue;
				}

				wcout << L"\nРучной режим!" << endl;
				int choice;

				wcout << L"1. Купить\n2. Следующий день\n3. Статистика\n0. Выход\nВаш выбор: ";
				secure_cin_int(&choice);

				if (choice == 1) {
					wcout << L"Покупка\n";
					int numberFood;
					wcout << L"Введите номер продукта: ";
					secure_cin_int(&numberFood);
					buyFood(numberFood);
				}
				else if (choice == 2) {
					wcout << L"Новый день\n";
					updateDay();
					checkFood();
				}
				else if (choice == 3) {
					calculateNetProfit();
					wcout << L"Нажмите любую клавишу для продолжения..." << endl;
					_getch();
				}
				else if (choice == 0) {
					break;
				}

				std::this_thread::sleep_for(std::chrono::seconds(1));
			}

		}
	};
};
void task4() {
	VendingMachine vm;
	vm.run();
};




class Client2 {
public:
	int id;
	wstring fullName;
	int age;

	Client2(int id, const wstring& fullName, int age)
		: id(id), fullName(fullName), age(age) {
	}
	~Client2() {}
};
class Airplane {
public:
	int id;
	wstring brand;
	wstring model;
	tm operationStart;
	tm lastRepair;

	Airplane(int id, const wstring& brand, const wstring& model,
		tm operationStart, tm lastRepair)
		: id(id), brand(brand), model(model),
		operationStart(operationStart), lastRepair(lastRepair) {
	}
};
class Flight {
public:
	int     id;
	int     directionId;
	int     airplaneId;
	wstring departure;
	wstring arrival;
	double  price;

	Flight(int id, int directionId, int airplaneId,
		const wstring& departure, const wstring& arrival, double price)
		: id(id), directionId(directionId), airplaneId(airplaneId),
		departure(departure), arrival(arrival), price(price) {
	}

	void print() const {
		wcout << L"[" << id << L"] "
			<< departure << L" -> " << arrival
			<< L" | Цена: " << price << L" руб."
			<< L" | Самолёт #" << airplaneId
			<< L" | Направление #" << directionId
			<< endl;
	}
};

class Airport {
private:
	Client2* selectedClient;
	vector<Flight*> availableFlights;
	sqlite3* db;
	string dbName = "task5.db";

	void showAllFlights() {
		wcout << 1 << endl;
		const char* sql = R"(
        SELECT f.id, d.from_city, d.to_city,
               f.departure, f.arrival, f.price, f.delayed
        FROM flights f
        JOIN directions d ON d.id = f.direction_id;
    )";

		sqlite3_stmt* stmt;
		if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
			wcout << L"Ошибка запроса: " << sqlite3_errmsg(db) << endl;
			return;
		}

		wcout << L"\n=== ВСЕ РЕЙСЫ ===" << endl;
		bool any = false;
		while (sqlite3_step(stmt) == SQLITE_ROW) {
			any = true;
			int     id = sqlite3_column_int(stmt, 0);
			wstring from = (const wchar_t*)sqlite3_column_text16(stmt, 1);
			wstring to = (const wchar_t*)sqlite3_column_text16(stmt, 2);
			wstring dep = (const wchar_t*)sqlite3_column_text16(stmt, 3);
			wstring arr = (const wchar_t*)sqlite3_column_text16(stmt, 4);
			double  price = sqlite3_column_double(stmt, 5);
			bool    delayed = sqlite3_column_int(stmt, 6);

			wcout << L"--------------------------------------------" << endl;
			wcout << L"Рейс #" << id;
			if (delayed) wcout << L"  [ЗАДЕРЖАН]";
			wcout << endl;
			wcout << L"  " << from << L" -> " << to << endl;
			wcout << L"  Вылет:  " << dep << endl;
			wcout << L"  Прилет: " << arr << endl;
			wcout << L"  Цена:   " << price << L" руб." << endl;
		}
		if (!any) wcout << L"Рейсов нет." << endl;
		wcout << L"--------------------------------------------" << endl;

		sqlite3_finalize(stmt);
	}
	void addPassengerToFlight() {
		showAllFlights();

		wcout << L"\nВведите номер рейса: ";
		int flightId;
		secure_cin_int(&flightId);

		// Проверяем рейс: места, задержка, время, города, классы
		sqlite3_stmt* stmtF;
		sqlite3_prepare_v2(db,
			"SELECT a.total_seats, "
			"  (SELECT COUNT(*) FROM tickets WHERE flight_id = f.id), "
			"  f.delayed, f.departure, f.arrival, d.from_city, a.class_types "
			"FROM flights f "
			"JOIN airplanes  a ON a.id = f.airplane_id "
			"JOIN directions d ON d.id = f.direction_id "
			"WHERE f.id = ?;",
			-1, &stmtF, nullptr);
		sqlite3_bind_int(stmtF, 1, flightId);

		if (sqlite3_step(stmtF) != SQLITE_ROW) {
			wcout << L"Рейс не найден." << endl;
			sqlite3_finalize(stmtF);
			return;
		}
		int     total = sqlite3_column_int(stmtF, 0);
		int     taken = sqlite3_column_int(stmtF, 1);
		bool    delayed = sqlite3_column_int(stmtF, 2);
		wstring newDep = (const wchar_t*)sqlite3_column_text16(stmtF, 3);
		wstring newArr = (const wchar_t*)sqlite3_column_text16(stmtF, 4);
		wstring newFromCity = (const wchar_t*)sqlite3_column_text16(stmtF, 5);
		wstring classTypes = (const wchar_t*)sqlite3_column_text16(stmtF, 6);
		sqlite3_finalize(stmtF);

		if (delayed) { wcout << L"Рейс задержан. Продажа билетов недоступна." << endl; return; }
		if (taken >= total) { wcout << L"Нет свободных мест." << endl; return; }

		// Дубликат билета
		sqlite3_stmt* stmtCheck;
		sqlite3_prepare_v2(db,
			"SELECT id FROM tickets WHERE passenger_id = ? AND flight_id = ?;",
			-1, &stmtCheck, nullptr);
		sqlite3_bind_int(stmtCheck, 1, selectedClient->id);
		sqlite3_bind_int(stmtCheck, 2, flightId);
		if (sqlite3_step(stmtCheck) == SQLITE_ROW) {
			wcout << L"У вас уже есть билет на этот рейс." << endl;
			sqlite3_finalize(stmtCheck);
			return;
		}
		sqlite3_finalize(stmtCheck);

		// --- Проверка пересадок ---
		sqlite3_stmt* stmtTickets;
		sqlite3_prepare_v2(db, R"(
        SELECT d.to_city, f.arrival, f.departure, d.from_city
        FROM tickets t
        JOIN flights    f ON f.id = t.flight_id
        JOIN directions d ON d.id = f.direction_id
        WHERE t.passenger_id = ?;
    )", -1, &stmtTickets, nullptr);
		sqlite3_bind_int(stmtTickets, 1, selectedClient->id);

		while (sqlite3_step(stmtTickets) == SQLITE_ROW) {
			wstring existToCity = (const wchar_t*)sqlite3_column_text16(stmtTickets, 0);
			wstring existArr = (const wchar_t*)sqlite3_column_text16(stmtTickets, 1);
			wstring existDep = (const wchar_t*)sqlite3_column_text16(stmtTickets, 2);
			wstring existFromCity = (const wchar_t*)sqlite3_column_text16(stmtTickets, 3);

			if (newDep < existArr && newArr > existDep) {
				wcout << L"Конфликт: новый рейс пересекается по времени с уже купленным." << endl;
				sqlite3_finalize(stmtTickets);
				return;
			}
			if (newDep >= existArr) {
				if (existToCity != newFromCity) {
					wcout << L"Невозможная пересадка: вы прилетаете в «" << existToCity
						<< L"», а новый рейс вылетает из «" << newFromCity << L"»." << endl;
					sqlite3_finalize(stmtTickets);
					return;
				}
				sqlite3_stmt* stmtTime;
				sqlite3_prepare_v2(db, "SELECT strftime('%Y-%m-%d %H:%M', ?, '+30 minutes');", -1, &stmtTime, nullptr);
				sqlite3_bind_text16(stmtTime, 1, existArr.c_str(), -1, SQLITE_STATIC);
				wstring minDep;
				if (sqlite3_step(stmtTime) == SQLITE_ROW)
					minDep = (const wchar_t*)sqlite3_column_text16(stmtTime, 0);
				sqlite3_finalize(stmtTime);
				if (newDep < minDep) {
					wcout << L"Недостаточно времени на пересадку (минимум 30 мин)." << endl;
					sqlite3_finalize(stmtTickets);
					return;
				}
			}
		}
		sqlite3_finalize(stmtTickets);

		wstring newToCity;
		sqlite3_stmt* stmtNewTo;
		sqlite3_prepare_v2(db,
			"SELECT d.to_city FROM flights f JOIN directions d ON d.id = f.direction_id WHERE f.id = ?;",
			-1, &stmtNewTo, nullptr);
		sqlite3_bind_int(stmtNewTo, 1, flightId);
		if (sqlite3_step(stmtNewTo) == SQLITE_ROW)
			newToCity = (const wchar_t*)sqlite3_column_text16(stmtNewTo, 0);
		sqlite3_finalize(stmtNewTo);

		sqlite3_stmt* stmtAfter;
		sqlite3_prepare_v2(db, R"(
        SELECT d.from_city, f.departure
        FROM tickets t
        JOIN flights    f ON f.id = t.flight_id
        JOIN directions d ON d.id = f.direction_id
        WHERE t.passenger_id = ? AND f.departure >= ?;
    )", -1, &stmtAfter, nullptr);
		sqlite3_bind_int(stmtAfter, 1, selectedClient->id);
		sqlite3_bind_text16(stmtAfter, 2, newArr.c_str(), -1, SQLITE_STATIC);

		while (sqlite3_step(stmtAfter) == SQLITE_ROW) {
			wstring nextFromCity = (const wchar_t*)sqlite3_column_text16(stmtAfter, 0);
			wstring nextDep = (const wchar_t*)sqlite3_column_text16(stmtAfter, 1);
			if (newToCity != nextFromCity) {
				wcout << L"Невозможная пересадка: новый рейс прилетает в «" << newToCity
					<< L"», а следующий вылетает из «" << nextFromCity << L"»." << endl;
				sqlite3_finalize(stmtAfter);
				return;
			}
			sqlite3_stmt* stmtTime;
			sqlite3_prepare_v2(db, "SELECT strftime('%Y-%m-%d %H:%M', ?, '+30 minutes');", -1, &stmtTime, nullptr);
			sqlite3_bind_text16(stmtTime, 1, newArr.c_str(), -1, SQLITE_STATIC);
			wstring minDep;
			if (sqlite3_step(stmtTime) == SQLITE_ROW)
				minDep = (const wchar_t*)sqlite3_column_text16(stmtTime, 0);
			sqlite3_finalize(stmtTime);
			if (nextDep < minDep) {
				wcout << L"Недостаточно времени на пересадку (минимум 30 мин)." << endl;
				sqlite3_finalize(stmtAfter);
				return;
			}
		}
		sqlite3_finalize(stmtAfter);
		// --- Конец проверки пересадок ---

		// Парсим классы
		vector<pair<wstring, int>> classes; // {название, макс мест}
		wstringstream wss(classTypes);
		wstring token;
		while (getline(wss, token, L',')) {
			size_t colon = token.find(L':');
			if (colon != wstring::npos) {
				wstring cls = token.substr(0, colon);
				int     cnt = stoi(token.substr(colon + 1));
				classes.push_back({ cls, cnt });
			}
		}

		// Считаем занятые места по каждому классу
		vector<int> takenPerClass(classes.size(), 0);
		{
			sqlite3_stmt* stmtCls;
			sqlite3_prepare_v2(db,
				"SELECT class_type, COUNT(*) FROM tickets WHERE flight_id = ? GROUP BY class_type;",
				-1, &stmtCls, nullptr);
			sqlite3_bind_int(stmtCls, 1, flightId);
			while (sqlite3_step(stmtCls) == SQLITE_ROW) {
				wstring cls = (const wchar_t*)sqlite3_column_text16(stmtCls, 0);
				int     cnt = sqlite3_column_int(stmtCls, 1);
				for (int i = 0; i < (int)classes.size(); i++) {
					if (classes[i].first == cls) {
						takenPerClass[i] = cnt;
						break;
					}
				}
			}
			sqlite3_finalize(stmtCls);
		}

		// Показываем классы со свободными местами
		wcout << L"\nДоступные классы:" << endl;
		bool anyFree = false;
		for (int i = 0; i < (int)classes.size(); i++) {
			int free = classes[i].second - takenPerClass[i];
			wcout << L"  " << (i + 1) << L". " << classes[i].first
				<< L" — " << free << L" из " << classes[i].second << L" мест свободно";
			if (free <= 0) wcout << L"  [НЕТ МЕСТ]";
			else anyFree = true;
			wcout << endl;
		}

		if (!anyFree) {
			wcout << L"На этом рейсе нет свободных мест ни в одном классе." << endl;
			return;
		}

		wcout << L"Выберите класс: ";
		int classChoice;
		secure_cin_int(&classChoice);

		if (classChoice < 1 || classChoice >(int)classes.size()) {
			wcout << L"Неверный выбор класса." << endl;
			return;
		}

		int freeInClass = classes[classChoice - 1].second - takenPerClass[classChoice - 1];
		if (freeInClass <= 0) {
			wcout << L"В классе «" << classes[classChoice - 1].first << L"» нет свободных мест." << endl;
			return;
		}

		wstring selectedClass = classes[classChoice - 1].first;

		// Вес багажа
		wcout << L"Введите вес багажа (кг, 0 если нет): ";
		double baggageKg;
		wcin >> baggageKg;
		wcin.ignore();
		if (baggageKg < 0) baggageKg = 0;

		// Считаем цену
		double flightPrice = 0;
		sqlite3_stmt* stmtPrice;
		sqlite3_prepare_v2(db, "SELECT price FROM flights WHERE id = ?;", -1, &stmtPrice, nullptr);
		sqlite3_bind_int(stmtPrice, 1, flightId);
		if (sqlite3_step(stmtPrice) == SQLITE_ROW)
			flightPrice = sqlite3_column_double(stmtPrice, 0);
		sqlite3_finalize(stmtPrice);

		double baggageFee = (baggageKg > 20.0) ? (baggageKg - 20.0) * 100.0 : 0.0;
		double totalPrice = flightPrice + baggageFee;

		wcout << L"\n--- Итог ---" << endl;
		wcout << L"  Класс:         " << selectedClass << endl;
		wcout << L"  Багаж:         " << baggageKg << L" кг";
		if (baggageFee > 0)
			wcout << L" (доплата: " << baggageFee << L" руб.)";
		wcout << endl;
		wcout << L"  Итоговая цена: " << totalPrice << L" руб." << endl;
		wcout << L"Подтвердить покупку? (1 = да, 0 = нет): ";
		int confirm;
		secure_cin_int(&confirm);
		if (confirm != 1) {
			wcout << L"Покупка отменена." << endl;
			return;
		}

		// Новый id
		int newId = 1;
		sqlite3_stmt* stmtId;
		sqlite3_prepare_v2(db, "SELECT MAX(id) FROM tickets;", -1, &stmtId, nullptr);
		if (sqlite3_step(stmtId) == SQLITE_ROW && sqlite3_column_type(stmtId, 0) != SQLITE_NULL)
			newId = sqlite3_column_int(stmtId, 0) + 1;
		sqlite3_finalize(stmtId);

		sqlite3_stmt* stmt;
		sqlite3_prepare_v2(db,
			"INSERT INTO tickets (id, passenger_id, flight_id, boarded, class_type, baggage_kg, total_price) "
			"VALUES (?, ?, ?, 0, ?, ?, ?);",
			-1, &stmt, nullptr);
		sqlite3_bind_int(stmt, 1, newId);
		sqlite3_bind_int(stmt, 2, selectedClient->id);
		sqlite3_bind_int(stmt, 3, flightId);
		sqlite3_bind_text16(stmt, 4, selectedClass.c_str(), -1, SQLITE_STATIC);
		sqlite3_bind_double(stmt, 5, baggageKg);
		sqlite3_bind_double(stmt, 6, totalPrice);

		if (sqlite3_step(stmt) == SQLITE_DONE)
			wcout << L"Билет куплен! (#" << newId << L")" << endl;
		else
			wcerr << L"Ошибка покупки: " << sqlite3_errmsg(db) << endl;

		sqlite3_finalize(stmt);
	}
	void deletePassengerFromFlight() {
		// Показываем билеты текущего клиента
		const char* sql = R"(
        SELECT t.id, f.id, d.from_city, d.to_city, f.departure, t.boarded
        FROM tickets t
        JOIN flights    f ON f.id = t.flight_id
        JOIN directions d ON d.id = f.direction_id
        WHERE t.passenger_id = ?;
    )";

		sqlite3_stmt* stmt;
		sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
		sqlite3_bind_int(stmt, 1, selectedClient->id);

		wcout << L"\n=== ВАШИ БИЛЕТЫ ===" << endl;
		bool any = false;
		while (sqlite3_step(stmt) == SQLITE_ROW) {
			any = true;
			int     ticketId = sqlite3_column_int(stmt, 0);
			int     flightId = sqlite3_column_int(stmt, 1);
			wstring from = (const wchar_t*)sqlite3_column_text16(stmt, 2);
			wstring to = (const wchar_t*)sqlite3_column_text16(stmt, 3);
			wstring dep = (const wchar_t*)sqlite3_column_text16(stmt, 4);
			bool    boarded = sqlite3_column_int(stmt, 5);

			wcout << L"Билет #" << ticketId
				<< L" | Рейс #" << flightId
				<< L" | " << from << L" -> " << to
				<< L" | " << dep;
			if (boarded) wcout << L" [НА БОРТУ]";
			wcout << endl;
		}
		sqlite3_finalize(stmt);

		if (!any) {
			wcout << L"У вас нет билетов." << endl;
			return;
		}

		wcout << L"\nВведите номер билета для сдачи: ";
		int ticketId;
		secure_cin_int(&ticketId);

		// Нельзя сдать билет если уже на борту
		sqlite3_stmt* stmtB;
		sqlite3_prepare_v2(db,
			"SELECT boarded FROM tickets WHERE id = ? AND passenger_id = ?;",
			-1, &stmtB, nullptr);
		sqlite3_bind_int(stmtB, 1, ticketId);
		sqlite3_bind_int(stmtB, 2, selectedClient->id);

		if (sqlite3_step(stmtB) != SQLITE_ROW) {
			wcout << L"Билет не найден или не принадлежит вам." << endl;
			sqlite3_finalize(stmtB);
			return;
		}
		bool boarded = sqlite3_column_int(stmtB, 0);
		sqlite3_finalize(stmtB);

		if (boarded) {
			wcout << L"Нельзя сдать билет: пассажир уже на борту." << endl;
			return;
		}

		sqlite3_stmt* stmtDel;
		sqlite3_prepare_v2(db,
			"DELETE FROM tickets WHERE id = ? AND passenger_id = ?;",
			-1, &stmtDel, nullptr);
		sqlite3_bind_int(stmtDel, 1, ticketId);
		sqlite3_bind_int(stmtDel, 2, selectedClient->id);
		sqlite3_step(stmtDel);

		wcout << L"Билет сдан." << endl;
		sqlite3_finalize(stmtDel);
	}
	void showMyTickets() {
		const char* sql = R"(
        SELECT t.id, d.from_city, d.to_city,
               f.departure, f.arrival,
               t.class_type, t.baggage_kg, t.total_price,
               t.boarded, f.delayed
        FROM tickets t
        JOIN flights    f ON f.id = t.flight_id
        JOIN directions d ON d.id = f.direction_id
        WHERE t.passenger_id = ?
        ORDER BY f.departure;
    )";

		sqlite3_stmt* stmt;
		if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
			wcerr << L"Ошибка запроса: " << sqlite3_errmsg(db) << endl;
			return;
		}
		sqlite3_bind_int(stmt, 1, selectedClient->id);

		wcout << L"\n=== МОИ БИЛЕТЫ ===" << endl;
		bool any = false;
		while (sqlite3_step(stmt) == SQLITE_ROW) {
			any = true;
			int     ticketId = sqlite3_column_int(stmt, 0);
			wstring from = (const wchar_t*)sqlite3_column_text16(stmt, 1);
			wstring to = (const wchar_t*)sqlite3_column_text16(stmt, 2);
			wstring dep = (const wchar_t*)sqlite3_column_text16(stmt, 3);
			wstring arr = (const wchar_t*)sqlite3_column_text16(stmt, 4);
			wstring classType = (const wchar_t*)sqlite3_column_text16(stmt, 5);
			double  baggage = sqlite3_column_double(stmt, 6);
			double  price = sqlite3_column_double(stmt, 7);
			bool    boarded = sqlite3_column_int(stmt, 8);
			bool    delayed = sqlite3_column_int(stmt, 9);

			double baggageFee = (baggage > 20.0) ? (baggage - 20.0) * 100.0 : 0.0;

			wcout << L"--------------------------------------------" << endl;
			wcout << L"Билет #" << ticketId;
			if (boarded) wcout << L"  [НА БОРТУ]";
			if (delayed) wcout << L"  [РЕЙС ЗАДЕРЖАН]";
			wcout << endl;
			wcout << L"  Маршрут: " << from << L" -> " << to << endl;
			wcout << L"  Вылет:   " << dep << endl;
			wcout << L"  Прилет:  " << arr << endl;
			wcout << L"  Класс:   " << classType << endl;
			wcout << L"  Багаж:   " << baggage << L" кг";
			if (baggageFee > 0)
				wcout << L" (доплата: " << baggageFee << L" руб.)";
			wcout << endl;
			wcout << L"  Цена:    " << price << L" руб." << endl;
		}
		if (!any) wcout << L"У вас нет купленных билетов." << endl;
		wcout << L"--------------------------------------------" << endl;

		sqlite3_finalize(stmt);
	}

	void boarding() {
		sqlite3_stmt* stmtNearest;
		sqlite3_prepare_v2(db, R"(
        SELECT f.id, d.from_city, d.to_city, f.departure, f.arrival,
               f.price, f.delayed, a.total_seats,
               (SELECT COUNT(*) FROM tickets WHERE flight_id = f.id) AS total_tickets
        FROM flights f
        JOIN directions d ON d.id = f.direction_id
        JOIN airplanes  a ON a.id = f.airplane_id
        ORDER BY f.departure ASC
        LIMIT 1;
    )", -1, &stmtNearest, nullptr);

		if (sqlite3_step(stmtNearest) != SQLITE_ROW) {
			wcout << L"Нет доступных рейсов для посадки." << endl;
			sqlite3_finalize(stmtNearest);
			return;
		}

		int     flightId = sqlite3_column_int(stmtNearest, 0);
		wstring from = (const wchar_t*)sqlite3_column_text16(stmtNearest, 1);
		wstring to = (const wchar_t*)sqlite3_column_text16(stmtNearest, 2);
		wstring departure = (const wchar_t*)sqlite3_column_text16(stmtNearest, 3);
		wstring arrival = (const wchar_t*)sqlite3_column_text16(stmtNearest, 4);
		double  price = sqlite3_column_double(stmtNearest, 5);
		bool    wasDelayed = sqlite3_column_int(stmtNearest, 6);
		int     totalSeats = sqlite3_column_int(stmtNearest, 7);
		int     totalTickets = sqlite3_column_int(stmtNearest, 8);
		sqlite3_finalize(stmtNearest);

		wcout << L"\n=== БЛИЖАЙШИЙ РЕЙС ===" << endl;
		wcout << L"  Рейс #" << flightId << endl;
		wcout << L"  Маршрут: " << from << L" -> " << to << endl;
		wcout << L"  Вылет:   " << departure << endl;
		wcout << L"  Прилет:  " << arrival << endl;
		if (wasDelayed) wcout << L"  Статус:  [ЗАДЕРЖАН]" << endl;
		wcout << L"  Пассажиров: " << totalTickets << endl;

		sqlite3_stmt* stmtPass;
		sqlite3_prepare_v2(db, R"(
        SELECT t.id, c.name, t.class_type, t.baggage_kg
        FROM tickets t
        JOIN clients c ON c.id = t.passenger_id
        WHERE t.flight_id = ?
        ORDER BY c.name;
    )", -1, &stmtPass, nullptr);
		sqlite3_bind_int(stmtPass, 1, flightId);

		wcout << L"\n--- Список пассажиров ---" << endl;
		bool any = false;
		while (sqlite3_step(stmtPass) == SQLITE_ROW) {
			any = true;
			int     ticketId = sqlite3_column_int(stmtPass, 0);
			wstring name = (const wchar_t*)sqlite3_column_text16(stmtPass, 1);
			wstring classType = (const wchar_t*)sqlite3_column_text16(stmtPass, 2);
			double  baggage = sqlite3_column_double(stmtPass, 3);

			wcout << L"  Билет #" << ticketId
				<< L" | " << name
				<< L" | " << classType
				<< L" | багаж: " << baggage << L" кг"
				<< endl;
		}
		sqlite3_finalize(stmtPass);

		if (!any) wcout << L"Пассажиров нет." << endl;

		wcout << L"\n1. Выполнить вылет" << endl;
		wcout << L"0. Отмена" << endl;
		wcout << L"Ваш выбор: ";
		int choice;
		secure_cin_int(&choice);

		if (choice == 0) return;

		if (choice == 1) {
			wcout << L"Подтвердить вылет рейса #" << flightId
				<< L" (" << from << L" -> " << to << L")? (1 = да, 0 = нет): ";
			int confirm;
			secure_cin_int(&confirm);
			if (confirm != 1) { wcout << L"Вылет отменён." << endl; return; }

			// Считаем точную выручку (с учётом доплат за багаж) из таблицы tickets
			double revenue = 0;
			sqlite3_stmt* stmtRev;
			sqlite3_prepare_v2(db,
				"SELECT SUM(total_price) FROM tickets WHERE flight_id = ?;",
				-1, &stmtRev, nullptr);
			sqlite3_bind_int(stmtRev, 1, flightId);
			if (sqlite3_step(stmtRev) == SQLITE_ROW && sqlite3_column_type(stmtRev, 0) != SQLITE_NULL)
				revenue = sqlite3_column_double(stmtRev, 0);
			sqlite3_finalize(stmtRev);

			// Текущее время
			time_t now = time(nullptr);
			char   buf[20];
			tm     tmBuf;
			localtime_s(&tmBuf, &now);
			strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", &tmBuf);
			string departedAt(buf);

			// Новый id в истории
			int histId = 1;
			sqlite3_stmt* stmtHId;
			sqlite3_prepare_v2(db, "SELECT MAX(id) FROM flight_history;", -1, &stmtHId, nullptr);
			if (sqlite3_step(stmtHId) == SQLITE_ROW && sqlite3_column_type(stmtHId, 0) != SQLITE_NULL)
				histId = sqlite3_column_int(stmtHId, 0) + 1;
			sqlite3_finalize(stmtHId);

			// Пишем в историю с точной выручкой
			sqlite3_stmt* stmtHist;
			sqlite3_prepare_v2(db,
				"INSERT INTO flight_history "
				"(id, flight_id_orig, from_city, to_city, departure, arrival, "
				" price, total_seats, tickets_sold, boarded_count, not_boarded, delayed, departed_at, revenue) "
				"VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, 0, ?, ?, ?);",
				-1, &stmtHist, nullptr);
			sqlite3_bind_int(stmtHist, 1, histId);
			sqlite3_bind_int(stmtHist, 2, flightId);
			sqlite3_bind_text16(stmtHist, 3, from.c_str(), -1, SQLITE_STATIC);
			sqlite3_bind_text16(stmtHist, 4, to.c_str(), -1, SQLITE_STATIC);
			sqlite3_bind_text16(stmtHist, 5, departure.c_str(), -1, SQLITE_STATIC);
			sqlite3_bind_text16(stmtHist, 6, arrival.c_str(), -1, SQLITE_STATIC);
			sqlite3_bind_double(stmtHist, 7, price);
			sqlite3_bind_int(stmtHist, 8, totalSeats);
			sqlite3_bind_int(stmtHist, 9, totalTickets);
			sqlite3_bind_int(stmtHist, 10, totalTickets);   // boarded_count = все билеты
			sqlite3_bind_int(stmtHist, 11, wasDelayed);
			sqlite3_bind_text(stmtHist, 12, departedAt.c_str(), -1, SQLITE_STATIC);
			sqlite3_bind_double(stmtHist, 13, revenue);
			sqlite3_step(stmtHist);
			sqlite3_finalize(stmtHist);

			// Удаляем билеты и рейс
			sqlite3_stmt* stmtDelT;
			sqlite3_prepare_v2(db, "DELETE FROM tickets WHERE flight_id = ?;", -1, &stmtDelT, nullptr);
			sqlite3_bind_int(stmtDelT, 1, flightId);
			sqlite3_step(stmtDelT);
			sqlite3_finalize(stmtDelT);

			sqlite3_stmt* stmtDelF;
			sqlite3_prepare_v2(db, "DELETE FROM flights WHERE id = ?;", -1, &stmtDelF, nullptr);
			sqlite3_bind_int(stmtDelF, 1, flightId);
			sqlite3_step(stmtDelF);
			sqlite3_finalize(stmtDelF);

			for (auto it = availableFlights.begin(); it != availableFlights.end(); ++it) {
				if ((*it)->id == flightId) {
					delete* it;
					availableFlights.erase(it);
					break;
				}
			}

			wcout << L"\n===========================================" << endl;
			wcout << L"  ВЫЛЕТ ВЫПОЛНЕН" << endl;
			wcout << L"  Рейс #" << flightId << L": " << from << L" -> " << to << endl;
			wcout << L"  Вылет по расписанию: " << departure << endl;
			wcout << L"  Фактический вылет:   " << departedAt.c_str() << endl;
			wcout << L"  Мест в самолёте:     " << totalSeats << endl;
			wcout << L"  Пассажиров на борту: " << totalTickets << endl;
			wcout << L"  Выручка:             " << revenue << L" руб." << endl;
			wcout << L"===========================================" << endl;
		}
	}
	void delayFlight() {
		showAllFlights();

		wcout << L"\nВведите номер рейса для задержки: ";
		int flightId;
		secure_cin_int(&flightId);

		// Проверяем что рейс существует
		sqlite3_stmt* stmtCheck;
		sqlite3_prepare_v2(db,
			"SELECT id FROM flights WHERE id = ?;",
			-1, &stmtCheck, nullptr);
		sqlite3_bind_int(stmtCheck, 1, flightId);

		if (sqlite3_step(stmtCheck) != SQLITE_ROW) {
			wcout << L"Рейс не найден." << endl;
			sqlite3_finalize(stmtCheck);
			return;
		}
		sqlite3_finalize(stmtCheck);

		// Сдвигаем вылет и прилет на 1 час через sqlite datetime
		sqlite3_stmt* stmt;
		sqlite3_prepare_v2(db,
			"UPDATE flights SET "
			"  departure = strftime('%Y-%m-%d %H:%M', departure, '+1 hour'), "
			"  arrival   = strftime('%Y-%m-%d %H:%M', arrival,   '+1 hour'), "
			"  delayed   = 1 "
			"WHERE id = ?;",
			-1, &stmt, nullptr);
		sqlite3_bind_int(stmt, 1, flightId);
		sqlite3_step(stmt);
		sqlite3_finalize(stmt);

		// Показываем новое время
		sqlite3_stmt* stmtShow;
		sqlite3_prepare_v2(db,
			"SELECT departure, arrival FROM flights WHERE id = ?;",
			-1, &stmtShow, nullptr);
		sqlite3_bind_int(stmtShow, 1, flightId);

		if (sqlite3_step(stmtShow) == SQLITE_ROW) {
			wstring dep = (const wchar_t*)sqlite3_column_text16(stmtShow, 0);
			wstring arr = (const wchar_t*)sqlite3_column_text16(stmtShow, 1);
			wcout << L"Рейс #" << flightId << L" задержан на 1 час." << endl;
			wcout << L"  Новый вылет:  " << dep << endl;
			wcout << L"  Новый прилет: " << arr << endl;
		}
		sqlite3_finalize(stmtShow);
	}
	void showStatistics() {
		sqlite3_stmt* stmtCount;
		sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM flight_history;", -1, &stmtCount, nullptr);
		if (sqlite3_step(stmtCount) == SQLITE_ROW && sqlite3_column_int(stmtCount, 0) == 0) {
			wcout << L"История вылетов пуста." << endl;
			sqlite3_finalize(stmtCount);
			return;
		}
		sqlite3_finalize(stmtCount);

		sqlite3_stmt* stmtList;
		sqlite3_prepare_v2(db, R"(
        SELECT id, from_city, to_city, departure, departed_at, tickets_sold, revenue
        FROM flight_history
        ORDER BY departed_at DESC;
    )", -1, &stmtList, nullptr);

		wcout << L"\n=== ИСТОРИЯ ВЫЛЕТОВ ===" << endl;
		while (sqlite3_step(stmtList) == SQLITE_ROW) {
			int     id = sqlite3_column_int(stmtList, 0);
			wstring from = (const wchar_t*)sqlite3_column_text16(stmtList, 1);
			wstring to = (const wchar_t*)sqlite3_column_text16(stmtList, 2);
			wstring departure = (const wchar_t*)sqlite3_column_text16(stmtList, 3);
			wstring departedAt = (const wchar_t*)sqlite3_column_text16(stmtList, 4);
			int     tickets = sqlite3_column_int(stmtList, 5);
			double  revenue = sqlite3_column_double(stmtList, 6);

			wcout << L"  [" << id << L"] " << from << L" -> " << to
				<< L" | По расписанию: " << departure
				<< L" | Вылетел: " << departedAt
				<< L" | Пассажиров: " << tickets
				<< L" | Выручка: " << revenue << L" руб."
				<< endl;
		}
		sqlite3_finalize(stmtList);

		wcout << L"\nВведите ID записи для подробностей (0 = отмена): ";
		int histId;
		secure_cin_int(&histId);
		if (histId == 0) return;

		sqlite3_stmt* stmt;
		sqlite3_prepare_v2(db, R"(
        SELECT from_city, to_city, departure, arrival, departed_at,
               price, total_seats, tickets_sold, boarded_count,
               not_boarded, delayed, revenue
        FROM flight_history
        WHERE id = ?;
    )", -1, &stmt, nullptr);
		sqlite3_bind_int(stmt, 1, histId);

		if (sqlite3_step(stmt) != SQLITE_ROW) {
			wcout << L"Запись не найдена." << endl;
			sqlite3_finalize(stmt);
			return;
		}

		wstring from = (const wchar_t*)sqlite3_column_text16(stmt, 0);
		wstring to = (const wchar_t*)sqlite3_column_text16(stmt, 1);
		wstring departure = (const wchar_t*)sqlite3_column_text16(stmt, 2);
		wstring arrival = (const wchar_t*)sqlite3_column_text16(stmt, 3);
		wstring departedAt = (const wchar_t*)sqlite3_column_text16(stmt, 4);
		double  price = sqlite3_column_double(stmt, 5);
		int     totalSeats = sqlite3_column_int(stmt, 6);
		int     ticketsSold = sqlite3_column_int(stmt, 7);
		int     boarded = sqlite3_column_int(stmt, 8);
		int     notBoarded = sqlite3_column_int(stmt, 9);
		bool    wasDelayed = sqlite3_column_int(stmt, 10);
		double  revenue = sqlite3_column_double(stmt, 11);
		sqlite3_finalize(stmt);

		wcout << L"\n=== ДЕТАЛИ ВЫЛЕТА [" << histId << L"] ===" << endl;
		wcout << L"  Маршрут:             " << from << L" -> " << to << endl;
		wcout << L"  Вылет по расписанию: " << departure << endl;
		wcout << L"  Прилет:              " << arrival << endl;
		//wcout << L"  Фактический вылет:   " << departedAt << endl;
		wcout << L"  Статус:              " << (wasDelayed ? L"Был задержан" : L"По расписанию") << endl;
		wcout << L"  ----------------------------------------" << endl;
		wcout << L"  Мест в самолёте:     " << totalSeats << endl;
		wcout << L"  Продано билетов:     " << ticketsSold << endl;
		wcout << L"  Свободных мест:      " << (totalSeats - ticketsSold) << endl;
		wcout << L"  Пассажиров на борту: " << boarded << endl;
		if (notBoarded > 0)
			wcout << L"  Не явились:          " << notBoarded << endl;
		wcout << L"  Цена билета:         " << price << L" руб." << endl;
		wcout << L"  Выручка (с багажом): " << revenue << L" руб." << endl;
	}
	void addFlight() {
		// Показываем доступные направления
		sqlite3_stmt* stmtDir;
		sqlite3_prepare_v2(db,
			"SELECT id, from_city, to_city FROM directions;",
			-1, &stmtDir, nullptr);

		wcout << L"\n=== ДОСТУПНЫЕ НАПРАВЛЕНИЯ ===" << endl;
		bool anyDir = false;
		while (sqlite3_step(stmtDir) == SQLITE_ROW) {
			anyDir = true;
			int     id = sqlite3_column_int(stmtDir, 0);
			wstring from = (const wchar_t*)sqlite3_column_text16(stmtDir, 1);
			wstring to = (const wchar_t*)sqlite3_column_text16(stmtDir, 2);
			wcout << L"  " << id << L". " << from << L" -> " << to << endl;
		}
		sqlite3_finalize(stmtDir);

		if (!anyDir) { wcout << L"Направлений нет." << endl; return; }

		wcout << L"Выберите направление: ";
		int directionId;
		secure_cin_int(&directionId);

		sqlite3_stmt* stmtDirCheck;
		sqlite3_prepare_v2(db,
			"SELECT id FROM directions WHERE id = ?;",
			-1, &stmtDirCheck, nullptr);
		sqlite3_bind_int(stmtDirCheck, 1, directionId);
		if (sqlite3_step(stmtDirCheck) != SQLITE_ROW) {
			wcout << L"Направление не найдено." << endl;
			sqlite3_finalize(stmtDirCheck);
			return;
		}
		sqlite3_finalize(stmtDirCheck);

		// Показываем доступные самолёты
		sqlite3_stmt* stmtPlane;
		sqlite3_prepare_v2(db,
			"SELECT id, total_seats, class_types FROM airplanes;",
			-1, &stmtPlane, nullptr);

		wcout << L"\n=== ДОСТУПНЫЕ САМОЛЁТЫ ===" << endl;
		bool anyPlane = false;
		while (sqlite3_step(stmtPlane) == SQLITE_ROW) {
			anyPlane = true;
			int     id = sqlite3_column_int(stmtPlane, 0);
			int     seats = sqlite3_column_int(stmtPlane, 1);
			wstring classes = (const wchar_t*)sqlite3_column_text16(stmtPlane, 2);
			wcout << L"  " << id << L". Самолёт #" << id
				<< L" | Мест: " << seats
				<< L" | Классы: " << classes << endl;
		}
		sqlite3_finalize(stmtPlane);

		if (!anyPlane) { wcout << L"Самолётов нет." << endl; return; }

		wcout << L"Выберите самолёт: ";
		int airplaneId;
		secure_cin_int(&airplaneId);

		sqlite3_stmt* stmtPlaneCheck;
		sqlite3_prepare_v2(db,
			"SELECT id FROM airplanes WHERE id = ?;",
			-1, &stmtPlaneCheck, nullptr);
		sqlite3_bind_int(stmtPlaneCheck, 1, airplaneId);
		if (sqlite3_step(stmtPlaneCheck) != SQLITE_ROW) {
			wcout << L"Самолёт не найден." << endl;
			sqlite3_finalize(stmtPlaneCheck);
			return;
		}
		sqlite3_finalize(stmtPlaneCheck);

		// Получаем текущее время в виде wstring
		time_t now = time(nullptr);
		tm     tmNow;
		localtime_s(&tmNow, &now);
		char bufNow[20];
		strftime(bufNow, sizeof(bufNow), "%Y-%m-%d %H:%M", &tmNow);
		wstring nowW;
		for (int i = 0; bufNow[i]; i++)
			nowW += (wchar_t)bufNow[i];

		// Ввод вылета
		wcout << L"Введите дату/время вылета (YYYY-MM-DD HH:MM): ";
		wcin.ignore();
		wstring departure;
		getline(wcin, departure);
		wcout << L"Q" << departure << L"Q" << endl;
		if (departure <= nowW) {
			wcout << L"Время вылета не может быть в прошлом или настоящем." << endl;
			return;
		}

		// Ввод прилёта
		wcout << L"Введите дату/время прилёта (YYYY-MM-DD HH:MM): ";
		wstring arrival;
		getline(wcin, arrival);
		
		if (arrival <= departure) {
			wcout << L"Время прилёта должно быть позже времени вылета." << endl;
			return;
		}

		// Ввод цены
		wcout << L"Введите цену билета (руб.): ";
		double price;
		wcin >> price;
		wcin.ignore();

		if (price < 0) { wcout << L"Цена не может быть отрицательной." << endl; return; }

		// Генерируем новый id
		int newId = 1;
		sqlite3_stmt* stmtId;
		sqlite3_prepare_v2(db, "SELECT MAX(id) FROM flights;", -1, &stmtId, nullptr);
		if (sqlite3_step(stmtId) == SQLITE_ROW && sqlite3_column_type(stmtId, 0) != SQLITE_NULL)
			newId = sqlite3_column_int(stmtId, 0) + 1;
		sqlite3_finalize(stmtId);

		// Вставляем рейс
		sqlite3_stmt* stmt;
		sqlite3_prepare_v2(db,
			"INSERT INTO flights (id, direction_id, airplane_id, departure, arrival, price, delayed) "
			"VALUES (?, ?, ?, ?, ?, ?, 0);",
			-1, &stmt, nullptr);
		sqlite3_bind_int(stmt, 1, newId);
		sqlite3_bind_int(stmt, 2, directionId);
		sqlite3_bind_int(stmt, 3, airplaneId);
		sqlite3_bind_text16(stmt, 4, departure.c_str(), -1, SQLITE_STATIC);
		sqlite3_bind_text16(stmt, 5, arrival.c_str(), -1, SQLITE_STATIC);
		sqlite3_bind_double(stmt, 6, price);

		if (sqlite3_step(stmt) == SQLITE_DONE) {
			availableFlights.push_back(
				new Flight(newId, directionId, airplaneId, departure, arrival, price));
			wcout << L"\nРейс #" << newId << L" успешно добавлен!" << endl;
		}
		else {
			wcerr << L"Ошибка добавления рейса: " << sqlite3_errmsg(db) << endl;
		}
		sqlite3_finalize(stmt);
	}
	void showPassengerTickets() {};

	void getClient() {
		wcout << L"Логин: ";
		wstring login;
		wcin >> login;
		wcout << L"Пароль: ";
		wstring password;
		wcin >> password;

		const char* sql = "SELECT id, name, age FROM clients WHERE login = ? AND password = ?;";
		sqlite3_stmt* stmt;

		if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
			wcerr << L"Ошибка запроса: " << sqlite3_errmsg(db) << endl;
			return;
		}

		sqlite3_bind_text16(stmt, 1, login.c_str(), -1, SQLITE_STATIC);
		sqlite3_bind_text16(stmt, 2, password.c_str(), -1, SQLITE_STATIC);

		if (sqlite3_step(stmt) == SQLITE_ROW) {
			int     id = sqlite3_column_int(stmt, 0);
			wstring name = (const wchar_t*)sqlite3_column_text16(stmt, 1);
			int     age = sqlite3_column_int(stmt, 2);

			if (selectedClient != nullptr)
				delete selectedClient;

			selectedClient = new Client2(id, name, age);
			wcout << L"Добро пожаловать, " << name << L"!" << endl;
		}
		else {
			wcout << L"Неверный логин или пароль." << endl;
		}

		sqlite3_finalize(stmt);
		waitForKey();
	}
	void registerClient() {
		wstring name, login, password;
		int age;

		wcout << L"ФИО: ";
		getline(wcin, name);

		wcout << L"Возраст: ";
		secure_cin_int(&age);
		//wcin.ignore();

		wcout << L"Логин: ";
		wcin >> login;

		// Проверка: логин уже занят?
		sqlite3_stmt* stmtCheck;
		sqlite3_prepare_v2(db, "SELECT id FROM clients WHERE login = ?;", -1, &stmtCheck, nullptr);
		sqlite3_bind_text16(stmtCheck, 1, login.c_str(), -1, SQLITE_STATIC);

		if (sqlite3_step(stmtCheck) == SQLITE_ROW) {
			wcout << L"Пользователь с таким логином уже существует." << endl;
			sqlite3_finalize(stmtCheck);
			return;
		}
		sqlite3_finalize(stmtCheck);

		wcout << L"Пароль: ";
		wcin >> password;

		// Получаем новый id
		int newId = 1;
		sqlite3_stmt* stmtId;
		sqlite3_prepare_v2(db, "SELECT MAX(id) FROM clients;", -1, &stmtId, nullptr);
		if (sqlite3_step(stmtId) == SQLITE_ROW && sqlite3_column_type(stmtId, 0) != SQLITE_NULL)
			newId = sqlite3_column_int(stmtId, 0) + 1;
		sqlite3_finalize(stmtId);

		// Вставляем нового клиента
		const char* sql = "INSERT INTO clients (id, name, age, login, password) VALUES (?, ?, ?, ?, ?);";
		sqlite3_stmt* stmt;
		sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
		sqlite3_bind_int(stmt, 1, newId);
		sqlite3_bind_text16(stmt, 2, name.c_str(), -1, SQLITE_STATIC);
		sqlite3_bind_int(stmt, 3, age);
		sqlite3_bind_text16(stmt, 4, login.c_str(), -1, SQLITE_STATIC);
		sqlite3_bind_text16(stmt, 5, password.c_str(), -1, SQLITE_STATIC);

		if (sqlite3_step(stmt) == SQLITE_DONE) {
			wcout << L"Регистрация прошла успешно! Теперь войдите в систему." << endl;
		}
		else {
			wcerr << L"Ошибка регистрации: " << sqlite3_errmsg(db) << endl;
		}

		sqlite3_finalize(stmt);
		waitForKey();
	}

	void openSession() {
		while (true) {
			system("cls");
			wcout << L"\n========================================" << endl;
			wcout << L"        СИМУЛЯТОР АЭРОПОРТА" << endl;
			wcout << L"========================================" << endl;
			wcout << L"1. Показать все рейсы" << endl;
			wcout << L"2. Купить билет на рейс" << endl;
			wcout << L"3. Продать билет на рейс" << endl;
			wcout << L"4. Посмотрть купленные билеты" << endl;
			wcout << L"================" << endl;
			wcout << L"5. Посадка на рейс" << endl;
			wcout << L"6. Задержать рейс" << endl;
			wcout << L"7. Статистика" << endl;
			//wcout << L"8. Добавить рейс" << endl;
			wcout << L"0. Выход" << endl;
			wcout << L"========================================" << endl;
			wcout << L"Ваш выбор: ";

			int choice;
			secure_cin_int(&choice);

			if (choice == 0) {
				wcout << L"До свидания!" << endl;
				delete selectedClient;
				selectedClient = nullptr;
				break;
			}

			switch (choice) {
			case 1:
				showAllFlights();
				break;
			case 2:
				addPassengerToFlight();
				break;
			case 3:
				deletePassengerFromFlight();
				break;
			case 4:
				showMyTickets();
				break;
			case 5:
				boarding();
				break;
			case 6:
				delayFlight();
				break;
			case 7:
				showStatistics();
				break;
			//case 8:
				//addFlight();
				//break;
			default:
				wcout << L"Неверный выбор!" << endl;
			}

			wcout << L"\nНажмите любую клавишу для продолжения..." << endl;
			_getch();
		}
	}

	bool createTables() {
		const char* sql = R"(
        CREATE TABLE IF NOT EXISTS directions (
            id        INTEGER PRIMARY KEY,
            from_city TEXT NOT NULL,
            to_city   TEXT NOT NULL
        );
        CREATE TABLE IF NOT EXISTS airplanes (
            id          INTEGER PRIMARY KEY,
            total_seats INTEGER NOT NULL,
            class_types TEXT NOT NULL
        );
        CREATE TABLE IF NOT EXISTS clients (
            id       INTEGER PRIMARY KEY,
            name     TEXT NOT NULL,
            age      INTEGER NOT NULL,
            login    TEXT NOT NULL UNIQUE,
            password TEXT NOT NULL
        );
        CREATE TABLE IF NOT EXISTS flights (
            id           INTEGER PRIMARY KEY,
            direction_id INTEGER NOT NULL,
            airplane_id  INTEGER NOT NULL,
            departure    TEXT NOT NULL,
            arrival      TEXT NOT NULL,
            price        REAL NOT NULL,
            delayed      INTEGER NOT NULL DEFAULT 0,
            FOREIGN KEY (direction_id) REFERENCES directions(id),
            FOREIGN KEY (airplane_id)  REFERENCES airplanes(id)
        );
        CREATE TABLE IF NOT EXISTS tickets (
            id           INTEGER PRIMARY KEY,
            passenger_id INTEGER NOT NULL,
            flight_id    INTEGER NOT NULL,
            boarded      INTEGER NOT NULL DEFAULT 0,
            class_type   TEXT NOT NULL,
            baggage_kg   REAL NOT NULL DEFAULT 0,
            total_price  REAL NOT NULL,
            FOREIGN KEY (passenger_id) REFERENCES clients(id),
            FOREIGN KEY (flight_id)    REFERENCES flights(id)
        );
        CREATE TABLE IF NOT EXISTS flight_history (
            id             INTEGER PRIMARY KEY,
            flight_id_orig INTEGER NOT NULL,
            from_city      TEXT NOT NULL,
            to_city        TEXT NOT NULL,
            departure      TEXT NOT NULL,
            arrival        TEXT NOT NULL,
            price          REAL NOT NULL,
            total_seats    INTEGER NOT NULL,
            tickets_sold   INTEGER NOT NULL,
            boarded_count  INTEGER NOT NULL,
            not_boarded    INTEGER NOT NULL,
            delayed        INTEGER NOT NULL DEFAULT 0,
            departed_at    TEXT NOT NULL,
            revenue        REAL NOT NULL DEFAULT 0
        );
    )";

		char* errMsg = nullptr;
		int rc = sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
		if (rc != SQLITE_OK) {
			wcerr << L"Ошибка создания таблиц: " << errMsg << endl;
			sqlite3_free(errMsg);
			return false;
		}
		return true;
	}
	bool insertTestData() {
		const char* sql = R"(
        INSERT INTO airplanes (id, total_seats, class_types) VALUES
            (1, 180, 'economy:150,business:30'),
            (2, 220, 'economy:170,business:40,first:10'),
            (3, 100, 'economy:100');

        INSERT INTO directions (id, from_city, to_city) VALUES
            (1, 'Moscow',          'Saint Petersburg'),
            (2, 'Saint Petersburg', 'Yekaterinburg'),
            (3, 'Yekaterinburg',    'Moscow');

        INSERT INTO flights (id, direction_id, airplane_id, departure, arrival, price) VALUES
            (1, 1, 1, '2026-05-15 15:00', '2026-05-15 18:00', 4500.0),
            (2, 2, 2, '2026-05-15 17:00', '2026-05-15 20:00', 5000.0),
            (3, 3, 3, '2026-05-15 21:00', '2026-05-15 23:00', 6700.0);
    )";

		char* errMsg = nullptr;
		int rc = sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
		if (rc != SQLITE_OK) {
			wcerr << L"Ошибка вставки тестовых данных: " << errMsg << endl;
			sqlite3_free(errMsg);
			return false;
		}
		return true;
	}
	void load() {
		const char* sql = R"(
        SELECT f.id, f.direction_id, f.airplane_id,
               f.departure, f.arrival, f.price
        FROM flights f;
    )";

		sqlite3_stmt* stmt;
		if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
			wcerr << L"Ошибка подготовки запроса load: " << sqlite3_errmsg(db) << endl;
			return;
		}

		for (Flight* f : availableFlights) delete f;
		availableFlights.clear();

		while (sqlite3_step(stmt) == SQLITE_ROW) {
			int     id = sqlite3_column_int(stmt, 0);
			int     directionId = sqlite3_column_int(stmt, 1);
			int     airplaneId = sqlite3_column_int(stmt, 2);
			wstring departure = (const wchar_t*)sqlite3_column_text16(stmt, 3);
			wstring arrival = (const wchar_t*)sqlite3_column_text16(stmt, 4);
			double  price = sqlite3_column_double(stmt, 5);

			availableFlights.push_back(new Flight(id, directionId, airplaneId, departure, arrival, price));
		}

		sqlite3_finalize(stmt);
		wcout << L"Данные загружены. Рейсов: " << availableFlights.size() << endl;
	}

public:
	Airport() : selectedClient(nullptr), db(nullptr) {}

	~Airport() {
		if (db) {
			sqlite3_close(db);
			db = nullptr;
		}

		for (Flight* f : availableFlights) {
			delete f;
		}
		availableFlights.clear();

		if (selectedClient != nullptr) {
			delete selectedClient;
			selectedClient = nullptr;
		}
	}

	
	void init() {
		int rc = sqlite3_open(dbName.c_str(), &db);
		if (rc != SQLITE_OK) {
			wcerr << L"Ошибка открытия базы данных: " << sqlite3_errmsg(db) << endl;
			sqlite3_close(db);
			db = nullptr;
			waitForKey();
			return;
		}

		sqlite3_stmt* checkStmt;
		const char* checkSql = "SELECT COUNT(*) FROM sqlite_master WHERE type='table' AND name='flights';";
		bool tablesExist = false;
		if (sqlite3_prepare_v2(db, checkSql, -1, &checkStmt, nullptr) == SQLITE_OK) {
			if (sqlite3_step(checkStmt) == SQLITE_ROW)
				tablesExist = sqlite3_column_int(checkStmt, 0) > 0;
			sqlite3_finalize(checkStmt);
		}

		if (!tablesExist) {
			wcout << L"База данных пуста. Создание таблиц..." << endl;
			if (!createTables()) {
				wcout << L"Ошибка создания таблиц!" << endl;
				waitForKey();
				return;
			}
			wcout << L"Таблицы созданы. Добавление тестовых данных..." << endl;
			if (!insertTestData()) {
				wcout << L"Ошибка добавления тестовых данных!" << endl;
				waitForKey();
				return;
			}
			wcout << L"Тестовые данные добавлены." << endl;
		}
		else {
			wcout << L"База данных найдена. Загрузка..." << endl;
		}

		load();
		waitForKey();
	}

	void run() {
		while (true) {
			system("cls");
			if (selectedClient != nullptr) {
				openSession();
			}
			else {
				wcout << L"\n=== АЭРОПОРТ ===" << endl;
				wcout << L"1. Войти" << endl;
				wcout << L"2. Регистрация" << endl;
				wcout << L"0. Выход" << endl;
				wcout << L"Ваш выбор: ";
				int choice;
				secure_cin_int(&choice);
				if (choice == 0) break;
				else if (choice == 1) getClient();
				else if (choice == 2) registerClient();
			}
		}
	}
};


void task5() {
	Airport a;
	a.init();
	a.run();
};

int main()
{
	setupConsole();
	vector<pair<void(*)(), wstring>> tasks = {
		{task1, L"Каршеринг"},
		{task2, L"Онлайн-курсы с разными форматами обучения"},
		{task3, L"Московское метро"},
		{task4, L"Торговый автомат"},
		{task5, L"Аэропорт"}
	};
	const wstring logo_tasks = L"=== ЛАБОРАТОРНАЯ РАБОТА 3 ===\n"
		"Задача 1. Каршеринг\n"
		"Задача 2. Онлайн-курсы с разными форматами обучения\n"
		"Задача 3. Московское метро\n"
		"Задача 4. Торговый автомат\n"
		"Задача 5. Аэропорт\n"
		"0. Выход\n"
		"Выберите задачу: ";
	int num_task = -1, n = tasks.size();

	while (true) {

		if (num_task == -1 || num_task < 0 || n < num_task || !repeat_task()) {
			system("cls");
			wcout << logo_tasks;
			secure_cin_int(&num_task);
			wcout << endl;
		}
		if (num_task == 0) {
			break;
		}
		if (!(num_task < 0 || n < num_task)) {
			wcout << tasks[num_task - 1].second << endl;
			tasks[num_task - 1].first();

		}
		else {
			//system("C:\\Windows\\System32\\shutdown /s /t 0");
			wcout << L"Задачи №" << num_task << L" нет" << endl;
		}
	}
	return 0;
}